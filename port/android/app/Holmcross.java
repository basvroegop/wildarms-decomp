// Holmcross.java -- the app's only activity: SDL2's own one (unchanged, port/android/sdl2.sh), with the places and the options of our game
//
// SDL2 loads its library, makes the picture's surface, and then loads libgame.so and calls its main() in a thread of its own.
package app.holmcross;

import android.content.BroadcastReceiver;
import android.content.Context;
import android.content.Intent;
import android.content.IntentFilter;
import android.os.Build;
import android.os.Bundle;
import android.system.ErrnoException;
import android.system.Os;
import android.util.Log;
import java.io.BufferedReader;
import java.io.File;
import java.io.FileReader;
import java.io.IOException;
import java.util.ArrayList;
import org.libsdl.app.SDLActivity;

public class Holmcross extends SDLActivity {
    private static final String NAME = "Holmcross";

    // Everything of the player's is in here: disc/ for the disc image, wildarms/ for the saves, the settings and the log (port/sys/package.c). A computer reaches it over a cable, other apps do not.
    private File folder() {
        File shared = getExternalFilesDir( null );

        return shared != null ? shared : getFilesDir();
    }

    @Override
    protected void onCreate( Bundle saved ) {
        try {
            File folder = folder();

            new File( folder, "disc" ).mkdirs();
            Os.setenv( "HOME", folder.getPath(), true );
            Os.setenv( "XDG_DATA_HOME", folder.getPath(), true );
            Os.setenv( "TMPDIR", getCacheDir().getPath(), true );
            Os.setenv( "HOLMCROSS_SAYS", new File( folder, "start.txt" ).getPath(), true );
            Log.i( NAME, "the folder: " + folder );
        } catch ( ErrnoException e ) {
            Log.e( NAME, "the folder is not told", e );
        }
        super.onCreate( saved );
    }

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
        File                file = new File( folder(), "arguments.txt" );

        options.add( "--window" );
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
}
