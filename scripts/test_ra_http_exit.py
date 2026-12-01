#!/usr/bin/env python3
"""ROM-free check of the RetroAchievements exit flush (Windows, WinHTTP).

Compiles scripts/test_ra_http_exit.c with the framework's ra_http.c unchanged
and points it at a loopback HTTP server: a request answered at once is waited
for and delivered ("fast"); one the server holds for 8 s is abandoned after the
3 s limit, with no completion delivered after the shutdown returned ("slow").
No RetroAchievements server, account or ROM is involved.
"""
from pathlib import Path
import argparse, http.server, json, subprocess, sys, threading, time

ROOT = Path(__file__).resolve().parents[1]


class Handler(http.server.BaseHTTPRequestHandler):
    def do_POST(self):
        self.rfile.read(int(self.headers.get("Content-Length", 0)))
        if self.path.startswith("/slow"):
            time.sleep(8)
        body = b'{"Success":true}'
        try:
            self.send_response(200)
            self.send_header("Content-Length", str(len(body)))
            self.end_headers()
            self.wfile.write(body)
        except OSError:
            pass

    def log_message(self, *args):
        pass


def main():
    p = argparse.ArgumentParser(description=__doc__)
    p.add_argument("--compiler", default="clang")
    p.add_argument("--out", type=Path, default=ROOT / ".local/batch-001/ra-http-exit")
    args = p.parse_args()
    out = args.out.resolve()
    if not out.is_relative_to((ROOT / ".local").resolve()):
        p.error("fixture output must remain under .local/")
    out.mkdir(parents=True, exist_ok=True)
    exe = out / "test_ra_http_exit.exe"
    src = ROOT / "snesrecomp/runner/src/achievements"
    subprocess.run([args.compiler, "-std=c11", "-O2", "-Wall", "-Wextra", "-Werror", "-I", str(src),
                    str(ROOT / "scripts/test_ra_http_exit.c"), str(src / "ra_http.c"),
                    "-o", str(exe), "-lwinhttp", "-lpthread"], check=True)
    server = http.server.ThreadingHTTPServer(("127.0.0.1", 0), Handler)
    server.daemon_threads = True
    threading.Thread(target=server.serve_forever, daemon=True).start()
    port = server.server_address[1]
    results = []
    for case in ("fast", "slow"):
        r = subprocess.run([str(exe), case, f"http://127.0.0.1:{port}/{case}"], capture_output=True, text=True,
                           timeout=60)
        print(("ok   " if r.returncode == 0 else "FAIL ") + case + ": " + r.stdout.strip().replace("\n", "; "))
        results.append({"case": case, "passed": r.returncode == 0, "output": r.stdout + r.stderr})
    server.shutdown()
    passed = all(c["passed"] for c in results)
    (out / "receipt.json").write_text(json.dumps({"passed": passed, "cases": results}, indent=2) + "\n")
    sys.exit(0 if passed else 1)


if __name__ == "__main__":
    main()
