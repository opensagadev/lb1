#!/usr/bin/env python3
"""The shared decomp tools for this repository: tools/decomp.py TOOL ARGUMENTS...

    tools/decomp.py whyline 0x0041de50       # address or name of a // FUNCTION: or // STUB:
    tools/decomp.py TOOL --help

The tools are in the submodule tools/decomp-tools. Lb1 is all they have to know about this repository. The scripts
beside this one get them with `import decomp` first, then `from vc8 import ...` or `from annotated import ...`.
"""
import sys
from pathlib import Path

HERE = Path(__file__).resolve().parent
sys.path[:0] = [str(HERE / d) for d in (".", "decomp-tools")]
if not (HERE / "decomp-tools/annotated").is_dir():
    sys.exit("tools/decomp-tools is empty or old: run git submodule update --init tools/decomp-tools")
import annotated  # noqa: E402
import match  # noqa: E402
from annotated import game  # noqa: E402
from vc8 import project  # noqa: E402


class Lb1(game.Game):
    helpers = {0x73c990: "__ftol2_sse", 0x73ca3b: "@__security_check_cookie@4", 0x73cb80: "_memset", 0x73cc00: "__allshl"}
    notes = match.ROOT / "brain/fn"
    function_tool = "tools/lb.py"

    def compiler(self, unit):
        return match.vc8_bin(unit)


GAME = Lb1()
project.setup(GAME)

if __name__ == "__main__":
    sys.exit(annotated.run(GAME))
