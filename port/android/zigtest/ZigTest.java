// ZigTest.java -- does zig work inside an app? It compiles piece.c, makes a library of it, loads that and calls it
//
// zig comes in the app as "libzig.so", so Android itself puts it on the disk as a file that may be started; an app may not start what it wrote itself, but it may load a library that it wrote.
// What zig wants beside it is in assets/tools.zip. Each step is said on the screen, in the system's log ("ZigTest") and in result.txt in the app's folder; the last line is "PASS" or "FAIL: ...".
package app.holmcross.zigtest;

import android.app.Activity;
import android.app.ActivityManager;
import android.os.Build;
import android.os.Bundle;
import android.util.Log;
import android.widget.ScrollView;
import android.widget.TextView;
import java.io.BufferedReader;
import java.io.File;
import java.io.FileOutputStream;
import java.io.FileWriter;
import java.io.IOException;
import java.io.InputStream;
import java.io.InputStreamReader;
import java.io.OutputStream;
import java.io.PrintWriter;
import java.util.Map;
import java.util.zip.ZipEntry;
import java.util.zip.ZipInputStream;

public class ZigTest extends Activity {
    private static boolean  begun;
    private TextView        text;
    private PrintWriter     result;

    static native int answer( int number );

    @Override
    protected void onCreate( Bundle saved ) {
        ScrollView all = new ScrollView( this );

        super.onCreate( saved );
        text = new TextView( this );
        text.setPadding( 40, 40, 40, 40 );
        text.setTextIsSelectable( true );
        all.addView( text );
        setContentView( all );
        if ( !begun ) {
            begun = true;
            new Thread( this::test, "test" ).start();
        }
    }

    private void say( String line ) {
        Log.i( "ZigTest", line );
        if ( result != null ) {
            result.println( line );
        }
        runOnUiThread( () -> text.append( line + "\n" ) );
    }

    private void test() {
        File folder = getExternalFilesDir( null );

        try {
            result = new PrintWriter( new FileWriter( new File( folder != null ? folder : getFilesDir(), "result.txt" ) ), true );
            steps();
            say( "PASS" );
        } catch ( Throwable e ) {
            Log.e( "ZigTest", "the test", e );
            say( "FAIL: " + e );
        }
        result = null;
    }

    private void steps() throws Exception {
        File            work = new File( getFilesDir(), "zig" ), tools = new File( work, "tools" ), kit = new File( tools, "android" );
        File            library = new File( work, "libpiece.so" ), source = new File( tools, "piece.c" ), libc = new File( work, "libc.txt" );
        String          zig = getApplicationInfo().nativeLibraryDir + "/libzig.so";
        ActivityManager.MemoryInfo memory = new ActivityManager.MemoryInfo();
        long            start = System.nanoTime();

        getSystemService( ActivityManager.class ).getMemoryInfo( memory );
        say( "Android " + Build.VERSION.RELEASE + " (API " + Build.VERSION.SDK_INT + "), " + ( Build.VERSION.SDK_INT >= 31 ? Build.SOC_MODEL : Build.BOARD ) + ", " + Runtime.getRuntime().availableProcessors() + " processors, "
             + memory.totalMem / 1048576 + " MB of memory, " + memory.availMem / 1048576 + " free" );
        remove( work );
        unpack( tools );
        try ( FileWriter to = new FileWriter( libc ) ) {
            to.write( "include_dir=" + kit + "/include\nsys_include_dir=" + kit + "/include\ncc_dir=" + kit + "/lib\ncrt_dir=" + kit + "/lib\nmsvc_lib_dir=\nkernel32_lib_dir=\ndarwin_sdk_dir=\n" );
        }
        say( "unpacked: " + since( start ) );

        run( work, zig, "version" );
        for ( int i = 1; i <= 2; i++ ) {            // the first time zig compiles its own small runtime too
            run( work, zig, "cc", "-target", "aarch64-linux-android.30", "-g0", "-O2", "-fPIC", "-shared", "-Wl,-soname,libpiece.so", "-Wl,-z,max-page-size=16384", "-DTIME=" + i,
                 "-o", library.getPath(), source.getPath(), "-L" + kit + "/lib", "-lm" );
        }
        if ( !library.setReadOnly() ) {
            throw new IOException( "the library cannot be made read-only" );
        }
        System.load( library.getPath() );
        say( "loaded: " + library.length() + " bytes" );
        int number = answer( 42 * 42 * 42 );
        if ( number != 42 ) {
            throw new IOException( "the library answers " + number );
        }
        say( "called: " + number );
        remove( work );
    }

    // Starts a program that came in the app, waits for its end, and says what it said.
    private void run( File work, String... words ) throws Exception {
        ProcessBuilder      program = new ProcessBuilder( words ).directory( work ).redirectErrorStream( true );
        Map<String, String> settings = program.environment();
        long                start = System.nanoTime();
        String              line;

        settings.put( "HOME", work.getPath() );
        settings.put( "TMPDIR", work.getPath() );
        settings.put( "ZIG_LIB_DIR", new File( work, "tools/lib" ).getPath() );
        settings.put( "ZIG_LIBC", new File( work, "libc.txt" ).getPath() );
        settings.put( "ZIG_GLOBAL_CACHE_DIR", new File( work, "cache" ).getPath() );
        settings.put( "ZIG_LOCAL_CACHE_DIR", new File( work, "cache" ).getPath() );
        Process running = program.start();
        running.getOutputStream().close();
        try ( BufferedReader from = new BufferedReader( new InputStreamReader( running.getInputStream() ) ) ) {
            while ( ( line = from.readLine() ) != null ) {
                say( "    " + line );
            }
        }
        int end = running.waitFor();                // 128 and more: ended by a signal, 159 is one that Android's list of calls sends
        say( "zig " + words[1] + ": " + since( start ) + ", ends with " + end );
        if ( end != 0 ) {
            throw new IOException( "zig " + words[1] + " ends with " + end );
        }
    }

    private void unpack( File to ) throws IOException {
        byte[] piece = new byte[65536];

        try ( InputStream asset = getAssets().open( "tools.zip" ); ZipInputStream from = new ZipInputStream( asset ) ) {
            ZipEntry entry;

            while ( ( entry = from.getNextEntry() ) != null ) {
                File file = new File( to, entry.getName() );

                file.getParentFile().mkdirs();
                try ( OutputStream out = new FileOutputStream( file ) ) {
                    for ( int length; ( length = from.read( piece ) ) > 0; ) {
                        out.write( piece, 0, length );
                    }
                }
            }
        }
    }

    private static void remove( File file ) {
        File[] inside = file.listFiles();

        if ( inside != null ) {
            for ( File one : inside ) {
                remove( one );
            }
        }
        file.delete();
    }

    private static String since( long start ) {
        return ( System.nanoTime() - start ) / 1000000 + " ms";
    }
}
