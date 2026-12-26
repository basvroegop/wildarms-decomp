# setup.ps1 -- Setup's download on a real Windows: builds the game as a player does, stops one, and tries what can be wrong (port/tests/setup.py has the same for Linux)
#
#     powershell -NoProfile -ExecutionPolicy Bypass -File setup.ps1 -Download FOLDER -Disc FILE -In FOLDER [-Jobs 6] [-Tests plain,again,...]
#
# Everything it writes is in the folder -In, which has to be a new one; only plain leaves something there, the game. Saves and Setup's note of the last game are there too
# (WILDARMS_DATA), and not in the folder of whoever runs this; the start menu is only looked at: Setup may not touch an entry for another game there.
param([string]$Download, [string]$Disc, [string]$In, [int]$Jobs = 0, [string]$Tests = 'plain,words,place,window,stop,again,held,version,remove,long', [int]$StopId = 0)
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
New-Item -ItemType Directory -Force $In, "$In\data" | Out-Null
$env:WILDARMS_DATA = "$In\data"
$entry = Join-Path ([Environment]::GetFolderPath('Programs')) 'Holmcross.lnk'
function EntryNow { if (Test-Path $entry) { (Get-FileHash $entry).Hash } else { 'none' } }
$entryBefore = EntryNow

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

# Setup's list of what it has put into a folder, changed and with a good checksum at its end again; "more": lines before that
function Edit-List([string]$folder, [string]$version, [string]$more = '') {
    $text = [IO.File]::ReadAllText("$folder\setup-files.txt")
    $text = ($text.Substring(0, $text.LastIndexOf("end`t")) -replace "version`t[^`n]*", "version`t$version") + $more
    $sum = [BitConverter]::ToString([Security.Cryptography.MD5]::Create().ComputeHash([Text.Encoding]::UTF8.GetBytes($text))).Replace('-', '').ToLower()
    [IO.File]::WriteAllText("$folder\setup-files.txt", $text + "end`t$sum`n")
}

