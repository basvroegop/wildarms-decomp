import sys
from pathlib import Path
sys.path[:0] = ['port/tests', 'port/tools']
import lower
from lower import ON
lower.OUT = Path('build/port/mainmenu')
lower.OUT.mkdir(parents=True, exist_ok=True)
def one(size):
    try:
        lower.run(sys.argv[1] + '-' + size, sys.argv[1], '--second=' + size, '--second-screen', keep=True)
        return 'ok'
    except AssertionError as e:
        return str(e)
print(list(lower.POOL.map(one, sys.argv[2:] or ['1240x1080'])))
