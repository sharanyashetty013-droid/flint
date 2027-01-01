# Compiles web/engine.cpp to WebAssembly and puts it inside docs/index.html.
# Needs: pip install ziglang
import base64, re, subprocess, sys
subprocess.run([sys.executable, "-m", "ziglang", "c++", "-target", "wasm32-wasi", "-O2", "-s",
    "-fno-exceptions", "-mexec-model=reactor", "web/engine.cpp", "-o", "web/engine.wasm"], check=True)
b = base64.b64encode(open("web/engine.wasm", "rb").read()).decode()
s = open("docs/index.html", encoding="utf-8").read()
s = re.sub(r"const WASM='[^']*'", lambda m: "const WASM='" + b + "'", s)
open("docs/index.html", "w", encoding="utf-8", newline="\n").write(s)
