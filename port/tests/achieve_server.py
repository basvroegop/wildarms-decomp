#!/usr/bin/env python3
"""achieve_server.py -- a server like that of RetroAchievements, for achieve.py: on this machine only, with one player and a game of our own

The achievements are made up here, on words of memory that the scripts in port/tests/achieve/ set. It answers as the public
library rcheevos expects (port/rcheevos/src/rapi/), and can be told to answer badly:

    say     what the next answers are like: 'well', 'away' (the connection is cut), 'html' (a page with an error, status 500), 'hotel' (a page
            with status 200), 'cut' (half an answer), 'empty', 'other' (good JSON that is no answer), 'no' (it refuses), 'token' (the token is no
            longer good), 'nogame' (it does not know the disc)
    plan    the same for the next answers one by one; when it is empty, "say" counts
    slow    seconds before each answer
"""
import json
import threading
import time
from http.server import BaseHTTPRequestHandler, ThreadingHTTPServer
from urllib.parse import parse_qsl

NAME, PASSWORD, TOKEN = 'Testplayer', 'pa ss&w"o\\rd=1', 'TokenThatNobodyMaySee42'
GELLA, LEADER, FRAMES, SCRATCH = 0x1341DC, 0x1341E0, 0x1322B8, 0x2003F0     # as the library counts: gameState.gella, .leader, frameTimer

ACHIEVEMENTS = [
    # number, points, title, description, condition
    (101, 5, 'A thousand', 'Have 1000 Gella, and less before.', 'd0xX%x<1000_0xX%x=1000' % (GELLA, GELLA)),
    (102, 10, 'Patience', 'Have 2000 Gella for 60 frames.', 'M:0xX%x=2000.60.' % GELLA),
    (103, 25, 'On the way', 'The leader stands somewhere, with 3000 Gella.', 'I:0xW%x_0xX0004!=0_0xX%x=3000' % (LEADER, GELLA)),
    (104, 1, 'Scratch pad', 'It is there; with 3500 Gella.', '0xX%x=0xX%x_0xX%x=3500' % (SCRATCH, SCRATCH, GELLA)),
    (105, 50, 'Kernel', 'Looks where a console has its own system.', '0xH000100=1'),
    (106, 100, 'Caf\u00e9 \u201cDe [Zon]\u201d; a title that is much too long for a line; really',
     'Letters that the font does not have: {a|b} ~ \u20ac. And a description so long that it needs more lines than there are in the window below '
     'the list, which has room for three of them, so that the rest of it is left out, and dots say so.', '0xX%x=4000' % GELLA),
    (107, 3, 'Another thousand', 'Have 1000 Gella, whatever was before.', '0xX%x=1000' % GELLA),
] + [(200 + i, 5, 'Number %d of many' % i, 'Only there to make the list longer.', '0xX%x=%d' % (GELLA, 900000 + i)) for i in range(9)]


