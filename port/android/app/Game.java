// Game.java -- the game: SDL2's own activity (unchanged, port/android/sdl2.sh), with the places and the options of ours. In a process of its own, which is gone when the game ends
//
// SDL2 loads its library, makes the picture's surface, and then loads libgame.so and calls its main() in a thread of its own. The app's page (Holmcross.java) lies below this one
// and comes up again when the process has ended. How it ended is in a file (Folders.ENDED), written by port/wasm/outside/android.c, which also calls what is here in Java for it.
package app.holmcross;

import android.content.BroadcastReceiver;
import android.content.Context;
import android.content.Intent;
import android.content.IntentFilter;
import android.graphics.Insets;
import android.graphics.Rect;
import android.os.Build;
import android.os.Bundle;
import android.system.ErrnoException;
import android.system.Os;
import android.util.DisplayMetrics;
import android.util.Log;
import android.view.View;
import android.view.Window;
import android.view.WindowInsets;
import android.view.WindowInsetsController;
import android.view.WindowManager;
import java.io.BufferedReader;
import java.io.File;
import java.io.FileReader;
import java.io.IOException;
import java.nio.ByteBuffer;
import java.util.ArrayList;
import org.libsdl.app.SDLActivity;

public class Game extends SDLActivity {
    private static final String NAME = "Holmcross";

    private static final int    GESTURE_DP = 48;                // as far from the rim as a gesture may begin

    private Second  second;                 // the display below, if there is one
    private int     awayTop, awayBottom, awayWidth;             // keepGesturesAway

    @Override
    protected void onCreate( Bundle saved ) {
        File folder = Folders.of( this );

        try {
            Folders.disc( this ).mkdirs();
            Folders.data( this ).mkdirs();
            Os.setenv( "HOME", folder.getPath(), true );
            Os.setenv( "XDG_DATA_HOME", Folders.own( this ).getPath(), true );
            Os.setenv( "HOLMCROSS_NAMES", new File( Folders.own( this ), "names.txt" ).getPath(), true );        // for tests, where a computer's have port/names.txt
            Os.setenv( "TMPDIR", getCacheDir().getPath(), true );
            Os.setenv( "HOLMCROSS_SAYS", new File( folder, "start.txt" ).getPath(), true );
            Os.setenv( "HOLMCROSS_ENDED", Folders.ended( this ).getPath(), true );
            Log.i( NAME, "the folder: " + folder );
        } catch ( ErrnoException e ) {
            Log.e( NAME, "the folder is not told", e );
        }
        second = new Second( this );
        super.onCreate( saved );
        takeWholeScreen();
        if ( Folders.ended( this ).exists() ) {
            finish();                       // Android has made this one again, but the game had ended, and the page below has to say how
        }
    }

    // Not at onPause and onResume: a box over the game is no reason to make the display below dark.
    @Override
    protected void onStart() {
        super.onStart();
        second.isSeen( true );
    }

    @Override
    protected void onStop() {
        second.isSeen( false );
        super.onStop();
    }

    @Override
    protected void onDestroy() {
        second.end();
        super.onDestroy();
    }

    /* ===== The whole screen ===== */

    // SDL2 asks for it once, in an old way. After another app, a box or a dark screen Android shows its bars again, so it is asked for each time that the game is in front.
    // "Always": the picture also goes where the camera is, and its black sides lie there when it is 4:3.
    private void takeWholeScreen() {
        Window                      window = getWindow();
        WindowInsetsController      bars = window.getInsetsController();
        WindowManager.LayoutParams  how = window.getAttributes();

        if ( how.layoutInDisplayCutoutMode != WindowManager.LayoutParams.LAYOUT_IN_DISPLAY_CUTOUT_MODE_ALWAYS ) {
            how.layoutInDisplayCutoutMode = WindowManager.LayoutParams.LAYOUT_IN_DISPLAY_CUTOUT_MODE_ALWAYS;
            window.setAttributes( how );
        }
        window.setDecorFitsSystemWindows( false );
        if ( bars != null ) {
            bars.setSystemBarsBehavior( WindowInsetsController.BEHAVIOR_SHOW_TRANSIENT_BARS_BY_SWIPE );
            bars.hide( WindowInsets.Type.systemBars() );
        }
    }

    @Override
    protected void onResume() {
        super.onResume();
        takeWholeScreen();
    }

    @Override
    public void onWindowFocusChanged( boolean has ) {
        super.onWindowFocusChanged( has );
        if ( has ) {
            takeWholeScreen();
        }
    }

