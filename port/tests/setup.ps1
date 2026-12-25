# setup.ps1 -- Setup's download on a real Windows: builds the game as a player does, stops one, and tries what can be wrong (port/tests/setup.py has the same for Linux)
#
#     powershell -NoProfile -ExecutionPolicy Bypass -File setup.ps1 -Download FOLDER -Disc FILE -In FOLDER [-Jobs 6] [-Tests plain,again,...]
#
# Everything it writes is in the folder -In, which has to be a new one; only plain leaves something there, the game.
param([string]$Download, [string]$Disc, [string]$In, [int]$Jobs = 0, [string]$Tests = 'plain,words,stop,again,held,long', [int]$StopId = 0)
$ErrorActionPreference = 'Stop'
if ($StopId) {      # started by the test stop below, for this gives up its own console: Ctrl+C in that of another program
    Add-Type -Namespace Console -Name Keys -MemberDefinition @'
[DllImport("kernel32.dll")] public static extern bool FreeConsole();
[DllImport("kernel32.dll")] public static extern bool AttachConsole(uint id);
[DllImport("kernel32.dll")] public static extern bool SetConsoleCtrlHandler(IntPtr handler, bool add);
[DllImport("kernel32.dll")] public static extern bool GenerateConsoleCtrlEvent(uint kind, uint group);
'@
    [Console.Keys]::FreeConsole() | Out-Null
    $good = [Console.Keys]::AttachConsole($StopId) -and [Console.Keys]::SetConsoleCtrlHandler([IntPtr]::Zero, $true) -and [Console.Keys]::GenerateConsoleCtrlEvent(0, 0)
    exit [int](-not $good)
}
[Console]::OutputEncoding = [Text.Encoding]::UTF8
$setup = Join-Path $Download 'files\holmcross-setup.exe'
$game = Join-Path $In ("My games\W" + [char]0xEF + "ld " + [char]0x8352 + [char]0x91CE)
New-Item -ItemType Directory -Force $In | Out-Null

function Ours { @(Get-CimInstance Win32_Process | Where-Object { $_.ExecutablePath -and ($_.ExecutablePath.StartsWith($In) -or $_.ExecutablePath -eq $setup) }) }

function Start-Setup([string[]]$words) {
    $info = New-Object Diagnostics.ProcessStartInfo $setup, (($words | ForEach-Object { '"' + $_ + '"' }) -join ' ')
    $info.UseShellExecute = $false; $info.RedirectStandardOutput = $true; $info.RedirectStandardError = $true; $info.StandardOutputEncoding = [Text.Encoding]::UTF8
    $info.CreateNoWindow = $true
    [Diagnostics.Process]::Start($info)
}

# runs it to the end; $script:memory is the most that all its programs together have had, in MB
function Setup([string[]]$words) {
    $process = Start-Setup $words
    $text = $process.StandardOutput.ReadToEndAsync()
    $script:memory = 0; $script:disk = 0
    $before = (Get-PSDrive $In[0]).Free
    while (-not $process.WaitForExit(700)) {
        $now = (Ours | Measure-Object PrivatePageCount -Sum).Sum / 1MB
        if ($now -gt $script:memory) { $script:memory = $now }
        $now = ($before - (Get-PSDrive $In[0]).Free) / 1MB
        if ($now -gt $script:disk) { $script:disk = $now }
    }
    $script:code = $process.ExitCode
    $text.Result
}

function Wants([string]$text, [string]$words, [int]$wanted = 1) {
    if ($script:code -ne $wanted -or -not $text.Contains($words)) { throw "it should have said '$words' and ended with $wanted, not ${script:code}:`n$text" }
}

