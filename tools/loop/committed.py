#!/usr/bin/env python3
"""How close the committed body of a function comes: tools/loop/committed.py 0xADDR|NAME"""
import os
import shutil
import subprocess
import sys
from pathlib import Path

sys.path.insert(0, str(Path(__file__).resolve().parents[1]))
import decomp  # noqa: E402
import attempt  # noqa: E402
import fuzzy  # noqa: E402
import match  # noqa: E402
from vc8 import fingerprint, project  # noqa: E402


def main(selector):
    """Print `committed DISTANCE SCORE` (tools/fuzzy.py's score) of the body HEAD has for a function,
    compiled in today's file; nothing when the function still reads the same, HEAD has no body of it, or
    that body no longer compiles here. tools/lb.py holds each round against it."""
    (src, addr, name, _), = decomp.targets([selector])
    old = subprocess.run(["git", "show", f"HEAD:{src.relative_to(match.ROOT).as_posix()}"], cwd=match.ROOT,
                         capture_output=True)
    if old.returncode:
        return 0
    old, now = old.stdout.decode("latin-1"), src.read_text(encoding="latin-1")
    try:
        a, _, b = attempt.span(old, addr)
    except (ValueError, LookupError):
        return 0
    c, _, d = attempt.span(now, addr)
    if old[a:b] == now[c:d]:
        return 0
    work = match.BUILD / "committed" / str(os.getpid())
    work.mkdir(parents=True, exist_ok=True)
    copy, obj = work / src.name, work / "out.obj"
    try:
        copy.write_text(now[:c] + old[a:b] + now[d:], encoding="latin-1")
        if attempt.cl(src, copy, f"/FoZ:{obj}").returncode:
            return 0
        match.compile_all([src])
        found = decomp.GAME.facts(project.Function(src, addr, name, name), obj)
        distance = 0 if found.exact else fingerprint.compare(found.original, found.ours, found.show)[1]
        score = fuzzy.measure(decomp.GAME.original, match.functions_in_obj(obj), src, addr, name)[0]
        print(f"committed {distance} {score:.1f}")
    finally:
        shutil.rmtree(work, ignore_errors=True)
    return 0


if __name__ == "__main__":
    if len(sys.argv) != 2 or sys.argv[1].startswith("-"):
        sys.exit(__doc__)
    sys.exit(main(sys.argv[1]))