function Remove-Links([string]$folder) { cmd /c "if exist `"$folder`" rd /s /q `"$folder`"" }      # rd takes a link away, and not what it leads to

# every file with its checksum, to compare; not the log that a building leaves which has failed
function Tree([string]$folder) { (Get-ChildItem -Recurse -File $folder | Where-Object { $_.FullName -notmatch '\\setup-work\\' } | ForEach-Object { $_.FullName + ' ' + (Get-FileHash $_.FullName).Hash }) -join "`n" }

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
    'place' {           # the game reads the disc image from where it lies, and says so when it is gone
        $file = "$game\disc.txt"; $kept = [IO.File]::ReadAllText($file)
        if (-not $kept.Contains($Disc.Replace('\', '/'))) { throw $kept }
        $check = { $said = & "$game\Holmcross.exe" --headless --fast --frames=2 --card1=none --card2=none --settings=none --no-mods 2>&1 | Out-String; $script:code = $LASTEXITCODE; $said }
        $ErrorActionPreference = 'Continue'
        $said = & $check; if ($script:code) { throw $said }
        [IO.File]::WriteAllText($file, $kept.Replace([IO.Path]::GetFileName($Disc), 'gone.bin'))
        $said = & $check
        [IO.File]::WriteAllText($file, $kept)
        $ErrorActionPreference = 'Stop'
        if ($script:code -eq 0 -or -not $said.Contains('is not where it was')) { throw $said }
    }
    'window' {          # the pages, drawn into memory; no window is opened (port/setup/rehearse.c)
        $script = "$In\script.txt"; $shots = "$In\shots"; New-Item -ItemType Directory -Force $shots, "$In\fonts", "$In\pages" | Out-Null
        # A system folder, for an administrator too. Should Setup not refuse it, it still could not build anything: that download has only the letters.
        Copy-Item "$Download\files\font.ttf", "$Download\files\letters.xz" "$In\fonts"
        [IO.File]::WriteAllText($script, "press accept`nuntil message 0`nshot $shots\1-system.ppm`npress accept`nuntil home 0`n")
        foreach ($folder in 'C:\Windows\holmcross-test', 'C:\Windows\System32\holmcross-test', 'c:/windows/temp/../holmcross-test', 'C:\') {
            $text = Setup @("--script=$script", "--from=$In\fonts", "--disc=$Disc", "--to=$($folder.Replace('\', '/'))")
            Wants $text 'at its end' 0
        }
        [IO.File]::WriteAllText($script, "press up`npress up`npress up`npress accept`nuntil browse 0`nshot $shots\2-folder.ppm`npress extra`nuntil home 0`npress accept`nuntil work 5`nuntil done 400`nshot $shots\3-done.ppm`n")
        $text = Setup (@("--script=$script", "--disc=$Disc", "--to=$In\pages\x\Holmcross") + $more)
        Wants $text 'at its end' 0
        if (-not (Test-Path "$In\pages\Holmcross\Holmcross.exe")) { throw 'it went somewhere else' }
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
        $until = (Get-Date).AddSeconds(10)                                  # each compiler runs for a third of a second, so one look may miss them
        while (@(Ours).Count -lt 2) { if ((Get-Date) -gt $until) { throw 'nothing runs' } }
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
        [IO.File]::WriteAllText("$game\old.dll", 'gone')                   # the older one had a file more, and the player one in its folder for licences
        [IO.File]::WriteAllText("$game\licences\mine too.txt", 'of the player')
        Edit-List $game '0.0.9' "file`t4`t$((Get-FileHash -Algorithm MD5 "$game\old.dll").Hash.ToLower())`told.dll`n"
        $text = Setup (@("--disc=$Disc", "--to=$game") + $more)
        if ($script:code) { throw $text }
        if ((Get-Content "$game\README.txt" -TotalCount 1) -match 'older' -or -not (Test-Path "$game\mine.txt") -or -not (Test-Path "$game\licences\mine too.txt") -or (Test-Path "$game\old.dll") -or
            (Get-ChildItem "$game\setup-*" | Where-Object { $_.Name -notin 'setup-log.txt', 'setup-files.txt' })) { throw 'not as it should be' }
        if ([IO.File]::ReadAllText("$game\setup-files.txt") -match "version`t0.0.9") { throw 'the list is the old one' }
        if (-not [IO.File]::ReadAllText("$In\data\setup-game.txt").Contains($game.Replace('\', '/'))) { throw 'no note of where the game is' }
        Remove-Item "$game\mine.txt", "$game\licences\mine too.txt"
    }
    'held' {            # a file of the older game that somebody has open
        $file = [IO.File]::Open("$game\SDL2.dll", 'Open', 'Read', 'Read')
        $old = (Get-FileHash "$game\Holmcross.exe").Hash
        $text = Setup (@("--disc=$Disc", "--to=$game") + $more)
        $file.Close()
        Wants $text 'close the game'
        if ((Get-FileHash "$game\Holmcross.exe").Hash -ne $old -or -not (Test-Path "$game\licences") -or -not (Test-Path "$game\README.txt")) { throw 'the older game is not as it was' }
    }
    'version' {         # a newer game is not replaced without a question
        $list = [IO.File]::ReadAllText("$game\setup-files.txt")
        Edit-List $game '9.0'
        $before = Tree $game
        Wants (Setup @("--disc=$Disc", "--to=$game")) 'is newer (9.0)'
        if ((Tree $game) -ne $before) { throw 'something has changed' }
        [IO.File]::WriteAllText("$game\setup-files.txt", $list)
    }
    'remove' {          # what goes, and what does not. port/tests/setup_remove.py has more of it
        $here = "$In\r\Holmcross"; $away = "$In\away"; [IO.File]::WriteAllText("$In\data\card1.mcd", 'the saves')
        $fresh = { Remove-Links "$In\r"; Remove-Links $away; New-Item -ItemType Directory "$In\r", $away | Out-Null; Copy-Item -Recurse $game $here }
        & $fresh                                                            # all of it, also what may only be read
        Set-ItemProperty "$here\README.txt" IsReadOnly $true
        $text = Setup @("--remove=$($here.ToUpper())")
        Wants $text 'The folder is gone' 0
        if ((Test-Path $here) -or -not (Test-Path "$In\r") -or -not (Test-Path "$In\data\card1.mcd")) { throw $text }
        $text.Trim()

        & $fresh                                                            # files of the player, and links
        Set-Content "$here\mine.txt" 'mine'; Set-Content "$here\README.txt" 'changed'; Move-Item "$here\licences" "$away\licences"
        New-Item -ItemType Junction "$here\licences" -Target "$away\licences" | Out-Null
        $before = Tree $away
        $text = Setup @("--remove=$here")
        Wants $text 'The folder is still there' 0
        if ((Tree $away) -ne $before) { throw 'it went through a link' }
        $left = (Get-ChildItem $here | ForEach-Object { $_.Name }) -join ' '
        if ($left -ne 'licences mine.txt README.txt') { throw "left: $left" }

        & $fresh                                                            # lists that reach for something else, or are damaged
        $good = [IO.File]::ReadAllText("$here\setup-files.txt"); $victim = "$away\victim.txt"; [IO.File]::WriteAllText($victim, 'of somebody')
        $file = "file`t11`t$((Get-FileHash -Algorithm MD5 $victim).Hash.ToLower())`t"
        $paths = '../../away/victim.txt', '..\..\away\victim.txt', $victim, $victim.Replace('\', '/'), "\\?\$victim", '/x', 'licences/../../../away/victim.txt', 'README.txt:stream', 'README.txt.', 'README.txt ', 'C:x', './README.txt', 'licences//x', ''
        $lists = @($paths | ForEach-Object { "$file$_`n"; "folder`t$_`n"; "own`t$_`n"; "link`t$_`n" }) + "own`tmine.txt`n", "disc`tother.bin`n", "tree`tlicences`n"
        $before = Tree "$In\r"
        foreach ($list in $lists) {
            Edit-List $here '0.1.0' $list
            Wants (Setup @("--remove=$here")) 'is damaged'
            [IO.File]::WriteAllText("$here\setup-files.txt", $good)
        }
        foreach ($list in $good.Substring(0, 900), ($good -replace 'README', 'README2'), ($good + "own`tdisc.txt`n"), ($good -replace "`n", "`r`n"), '') {
            [IO.File]::WriteAllText("$here\setup-files.txt", $list)
            Wants (Setup @("--remove=$here")) 'is damaged'
        }
        [IO.File]::WriteAllText("$here\setup-files.txt", $good)
        if ((Tree "$In\r") -ne $before -or -not (Test-Path $victim)) { throw 'something has changed' }
        "$($lists.Count + 5) lists refused"

        $info = New-Object Diagnostics.ProcessStartInfo "$here\Holmcross.exe", '--headless --fast --frames=1000000 --card1=none --card2=none --settings=none --no-mods'
        $info.UseShellExecute = $false; $info.CreateNoWindow = $true
        $runs = [Diagnostics.Process]::Start($info); Start-Sleep 1          # while it runs
        try {
            if ($runs.HasExited) { throw 'the game does not run' }
            Wants (Setup @("--remove=$here")) 'The game is running'
            Wants (Setup @("--disc=$Disc", "--to=$here")) 'is running'
        } finally { if (-not $runs.HasExited) { $runs.Kill() }; $runs.WaitForExit() }
        if ((Tree "$In\r") -ne $before) { throw 'something has changed' }

        $held = [IO.File]::Open("$here\SDL2.dll", 'Open', 'Read', 'Read')   # a file that somebody has open: it stops there, and the next time does the rest
        $text = Setup @("--remove=$here")
        $held.Close()
        Wants $text 'Another program is using'
        if (-not (Test-Path "$here\setup-files.txt")) { throw 'the list is gone' }
        Wants (Setup @("--remove=$here")) 'The folder is gone' 0

        New-Item -ItemType Directory $here | Out-Null; Set-Content "$here\mine.txt" 'mine'      # only called so
        Wants (Setup @("--remove=$here")) 'There is no list'
        Wants (Setup @("--remove=$In\nothing")) 'There is no list'
        if (-not (Test-Path "$here\mine.txt")) { throw 'it is gone' }

        foreach ($with in 0, 1) {                                           # the copy of the disc image, here a file with nothing in it
            & $fresh
            $copy = "$here\Wild Arms (USA).bin"; [IO.File]::WriteAllText($copy, ''); fsutil sparse setflag $copy | Out-Null; fsutil file seteof $copy 637163856 | Out-Null
            Edit-List $here '0.1.0' "disc`tWild Arms (USA).bin`n"
            $text = Setup (@("--remove=$here") + $(if ($with) { '--with-disc-copy' } else { @() }))
            if ($script:code -or (Test-Path $copy) -eq [bool]$with) { throw $text }
        }
        if (-not (Test-Path $Disc) -or -not (Test-Path "$game\Holmcross.exe") -or -not (Test-Path "$In\data\setup-game.txt")) { throw 'too much is gone' }
        Remove-Links "$In\r"; Remove-Links $away
    }
    default { throw "which test is $test?" }
    }
    if (Ours) { throw "${test}: something still runs" }
    if ((EntryNow) -ne $entryBefore) { throw "${test}: the start menu has changed" }
    "$test ok"
}
