"""Rebuild the board page from the self-contained HTML after editing it."""
from pathlib import Path
base=Path(__file__).resolve().parent
html=(base/'index.html').read_text(encoding='utf-8')
assert html.count('const onBoard=false;')==1 and ')LUMI"' not in html
html=html.replace('const onBoard=false;','const onBoard=true;')
out=base.parent/'firmware/LumiStrip/Page.h'
out.write_text('#pragma once\nstatic const char PAGE[] PROGMEM = R"LUMI('+html+')LUMI";\n',encoding='utf-8')