class Server:
    def __init__(self, tls=None):
        self.say, self.plan, self.slow, self.asked, self.unlocked, self.warning = 'well', [], 0, [], {}, False
        self.lock = threading.Lock()
        outer = self

        class Handler(BaseHTTPRequestHandler):
            def do_POST(self):
                outer.answer(self)
            do_GET = do_POST

            def log_message(self, *_):
                pass

        self.http = ThreadingHTTPServer(('127.0.0.1', 0), Handler)
        self.http.daemon_threads = True
        if tls:
            self.http.socket = tls.wrap_socket(self.http.socket, server_side=True)
        self.url = '%s://127.0.0.1:%d' % ('https' if tls else 'http', self.http.server_port)
        threading.Thread(target=self.http.serve_forever, daemon=True).start()

    def close(self):
        self.http.shutdown()
        self.http.server_close()

    def of(self, what):
        """the questions of a kind, as {field: value}"""
        with self.lock:
            return [fields for fields in self.asked if fields.get('r') == what]

    def answer(self, http):
        body = http.rfile.read(int(http.headers.get('Content-Length') or 0)).decode()
        fields = dict(parse_qsl(body, keep_blank_values=True))
        fields['agent'] = http.headers.get('User-Agent')
        with self.lock:
            say = self.plan.pop(0) if self.plan else self.say
            fields['path'], fields['at'], fields['say'] = http.path, time.monotonic(), say
            self.asked.append(fields)
        time.sleep(self.slow)
        if say == 'away':
            http.close_connection = True
            http.connection.close()
            return
        status, given = self.well(fields, say)
        text = json.dumps(given).encode()
        if say == 'html':
            status, text = 500, b'<html><body>Internal error</body></html>'
        elif say == 'hotel':
            status, text = 200, b'<html><body>Welcome to our hotel! Please log in.</body></html>'
        elif say == 'cut':
            text = text[:len(text) // 2]
        elif say == 'empty':
            text = b''
        elif say == 'other':
            text = b'{"hello": [1, 2, {"x": null}]}'
        try:
            http.send_response(status)
            http.send_header('Content-Type', 'application/json')
            http.send_header('Content-Length', str(len(text)))
            http.end_headers()
            http.wfile.write(text)
        except OSError:
            pass

    def well(self, fields, say):
        what = fields.get('r')
        if what == 'login2':
            if fields.get('u', '').lower() == NAME.lower() and (fields.get('p') == PASSWORD or (fields.get('t') == TOKEN and say != 'token')):
                return 200, dict(Success=True, User=NAME, Token=TOKEN, Score=0, SoftcoreScore=0, Messages=0)
            return 401, dict(Success=False, Status=401, Code='invalid_credentials', Error='Invalid user/password combination. Please try again.')
        if fields.get('u') != NAME or fields.get('t') != TOKEN or say == 'token':
            return 401, dict(Success=False, Status=401, Code='expired_token', Error='The access token has expired. Please log in again.')
        if what == 'achievementsets':
            if say == 'nogame':
                return 404, dict(Success=False, Status=404, Code='not_found', Error='Unknown game')
            return 200, self.game()
        if what == 'startsession':
            with self.lock:
                done = [dict(ID=number, When=when) for number, when in self.unlocked.items()]
            return 200, dict(Success=True, Unlocks=done, HardcoreUnlocks=[], ServerNow=int(time.time()))
        if what == 'awardachievement':
            if say == 'no':
                return 422, dict(Success=False, Status=422, Code='unprocessable', Error='This achievement cannot be unlocked.')
            with self.lock:
                self.unlocked.setdefault(int(fields['a']), int(time.time()))
            return 200, dict(Success=True, Score=0, SoftcoreScore=5, AchievementID=int(fields['a']),
                             AchievementsRemaining=len(ACHIEVEMENTS) - len(self.unlocked))
        return 200, dict(Success=True)

    def game(self):
        now = int(time.time())
        every = [dict(ID=number, Title=title, Description=text, Flags=3, Points=points, MemAddr=memory, Author='us', BadgeName='00000', Created=now,
                      Modified=now) for number, points, title, text, memory in ACHIEVEMENTS]
        if self.warning:                                    # as the real one does for a program that it does not know
            every.append(dict(ID=101000001, Title='Warning: Unknown Emulator', Description='Hardcore unlocks cannot be earned using this emulator.', Flags=3,
                              Points=0, MemAddr='1=1.300.', Author='', BadgeName='00000', Created=now, Modified=now))
        board = dict(ID=1, Title='Richest', Description='Never to be sent', Mem='STA:0xX%x=1000::CAN:0=1::SUB:0xX%x!=1000::VAL:0xX%x' % ((GELLA,) * 3),
                     Format='VALUE', LowerIsBetter=False, Hidden=False)
        rich = 'Format:Number\nFormatType=VALUE\n\nDisplay:\nHas @Number(0xX%x) Gella\n' % GELLA
        return dict(Success=True, GameId=1, Title='A game of ours', ConsoleId=12, ImageIconUrl='http://127.0.0.1/none.png', RichPresenceGameId=1,
                    RichPresencePatch=rich, Sets=[dict(AchievementSetId=1, GameId=1, Title='Base', Type='core', ImageIconUrl='http://127.0.0.1/none.png',
                                                       Achievements=every, Leaderboards=[board])])
