"""Bygger demosidan för GitHub Pages: appen och kalibratorns egna sidor, alla med den simulerade båten.
Körs i CI: python firmware/tools/demo_site.py firmware/src site"""
import re, sys, pathlib
src, out = pathlib.Path(sys.argv[1]), pathlib.Path(sys.argv[2])
out.mkdir(parents=True, exist_ok=True)
app = (src / 'app.html').read_text(encoding='utf-8')
a, b = app.index('// ---------------- Demoläge'), app.index('async function getJ(u){')
shim = '<script>window.KAL_DEMO=1;{\n' + app[a:b] + '\n}</script>'
LINKS = {'/': 'index.html', '/installningar': 'installningar.html', '/enheter': 'enheter.html', '/test': 'test.html', '/ota': 'index.html', '/api/log.csv': 'index.html'}
def fix(html, title):
    for k, v in LINKS.items():
        html = html.replace(f'href="{k}"', f'href="{v}"').replace(f"href='{k}'", f"href='{v}'").replace(f"location.href='{k}'", f"location.href='{v}'")
    html = re.sub(r'<title>.*?</title>', f'<title>{title} – Spruce Hill Calibrator demo</title>', html, count=1)
    return html
# appen: har redan demokoden, behöver bara flaggan
(out / 'index.html').write_text(fix(app.replace('<head><meta charset="utf-8">', '<head><meta charset="utf-8"><script>window.KAL_DEMO=1</script>', 1), 'Segling'), encoding='utf-8')
for hdr, name, title in [('page_settings.h', 'installningar.html', 'Inställningar'), ('page_devices.h', 'enheter.html', 'Enheter'), ('page_test.h', 'test.html', 'Testsida')]:
    t = (src / hdr).read_text(encoding='utf-8')
    m = re.search(r'R"rawliteral\((.*?)\)rawliteral"', t, re.S)
    html = m.group(1).replace('<head>', '<head>' + shim, 1)
    (out / name).write_text(fix(html, title), encoding='utf-8')
(out / 'meny.js').write_text((src / 'meny.js').read_text(encoding='utf-8'), encoding='utf-8')
print('demo:', ', '.join(p.name for p in out.iterdir()))