    /* ===== The library and its options ===== */

    @Override
    protected String[] getLibraries() {
        return new String[] { "SDL2" };
    }

    @Override
    protected String getMainSharedObject() {
        return getApplicationInfo().nativeLibraryDir + "/libgame.so";
    }

    @Override
    protected String getMainFunction() {
        return "main";
    }

    // Options for one start, a line for each, in arguments.txt: port/android/thor.sh puts it there for tests. Not from the intent, for that any other app could send.
    @Override
    protected String[] getArguments() {
        ArrayList<String>   options = new ArrayList<>();
        File                file = new File( Folders.of( this ), "arguments.txt" );

        options.add( "--window" );
        if ( !Folders.own( this ).equals( Folders.of( this ) ) && Disc.isThere( Folders.disc( this ) ) ) {
            options.add( "--disc=" + new File( Folders.disc( this ), Disc.NAME ) );
        }
        if ( file.exists() ) {
            try ( BufferedReader from = new BufferedReader( new FileReader( file ) ) ) {
                String line;

                while ( ( line = from.readLine() ) != null ) {
                    if ( !line.isEmpty() ) {
                        options.add( line );
                    }
                }
            } catch ( IOException e ) {
                Log.e( NAME, "arguments.txt", e );
            }
            if ( !file.delete() ) {
                Log.w( NAME, "arguments.txt stays" );
            }
        }
        Log.i( NAME, "options: " + options );
        return options.toArray( new String[0] );
    }

    // From Android 14 on it has to be said whether other apps may send to a receiver, and SDL2 2.30.9 does not say it. They may not.
    @Override
    public Intent registerReceiver( BroadcastReceiver receiver, IntentFilter filter ) {
        if ( Build.VERSION.SDK_INT >= 33 ) {
            return registerReceiver( receiver, filter, Context.RECEIVER_NOT_EXPORTED );
        }
        return super.registerReceiver( receiver, filter );
    }

    /* ===== What the game asks for (port/wasm/outside/android.c), from any thread ===== */

    public void showFiles() {
        startActivity( new Intent( this, Holmcross.class ).setAction( Holmcross.FILES ) );
    }

    public int secondSize( boolean wanted ) {
        return second.size( wanted );
    }

    // The program's (android.c), there as soon as it has asked for the size: a finger on the second display. what: down, move, up, away.
    static native void touchedSecond( int what, int id, int x, int y );

    public boolean showSecond( ByteBuffer dots, int w, int h, int left, int top, int across, int down ) {
        return second.show( dots, w, h, left, top, across, down );
    }

    // How fine the screen is, and what the camera takes at the left, above, at the right and below. Between top and bottom a thumb lies at the sides:
    // there a gesture of the system is not to begin. (It keeps to 200 dp of each side, which is more than the thumbs need.)
    public int[] touchScreen( int top, int bottom ) {
        DisplayMetrics  screen = getResources().getDisplayMetrics();
        WindowInsets    given = getWindow().getDecorView().getRootWindowInsets();
        Insets          camera = given == null ? Insets.NONE : given.getInsets( WindowInsets.Type.displayCutout() );
        float           dpi = screen.xdpi;

        if ( dpi < screen.densityDpi * 0.6f || dpi > screen.densityDpi * 1.6f ) {       // some makers write any number there
            dpi = screen.densityDpi;
        }
        keepGesturesAway( top, bottom );
        return new int[] { Math.round( dpi ), camera.left, camera.top, camera.right, camera.bottom };
    }

    private void keepGesturesAway( int top, int bottom ) {
        View    all = getWindow().getDecorView();
        int     wide = Math.round( GESTURE_DP * getResources().getDisplayMetrics().density );

        if ( top == awayTop && bottom == awayBottom && all.getWidth() == awayWidth ) {
            return;
        }
        awayTop = top;
        awayBottom = bottom;
        awayWidth = all.getWidth();
        runOnUiThread( () -> {
            ArrayList<Rect> places = new ArrayList<>();

            if ( bottom > top ) {
                places.add( new Rect( 0, top, wide, bottom ) );
                places.add( new Rect( all.getWidth() - wide, top, all.getWidth(), bottom ) );
            }
            all.setSystemGestureExclusionRects( places );
        } );
    }

    public byte[] ask( String agent, String url, byte[] post, String type, int[] status ) {
        return Web.ask( agent, url, post, type, status );
    }
}
