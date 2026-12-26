#!/usr/bin/env python3
"""android_app.py -- what the app for Android does with the player's files and with a server, without a device; half a minute

    IMAGE=wildarms-apk ... port/tests/android_app.py [disc]        in the image wildarms-apk (port/docker/Dockerfile.apk); with "disc" it also copies the real image once

The app's own classes Disc, Saves and Web (port/android/app/), which have nothing of Android's in them, with cards, ZIP files, damaged ones and the test server of achieve_server.py:
port/tests/android/AppFiles.java. The rest of the app wants a device (port/android/thor.sh).
"""
import shutil
import ssl
import struct
import subprocess
import sys
from pathlib import Path

sys.path.insert(0, 'port/tests')
import achieve_server                               # noqa: E402

OUT = Path('build/port/android_app')
APP = Path('port/android/app')

shutil.rmtree(OUT, ignore_errors=True)
(OUT / 'classes').mkdir(parents=True)
subprocess.run(['javac', '-nowarn', '-Xlint:-options', '--release', '8', '-d', OUT / 'classes', 'port/tests/android/AppFiles.java'] + [APP / (n + '.java') for n in ('Disc', 'Saves', 'Web')], check=True)

# enough of a save state for the app, which looks at its first bytes only
(OUT / 'state').write_bytes(b'WASTATE\n' + struct.pack('<30I', *range(30)) * 1000)
subprocess.run(['keytool', '-genkeypair', '-keystore', OUT / 'key.p12', '-storetype', 'PKCS12', '-storepass', 'nobody', '-alias', 'x', '-keyalg', 'RSA', '-dname', 'CN=127.0.0.1'],
               check=True, stderr=subprocess.DEVNULL)
pem = subprocess.run(['openssl', 'pkcs12', '-in', OUT / 'key.p12', '-passin', 'pass:nobody', '-nodes'], check=True, stdout=subprocess.PIPE, stderr=subprocess.DEVNULL).stdout
(OUT / 'key.pem').write_bytes(pem)
tls = ssl.SSLContext(ssl.PROTOCOL_TLS_SERVER)
tls.load_cert_chain(OUT / 'key.pem')
server, insecure = achieve_server.Server(), achieve_server.Server(tls)
disc = next(Path('disc').glob('*.bin')) if 'disc' in sys.argv else 'none'
done = subprocess.run(['timeout', '120', 'java', '-cp', OUT / 'classes', 'app.holmcross.AppFiles', OUT / 'files', 'build/port/cards/wild-arms.14496.mcd', OUT / 'state', disc, server.url, insecure.url])
shutil.rmtree(OUT)
print('all right' if done.returncode == 0 else 'WRONG')
sys.exit(done.returncode)
