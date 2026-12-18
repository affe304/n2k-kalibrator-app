# Bygger src/page_app.h från src/app.html och src/page_menu.h från src/meny.js. Körs automatiskt av PlatformIO före bygget
# (extra_scripts), eller för hand: python tools/embed.py
import os
try:
    Import("env")  # noqa: F821 – finns bara i PlatformIO
    root = env["PROJECT_DIR"]  # noqa: F821
    # Versionsnummer: byggnumret från GitHub, annars "dev" vid bygge på egen dator
    env.Append(CPPDEFINES=[("FW_VER", env.StringifyMacro(os.environ.get("GITHUB_RUN_NUMBER", "dev")))])  # noqa: F821
except Exception:
    root = os.path.dirname(os.path.dirname(os.path.abspath(__file__)))
src = os.path.join(root, "src", "app.html")
dst = os.path.join(root, "src", "page_app.h")
html = open(src, encoding="utf-8").read()
assert ')rawliteral"' not in html
out = ('#pragma once\n#include <pgmspace.h>\n// GENERERAD från app.html av tools/embed.py – ändra i app.html\n'
       'const char APP_HTML[] PROGMEM = R"rawliteral(' + html + ')rawliteral";\n')
if not os.path.exists(dst) or open(dst, encoding="utf-8").read() != out:
    open(dst, "w", encoding="utf-8").write(out)
    print("page_app.h uppdaterad")
# Den gemensamma menyn (meny.js) för alla sidor
js = open(os.path.join(root, "src", "meny.js"), encoding="utf-8").read()
assert ')rawliteral"' not in js
out = ('#pragma once\n#include <pgmspace.h>\n// GENERERAD från meny.js av tools/embed.py – ändra i meny.js\n'
       'const char MENU_JS[] PROGMEM = R"rawliteral(' + js + ')rawliteral";\n')
dst = os.path.join(root, "src", "page_menu.h")
if not os.path.exists(dst) or open(dst, encoding="utf-8").read() != out:
    open(dst, "w", encoding="utf-8").write(out)
    print("page_menu.h uppdaterad")
