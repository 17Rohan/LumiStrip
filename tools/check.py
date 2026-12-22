"""Run portable checks without the board, Spotify, or real passwords."""
from pathlib import Path
import math
import os
import shutil
import socket
import subprocess as sp
import tempfile

root = Path(__file__).resolve().parents[1]
fw = root / 'firmware' / 'LumiStrip'


def run(*args, **opts):
    sp.run(args, cwd=root, check=True, **opts)


def exchange(receiver, sender=None):
    proc = sp.Popen([receiver], stdout=sp.PIPE, text=True)
    try:
        if proc.stdout.readline().strip() != 'Receiver ready':
            raise RuntimeError('Could not start the test receiver on localhost port 14211')
        if sender:
            run('mono', sender)
        else:
            with socket.socket(socket.AF_INET, socket.SOCK_DGRAM) as sock:
                for x in [0, 0.05, 0.25, 0.70, 1, 0]:
                    level = round(255 * math.pow(max(0, x - 0.002), 0.72))
                    sock.sendto(b'LVM1' + bytes([level]), ('127.0.0.1', 14211))
        output, _ = proc.communicate(timeout=10)
        print(output, end='')
        if proc.returncode:
            raise RuntimeError('UDP test failed')
    finally:
        if proc.poll() is None:
            proc.kill()
            proc.wait()


def main(tmp):
    html = (root / 'web/index.html').read_text(encoding='utf-8')
    embedded = html.replace('const onBoard=false;', 'const onBoard=true;')
    page = (fw / 'Page.h').read_text(encoding='utf-8')
    if embedded == html or ('R"LUMI(' + embedded + ')LUMI"') not in page:
        raise ValueError('Run python3 web/embed.py to regenerate Page.h')
    print('Embedded page matches web/index.html.')
    if shutil.which('node'):
        run('node', '--check', '-', input=html.split('<script>')[1].split('</script>')[0], text=True)
        print('Browser script syntax passed.')
    else:
        print('Node unavailable. Skipping JavaScript syntax check.')
    cxx = os.environ.get('CXX', 'c++')
    flags = ['-std=c++17', '-Wall', '-Wextra', '-pedantic']
    shutil.copyfile(fw / 'Config.h', tmp / 'Config.h')
    example = (fw / 'Secrets.example.h').read_text(encoding='utf-8')
    (tmp / 'Secrets.h').write_text(example.replace('=""', '="test-only"'), encoding='utf-8')
    run(cxx, *flags, '-fsyntax-only', '-I', tmp, '-x', 'c++', '-',
        input='#include <Config.h>\nstatic_assert(DATA_PIN == 4);\n', text=True)
    for name in ('engine', 'receiver'):
        run(cxx, *flags, 'tests/' + name + '.cpp', '-o', tmp / name)
    run(tmp / 'engine')
    exchange(tmp / 'receiver')
    if shutil.which('mcs') and shutil.which('mono'):
        exe = tmp / 'PacketTest.exe'
        run('mcs', '-r:System.Windows.Forms', '-r:System.Drawing', '-main:PacketTest',
            '-out:' + str(exe), 'Windows/LumiVU.cs', 'tests/PacketTest.cs')
        exchange(tmp / 'receiver', exe)
    else:
        print('Mono unavailable. Skipping the optional C# sender check.')


if __name__ == '__main__':
    with tempfile.TemporaryDirectory() as work:
        main(Path(work))