$more = @(); if ($Jobs) { $more = @("--jobs=$Jobs") }
foreach ($test in $Tests -split ',') {
    switch ($test) {
    'plain' {
        $begun = Get-Date
        $text = Setup (@("--disc=$Disc", "--to=$game") + $more)
        if ($script:code) { $text; Get-Content "$game\setup-work\log.txt" -Tail 40 -Encoding UTF8; throw 'it failed' }
        $text -split "`n" | Where-Object { $_ -match '^ *[0-9.]+ s  \S|Done' }
        'built in {0:N0} s; at most {1:N0} MB of memory and {2:N0} MB on the disk' -f ((Get-Date) - $begun).TotalSeconds, $script:memory, $script:disk
        (Get-ChildItem $game | ForEach-Object { $_.Name }) -join ' '
    }
    'words' {
        Wants (Setup @('--disc=C:\nowhere.bin', "--to=$In\x")) 'There is no such file'
        # A folder in -In that is closed to everybody. Never one of the system's: who comes in over ssh is an administrator, and may write there.
        New-Item -ItemType Directory "$In\closed" | Out-Null
        icacls "$In\closed" /deny '*S-1-1-0:(OI)(CI)(W)' | Out-Null
        $text = Setup @("--disc=$Disc", "--to=$In\closed\game")
        icacls "$In\closed" /remove:d '*S-1-1-0' | Out-Null
        Wants $text 'the system does not allow it'
        if (Test-Path "$In\x") { throw 'it has made a folder' }
    }
    'long' {            # as long as Windows allows, and one letter more
        $longest = [int]((Get-Content "$Download\files\parts.txt" | Where-Object { $_ -match '^longest' }) -split "`t")[1]
        $room = 259 - 1 - $longest - '\setup-work'.Length
        $path = "$In\l"; while ($path.Length -lt $room - 60) { $path += '\' + ('o' * 40) }; $path += '\' + ('p' * ($room - $path.Length - 1))
        Wants (Setup (@("--disc=$Disc", "--to=${path}q") + $more)) '1 letters too long'
        $text = Setup (@("--disc=$Disc", "--to=$path") + $more)
        if ($script:code) { throw $text }
        cmd /c rd /s /q "\\?\$In\l"
    }
    'stop' {
        $process = Start-Setup (@("--disc=$Disc", "--to=$In\stop") + $more)
        while ($process.StandardOutput.ReadLine() -notmatch ' of 58') { }
        Start-Sleep 2
        if (@(Ours).Count -lt 2) { throw 'nothing runs' }
        Wants (Setup @("--disc=$Disc", "--to=$In\stop")) 'building the game in this folder already'
        $keys = Start-Process powershell -PassThru -Wait -WindowStyle Hidden -ArgumentList "-NoProfile -ExecutionPolicy Bypass -File `"$PSCommandPath`" -StopId $($process.Id)"
        if ($keys.ExitCode) { throw 'Ctrl+C cannot be sent' }
        $begun = Get-Date
        if (-not $process.WaitForExit(20000) -or $process.ExitCode -ne 3) { throw "Ctrl+C: it ends with $($process.ExitCode)" }
        'stopped after {0:N1} s' -f ((Get-Date) - $begun).TotalSeconds
        if (Ours) { throw 'something still runs' }
        if (Test-Path "$In\stop") { throw 'something is left' }

        $process = Start-Setup (@("--disc=$Disc", "--to=$In\stop") + $more)        # and Setup itself killed
        while ($process.StandardOutput.ReadLine() -notmatch ' of 58') { }
        $process.Kill(); $process.WaitForExit(); Start-Sleep 1
        if (Ours) { throw 'something still runs' }
        cmd /c rd /s /q "$In\stop"
    }
    'again' {           # over an older game
        Set-Content "$game\README.txt" 'an older one'; Set-Content "$game\mine.txt" 'of the player'
        $text = Setup (@("--disc=$Disc", "--to=$game") + $more)
        if ($script:code) { throw $text }
        if ((Get-Content "$game\README.txt" -TotalCount 1) -match 'older' -or -not (Test-Path "$game\mine.txt") -or (Test-Path "$game\setup-*" -Exclude setup-log.txt)) { throw 'not as it should be' }
    }
    'held' {            # a file of the older game that somebody has open
        $file = [IO.File]::Open("$game\SDL2.dll", 'Open', 'Read', 'Read')
        $old = (Get-FileHash "$game\Holmcross.exe").Hash
        $text = Setup (@("--disc=$Disc", "--to=$game") + $more)
        $file.Close()
        Wants $text 'close the game'
        if ((Get-FileHash "$game\Holmcross.exe").Hash -ne $old -or -not (Test-Path "$game\licences") -or -not (Test-Path "$game\README.txt")) { throw 'the older game is not as it was' }
    }
    default { throw "which test is $test?" }
    }
    if (Ours) { throw "${test}: something still runs" }
    "$test ok"
}
