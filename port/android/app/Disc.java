// Disc.java -- the player's disc image: looked at, and copied into the app's folder. Nothing of Android's in here, so that port/tests/android_app.sh can try it without a device
//
// It is copied, not read where it lies. Android's picker gives an open file and no path, and that file may be in a cloud or on a card that is taken out: the game would stand still in the
// middle of a fight. The sum is taken on the way, as Setup does (port/setup/build.c, which has the same words for what is wrong).
package app.holmcross;

import java.io.File;
import java.io.FileOutputStream;
import java.io.IOException;
import java.io.InputStream;
import java.security.MessageDigest;
import java.security.NoSuchAlgorithmException;
import java.util.Locale;

final class Disc {
    static final long           BYTES = 637163856L;                             // track 1 of the American release, 2352 bytes a sector
    static final String         SUM = "19f6de83eb8b7525d7bf8eb27566ce30";       // its MD5
    static final String         NAME = "Wild Arms (USA).bin";
    private static final String WANTED = "Wanted is the .bin file of your own disc of Wild Arms, the American release, with 637,163,856 bytes.";

    interface Bar {
        boolean isWanted( long done );                                          // whether to go on
    }

    static boolean isThere( File folder ) {
        File[] files = folder.listFiles();

        for ( int i = 0; files != null && i < files.length; i++ ) {
            if ( files[i].getName().toLowerCase( Locale.ROOT ).endsWith( ".bin" ) && files[i].length() == BYTES ) {
                return true;
            }
        }
        return false;
    }

    // By its name and size: null, or what is wrong. bytes: -1 when nobody knows.
    static String objection( String name, long bytes ) {
        String low = name.toLowerCase( Locale.ROOT );

        if ( bytes == BYTES ) {
            return null;
        }
        if ( low.endsWith( ".cue" ) ) {
            return "This is the small .cue file, which only describes the disc. Please choose the large .bin file that belongs to it.\n\n" + WANTED;
        }
        if ( low.endsWith( ".zip" ) || low.endsWith( ".7z" ) || low.endsWith( ".rar" ) ) {
            return "This file is packed. Please unpack it first, and choose the .bin file in it.\n\n" + WANTED;
        }
        if ( low.matches( ".*\\.(chd|pbp|iso|img|ecm|cso)" ) ) {
            return "This is another kind of disc image than the game can read.\n\n" + WANTED;
        }
        if ( bytes < 0 ) {
            return null;
        }
        return String.format( Locale.US, "\"%s\" has %,d bytes, so it is another release, or not the whole disc.\n\n%s", name, bytes, WANTED );
    }

    // null: it is in its place. Else what is wrong, or "" when the bar did not want it any more; then nothing has changed.
    static String copy( InputStream from, File folder, Bar bar, long size, String sum ) throws IOException {
        File            part = new File( folder, "copy.part" ), to = new File( folder, NAME );
        byte[]          piece = new byte[1 << 20];
        MessageDigest   digest;
        long            done = 0;
        boolean         isWhole = false;
        int             n;

        try {
            digest = MessageDigest.getInstance( "MD5" );
        } catch ( NoSuchAlgorithmException e ) {
            throw new IOException( e );
        }
        try ( FileOutputStream out = new FileOutputStream( part ) ) {
            while ( done <= size && ( n = from.read( piece ) ) >= 0 ) {
                digest.update( piece, 0, n );
                out.write( piece, 0, n );
                done += n;
                if ( !bar.isWanted( done ) ) {
                    return "";
                }
            }
            if ( done != size ) {
                return ( done > size ? "The file is larger than it should be.\n\n" : String.format( Locale.US, "The file ends after %,d bytes.\n\n", done ) ) + WANTED;
            }
            if ( !hex( digest.digest() ).equals( sum ) ) {
                return "This disc image has the right size, but something in it is different. It may be damaged, or have been changed. Please make a new one of your disc.";
            }
            out.getFD().sync();
            isWhole = true;
        } finally {
            if ( !isWhole ) {
                part.delete();
            }
        }
        if ( !part.renameTo( to ) ) {
            part.delete();
            throw new IOException( "the copy does not get its name" );
        }
        return null;
    }

    private static String hex( byte[] bytes ) {
        StringBuilder text = new StringBuilder();

        for ( byte b : bytes ) {
            text.append( String.format( Locale.US, "%02x", b ) );
        }
        return text.toString();
    }
}
