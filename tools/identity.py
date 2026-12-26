"""What an address of the original and a symbol of ours stand for, so that tools/decomp.py fingerprint can
compare the two bodies of a function.

Symbols are resolved to the original's addresses as tools/reloccheck.py does; a call or global of ours that has
no address pairs with one of the original's that nothing else matches. Run a full `make match` first, or the
names that other files define stay unresolved.
"""
import collections
import re
import struct

import coff
import match
import pefile
import reloccheck
from vc8 import fingerprint, project

PAD = b"\xcc\x90"
# an unannotated extern whose name says where it is
ADDRESS_NAME = re.compile(r"(?:FUN|Unk|unk|DAT)_?0*([4-9a-f][0-9a-f]{5})(?!\w)")
# CRT helpers cl calls on its own, under the names our objects give them
HELPERS = {0x73c990: "__ftol2_sse", 0x73ca3b: "@__security_check_cookie@4", 0x73cb80: "_memset",
           0x73cc00: "__allshl"}


def undecorate(name):
    """The C name of a symbol, also of a Windows API we declared with C++ linkage."""
    if mangled := re.match(r"\?(\w+)@@YG", name):
        return mangled[1]
    return re.sub(r"@\d+$", "", name).lstrip("_@")


class Symbols:
    """What an address of the original or a symbol of ours stands for, so that
    both sides compare. An identity is an address, or a tagged tuple."""

    def __init__(self, checker, exe):
        self.checker, self.exe = checker, exe
        exe.pe.parse_data_directories(directories=[pefile.DIRECTORY_ENTRY["IMAGE_DIRECTORY_ENTRY_IMPORT"]])
        self.imports = {i.address: i.name.decode() for e in exe.pe.DIRECTORY_ENTRY_IMPORT
                        for i in e.imports if i.name}
        self.import_names = set(self.imports.values())
        rdata = next(s for s in exe.pe.sections if s.Name.startswith(b".rdata"))
        self.rdata = range(exe.base + rdata.VirtualAddress,
                           exe.base + rdata.VirtualAddress + rdata.Misc_VirtualSize)
        self.names = {a: n for n, found in checker.glob.items() for a in found} | match.load_names() | HELPERS
        self.shared = {n for n, k in collections.Counter(self.names.values()).items() if k > 1}

    def address(self, va, size=0):
        """Identity of the original's `va`; `size` bytes of read-only data count by value."""
        va = self.exe.thunk(va)
        if va in self.imports:
            return "import", self.imports[va]
        if not size:
            head = self.exe.read(va, 6)
            if head[:2] == b"\xff\x25" and (slot := struct.unpack_from("<I", head, 2)[0]) in self.imports:
                return "import", self.imports[slot]
        elif va in self.rdata:
            return "const", self.exe.read(va, size)
        return va

    def ours(self, tu, sym, addend, size):
        """Identity of our symbol plus addend; ("?", name) when nothing says where it is."""
        raw = sym.name
        if raw.startswith("__imp_"):
            return "import", undecorate(raw[len("__imp_"):])
        if raw.startswith("__real@"):
            return "const", bytes.fromhex(raw[len("__real@"):])[::-1]
        if raw.startswith(("??_C@", "$SG")) and sym.section_idx > 0:
            text = reloccheck.literal(tu.secs, sym, addend)
            return "const", text[:size] if size else text
        found = self.checker.resolve(tu, sym)
        if isinstance(found, str):
            name = tu.dem.get(raw, raw)
            if hexed := ADDRESS_NAME.search(name):
                found = int(hexed[1], 16)
            elif undecorate(raw) in self.import_names:
                return "import", undecorate(raw)
            else:
                return "?", name
        return self.address(found + addend, size)

    def show(self, key):
        if isinstance(key, int):
            name = self.names.get(key)
            return f"{name} (0x{key:08x})" if name in self.shared else name or f"0x{key:08x}"
        kind, value = key
        if kind == "import":
            return f"[{value}]"
        if kind == "through":
            return f"through {self.show(value)}"
        if kind == "indirect":
            return f"indirect {value}"
        if kind == "const":
            if len(value) in (4, 8):
                return f"const {struct.unpack('<f' if len(value) == 4 else '<d', value)[0]!r} ({value.hex()})"
            return f"const {value!r}"
        return match.untemplate(value)


def built():
    """The compiled files with an annotated function, as build/ has them."""
    return [reloccheck.TU(src, match.obj_path(src)) for src in reloccheck.sources()
            if match.annotations(src) and match.obj_path(src).exists()]


def facts(symbols, original, src, addr, name, obj):
    """The project.Facts of the annotated function `name`, whose compiled file is `obj`."""
    tu = reloccheck.TU(src, obj)
    symbol = tu.symbol(addr, name)
    section = tu.secs[symbol.section_idx - 1]
    code = section.content[symbol.value:]
    fields = {r.address - symbol.value: r.symbol for r in section.relocations
              if r.address >= symbol.value and r.type in (coff.DIR32, coff.REL32)}
    size = original.size(addr, len(code))
    retail = symbols.exe.read(addr, size).rstrip(PAD)

    def theirs(i, at, value, n):
        if addr <= value < addr + len(retail):
            return "local", value
        return symbols.address(value, n) if match.IMG_LO <= value < match.IMG_HI else None

    def ours(i, at, value, n):
        offset = i.address - addr + at
        if offset not in fields:
            return None
        sym = fields[offset]
        addend = struct.unpack_from("<i", code, offset)[0]
        if sym.section_idx == symbol.section_idx:
            return "local", addr + sym.value - symbol.value + addend
        return symbols.ours(tu, sym, addend, n)

    return project.Facts(fingerprint.features(retail, addr, theirs), fingerprint.features(code, addr, ours),
                         symbols.show, original.exact(addr, code, fields), size)
