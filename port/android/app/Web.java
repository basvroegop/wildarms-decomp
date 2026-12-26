// Web.java -- one question to a server, for port/wasm/outside/android.c. Achievements only (port/sys/achieve.c), and only for who has them on
//
// The same limits as with curl elsewhere (port/sys/http.c): a good certificate or no answer, 10 seconds for the connection, not more than 16 MB, no other address that the server would send
// us to. Without encryption only to this device itself, for tests; Android sees to that too (res/xml/network.xml).
package app.holmcross;

import java.io.ByteArrayOutputStream;
import java.io.IOException;
import java.io.InputStream;
import java.io.OutputStream;
import java.net.HttpURLConnection;
import java.net.SocketTimeoutException;
import java.net.URL;
import java.nio.charset.StandardCharsets;
import java.util.Arrays;
import javax.net.ssl.HttpsURLConnection;
import javax.net.ssl.SSLException;

final class Web {
    private static final int MOST = 0x1000000;

    private static boolean isLocal( URL url ) {
        return url.getHost().equals( "127.0.0.1" ) || url.getHost().equals( "localhost" );
    }

    // More of a room than one of Java's own, because what was read may have the player's key in it: nothing is left behind.
    private static final class Room extends ByteArrayOutputStream {
        void empty() {
            Arrays.fill( buf, (byte)0 );
        }
    }

    private static byte[] readAll( InputStream from ) throws IOException {
        byte[]  piece = new byte[16384], all;
        Room    room = new Room();
        int     n;

        while ( from != null && ( n = from.read( piece ) ) >= 0 ) {
            room.write( piece, 0, n );
            if ( room.size() > MOST ) {
                throw new IOException( "too much" );
            }
        }
        all = room.toByteArray();
        room.empty();
        Arrays.fill( piece, (byte)0 );
        return all;
    }

    // status[0] is the server's, or 0: then it was not reached, and the bytes say why in words for the player.
    static byte[] ask( String agent, String address, byte[] post, String type, int[] status ) {
        HttpURLConnection   to = null;
        String              why;

        status[0] = 0;
        try {
            URL url = new URL( address );

            if ( !url.getProtocol().equals( "https" ) && !isLocal( url ) ) {
                throw new SSLException( "not https" );
            }
            to = (HttpURLConnection)url.openConnection();
            to.setConnectTimeout( 10000 );
            to.setReadTimeout( 20000 );
            to.setInstanceFollowRedirects( false );
            to.setUseCaches( false );
            to.setRequestProperty( "User-Agent", agent );
            if ( post != null ) {
                to.setRequestProperty( "Content-Type", type != null ? type : "application/x-www-form-urlencoded" );
                to.setDoOutput( true );
                to.setFixedLengthStreamingMode( post.length );
                try ( OutputStream out = to.getOutputStream() ) {
                    out.write( post );
                }
            }
            int     number = to.getResponseCode();
            byte[]  body = readAll( number >= 400 ? to.getErrorStream() : to.getInputStream() );

            if ( number > 0 ) {
                status[0] = number;
                return body;
            }
            why = "The server cannot be reached.";
        } catch ( SocketTimeoutException e ) {
            why = "The server took too long to answer.";
        } catch ( SSLException e ) {
            why = "There is no secure connection to it.";
        } catch ( IOException | RuntimeException e ) {          // not what they say: the address may be in it
            why = "The server cannot be reached.";
        } finally {
            if ( post != null ) {
                Arrays.fill( post, (byte)0 );
            }
            if ( to != null ) {
                to.disconnect();
            }
        }
        return why.getBytes( StandardCharsets.UTF_8 );
    }
}
