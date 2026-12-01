#!/usr/bin/env python3
"""ROM-free fixture: RetroAchievements blocks (src/iog_ra.c).

Compiles scripts/test_iog_ra.c, which includes the actual src/iog_ra.c,
against stub host headers and runs every case: the decision for cheats,
Randomizer, New Game+ ($0B54), Apocalypse Gaia and the European language ROM
text; the empty GaiaLabs conflict table; the per-frame check (speculative
frames ignored, one report per session, reset by the mod activation); and the
User-Agent product name. Nothing reaches the network or a ROM.
"""
from pathlib import Path
import argparse
import json
import re
import subprocess
import sys

ROOT = Path(__file__).resolve().parents[1]
STUBS = {
    "common_cpu_infra.h": '''#pragma once
#include "snes/snes.h"
''',
    "common_rtl.h": '''#pragma once
#include <stdbool.h>
bool RtlSpeculativeFrame(void);
''',
    "snes/snes.h": '''#pragma once
#include <stdint.h>
typedef struct Snes { uint8_t *ram; void *cart; uint32_t input1_currentState; } Snes;
extern Snes *g_snes;
''',
    "snes_ra.h": '''#pragma once
void SnesRa_SetBlocked(const char *why);
void SnesRa_SetClientName(const char *name);
''',
    "mod_runtime.h": '''#pragma once
#define SNES_MOD_CONSTRUCTOR(name) void name(void)
int snes_mod_runtime_feature_enabled_c(const char *package_id, const char *feature_id);
''',
}
CASES = ["decision", "conflicts", "frame", "user-agent"]


def main():
    p = argparse.ArgumentParser(description=__doc__)
    p.add_argument("--compiler", default="clang")
    p.add_argument("--out", type=Path, default=ROOT / ".local/batch-001/ra-fixture")
    args = p.parse_args()
    out = args.out.resolve()
    if not out.is_relative_to((ROOT / ".local").resolve()):
        p.error("fixture output must remain under .local/")
    include = out / "include"
    for name, text in STUBS.items():
        path = include / name
        path.parent.mkdir(parents=True, exist_ok=True)
        path.write_text(text)
    exe = out / "test_iog_ra.exe"
    subprocess.run([args.compiler, "-std=c11", "-O2", "-Wall", "-Wextra", "-Werror",
                    "-I", str(include), "-I", str(ROOT / "src"),
                    str(ROOT / "scripts/test_iog_ra.c"), "-o", str(exe)], check=True)
    results = []
    for case in CASES:
        r = subprocess.run([str(exe), case], capture_output=True, text=True)
        passed = r.returncode == 0
        print(("ok   " if passed else "FAIL ") + case)
        for line in (r.stdout + r.stderr).strip().splitlines():
            if not line.startswith("PASS "):
                print("     " + line)
        m = re.search(r"PASS (\d+)", r.stdout)
        results.append({"case": case, "passed": passed, "assertions": int(m.group(1)) if m else 0})
    report = {"passed": all(c["passed"] for c in results), "cases": results}
    (out / "receipt.json").write_text(json.dumps(report, indent=2) + "\n")
    print(json.dumps({"passed": report["passed"], "assertions": sum(c["assertions"] for c in results),
                      "failed": [c["case"] for c in results if not c["passed"]]}))
    if not report["passed"]:
        sys.exit(1)


if __name__ == "__main__":
    main()
