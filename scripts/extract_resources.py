#!/usr/bin/env python3
"""Extract the game's own resource files and shader sources that the decompilation compiles, from your original files.

Shipped as scripts/extract_resources.py of the decompilation's export (scripts/export/export_decomp.py), which holds
none of the game's pictures or shader text: this script makes them from the original executables and shaders, byte for
byte the files the build expects.

Usage (from the root of the decompilation):
  python scripts/extract_resources.py [--orig DIR] [--out DIR] [--check]

--orig  the folder of the original game files (default original/): DK4HD_jp.exe and DK4HDLauncher.exe without the
        Steam DRM, res/basic.vpo and res/basic.fpo; each is checked by SHA-256 first (README.md) and refused if it
        differs. The EXEs Steam installs are wrapped by its DRM (a .bind section) and are refused.
--out   the root to write under (default: this decompilation, in place)
--check compare with the files under --out and write nothing (exit status 1 on any difference)

What it writes, relative to --out:
  * src/launcher/res/**  every resource file that src/launcher/launcher.rc references, from DK4HDLauncher.exe:
      bmp/<NAME>.bmp            the string-named RT_BITMAPs (BITMAPFILEHEADER + the resource's DIB)
      bmp/bg_<id>.bmp           the numbered RT_BITMAPs (backgrounds)
      ico/icon_<id>.ico         each RT_GROUP_ICON with its RT_ICON images
      cur_136.cur               RT_GROUP_CURSOR 136 with its RT_CURSOR image
      kawanaka_key_157.bin      the custom resource KAWANAKA_KEY 157, raw
    (RT_BITMAP 30994 and 30996 are MFC's own, from afxres.rc, and have no file in res/.)
  * src/dk4hd/res/{bitmap_110.bmp, cursor_112.cur, icon_101.ico}  from DK4HD_jp.exe
  * src/shaders/{basic.vsh, basic.fsh}  the HLSL source, stored verbatim (cp932, CRLF) in the SDBG debug chunk of
    res/basic.vpo and basic.fpo
Only the Python standard library is used.
"""
import argparse
import hashlib
import os
import struct
import sys

ROOT = os.path.dirname(os.path.dirname(os.path.abspath(__file__)))

LAUNCHER = "DK4HDLauncher.exe"
GAME = "DK4HD_jp.exe"
VPO = "res/basic.vpo"
FPO = "res/basic.fpo"
SHA256 = {
    VPO: "8be6b023101f7242615b5183acf4b31c75a3acf42c548d86e93bb9ad665d4b61",
    FPO: "8b498a4d9d57c4ad3b545969720d2a153bae21a2165979079d48da2a49048dda",
    GAME: "d998dd543cc490e7185d810280f8765fb929f240ac8a709e7d2ce665dab11e70",
    LAUNCHER: "3ae60083e465a9388d202bad7761f01c047758404ad44141e7ddb8ffc84fa634",
}
RT_CURSOR, RT_BITMAP, RT_ICON, RT_GROUP_CURSOR, RT_GROUP_ICON = 1, 2, 3, 12, 14
MFC_BITMAPS = {30994, 30996}          # afxres.rc's own bitmaps, not in res/

LRES = "src/launcher/res"
GRES = "src/dk4hd/res"
SHADERS = "src/shaders"


def load_original(orig_dir, name):
    path = os.path.join(orig_dir, name)
    if not os.path.isfile(path):
        sys.exit("error: %s not found (the original game files go in %s; README.md)" % (path, orig_dir))
    with open(path, "rb") as f:
        data = f.read()
    got = hashlib.sha256(data).hexdigest()
    if got != SHA256[name]:
        drm = b".bind\0\0\0" in data[:4096]     # the section that Steam's DRM wrapper adds
        sys.exit("error: %s has SHA-256 %s, not the supported release's %s; refusing to extract from it%s"
                 % (path, got, SHA256[name], "\n  it is wrapped by the Steam DRM (a .bind section): the "
                    "decompilation matches the EXE without it (README.md)" if drm else ""))
    return data


# ----------------------------------------------------------------------------------------------
# PE resources (PE32 and PE32+)
# ----------------------------------------------------------------------------------------------
class Res:
    """The resources of one PE file, by (type, name): {(type, name): (rva, size)}; one language each."""

    def __init__(self, data):
        self.data = data
        e_lfanew, = struct.unpack_from("<I", data, 0x3C)
        if data[e_lfanew:e_lfanew + 4] != b"PE\0\0":
            raise ValueError("not a PE file")
        fh = e_lfanew + 4
        nsec, = struct.unpack_from("<H", data, fh + 2)
        opt_size, = struct.unpack_from("<H", data, fh + 16)
        opt = fh + 20
        pe32plus = struct.unpack_from("<H", data, opt)[0] == 0x20B
        dd = opt + (112 if pe32plus else 96)
        self.sections = []
        for i in range(nsec):
            o = opt + opt_size + 40 * i
            vsize, va, rsize, raw = struct.unpack_from("<IIII", data, o + 8)
            self.sections.append((va, vsize, rsize, raw))
        rva0, _ = struct.unpack_from("<II", data, dd + 8 * 2)       # data directory 2: resources
        base = self.off(rva0)
        self.ents = {}

        def name_of(v):
            if v & 0x80000000:
                o = base + (v & 0x7FFFFFFF)
                n, = struct.unpack_from("<H", data, o)
                return data[o + 2:o + 2 + 2 * n].decode("utf-16le")
            return v

        def walk(off, path):
            nn, ni = struct.unpack_from("<HH", data, base + off + 12)
            for i in range(nn + ni):
                nm, od = struct.unpack_from("<II", data, base + off + 16 + 8 * i)
                p = path + [name_of(nm)]
                if od & 0x80000000:
                    walk(od & 0x7FFFFFFF, p)
                else:
                    rva, size = struct.unpack_from("<II", data, base + od)
                    key = (p[0], p[1])
                    assert key not in self.ents, "two languages of %r" % (key,)
                    self.ents[key] = (rva, size)

        walk(0, [])

    def off(self, rva):
        for va, vsize, rsize, raw in self.sections:
            if va <= rva < va + max(vsize, rsize):
                return raw + rva - va
        raise KeyError(hex(rva))

    def blob(self, typ, name):
        rva, size = self.ents[(typ, name)]
        o = self.off(rva)
        return bytes(self.data[o:o + size])

    def names(self, typ):
        return [n for (t, n) in self.ents if t == typ]


# ----------------------------------------------------------------------------------------------
# File formats
# ----------------------------------------------------------------------------------------------
def bmp_file(dib):
    """BITMAPFILEHEADER + a RT_BITMAP DIB (BITMAPINFOHEADER, BI_RGB)."""
    hs, w, h, planes, bpp, comp = struct.unpack_from("<IiiHHI", dib)
    clr, = struct.unpack_from("<I", dib, 32)
    if hs != 40 or comp != 0:
        raise ValueError("unsupported DIB (header %d, compression %d)" % (hs, comp))
    ncol = clr if clr else ((1 << bpp) if bpp <= 8 else 0)
    return b"BM" + struct.pack("<IHHI", 14 + len(dib), 0, 0, 14 + hs + 4 * ncol) + dib


def ico_file(res, group):
    """.ico of RT_GROUP_ICON <group>: ICONDIR, ICONDIRENTRYs (nID -> file offset), images in group order."""
    b = res.blob(RT_GROUP_ICON, group)
    rsv, typ, n = struct.unpack_from("<HHH", b, 0)
    items = [struct.unpack_from("<BBBBHHIH", b, 6 + 14 * i) for i in range(n)]
    imgs = [res.blob(RT_ICON, it[7]) for it in items]
    out = struct.pack("<HHH", rsv, typ, n)
    off = 6 + 16 * n
    for (w, h, cc, r, planes, bc, nbytes, _), im in zip(items, imgs):
        assert nbytes == len(im)
        out += struct.pack("<BBBBHHII", w, h, cc, r, planes, bc, len(im), off)
        off += len(im)
    return out + b"".join(imgs)


def cur_file(res, group):
    """.cur of RT_GROUP_CURSOR <group>: the RT_CURSOR blobs begin with the hotspot (2 WORDs), the group entries
    give wWidth, wHeight (XOR+AND, doubled), wPlanes, wBitCount, dwBytesInRes, nID."""
    b = res.blob(RT_GROUP_CURSOR, group)
    rsv, typ, n = struct.unpack_from("<HHH", b, 0)
    ents = []
    for i in range(n):
        w, h, planes, bc, nbytes, nid = struct.unpack_from("<HHHHIH", b, 6 + 14 * i)
        blob = res.blob(RT_CURSOR, nid)
        assert nbytes == len(blob)
        hx, hy = struct.unpack_from("<HH", blob)
        dib = blob[4:]
        _, dw, dh, _, _, _, _, _, _, clr_used = struct.unpack_from("<IiiHHIIiiI", dib)
        ents.append((dw, abs(dh) // 2, clr_used, hx, hy, dib))    # bColorCount: the DIB's biClrUsed
    out = struct.pack("<HHH", rsv, typ, n)
    off = 6 + 16 * n
    for dw, dh, ncol, hx, hy, dib in ents:
        out += struct.pack("<BBBBHHII", dw & 0xFF, dh & 0xFF, ncol & 0xFF, 0, hx, hy, len(dib), off)
        off += len(dib)
    return out + b"".join(e[5] for e in ents)


def resource_files(lres, gres):
    """{relative path: bytes} of every resource file of src/{launcher,dk4hd}/res."""
    out = {}
    for name in lres.names(RT_BITMAP):
        if isinstance(name, str):
            out["%s/bmp/%s.bmp" % (LRES, name)] = bmp_file(lres.blob(RT_BITMAP, name))
        elif name not in MFC_BITMAPS:
            out["%s/bmp/bg_%d.bmp" % (LRES, name)] = bmp_file(lres.blob(RT_BITMAP, name))
    for g in lres.names(RT_GROUP_ICON):
        out["%s/ico/icon_%d.ico" % (LRES, g)] = ico_file(lres, g)
    out["%s/cur_136.cur" % LRES] = cur_file(lres, 136)
    out["%s/kawanaka_key_157.bin" % LRES] = lres.blob("KAWANAKA_KEY", 157)
    out["%s/bitmap_110.bmp" % GRES] = bmp_file(gres.blob(RT_BITMAP, 110))
    out["%s/cursor_112.cur" % GRES] = cur_file(gres, 112)
    out["%s/icon_101.ico" % GRES] = ico_file(gres, 101)
    return out


# ----------------------------------------------------------------------------------------------
# Shader sources: the HLSL text in the SDBG (debug) chunk of the compiled shaders
# ----------------------------------------------------------------------------------------------
def sdbg_source(dxbc, filename):
    """The source text of <filename> stored in the SDBG chunk of a DXBC blob, byte for byte (cp932, CRLF).

    Layout as found in res/basic.vpo and basic.fpo (fxc 9.29 /Zi): after the "SDBG" tag and size, a header of
    u32 words whose word 0 is its size, word 5 the file count, word 6 the offset of the file table and word 20 the
    offset of the string data (both relative to the end of the header); a file entry is u32 name offset, name
    length, source offset, source length (relative to the string data)."""
    if dxbc[:4] != b"DXBC":
        raise ValueError("not a DXBC blob")
    n, = struct.unpack_from("<I", dxbc, 28)
    for off in struct.unpack_from("<%dI" % n, dxbc, 32):
        if dxbc[off:off + 4] != b"SDBG":
            continue
        size, = struct.unpack_from("<I", dxbc, off + 4)
        d = off + 8
        h = struct.unpack_from("<21I", dxbc, d)
        strings = d + h[0] + h[20]
        for i in range(h[5]):
            name_off, name_len, src_off, src_len = struct.unpack_from("<4I", dxbc, d + h[0] + h[6] + 16 * i)
            name = dxbc[strings + name_off:strings + name_off + name_len].decode("cp932")
            if name.replace("/", "\\").rsplit("\\", 1)[-1] == filename:
                assert strings + src_off + src_len <= d + size
                return bytes(dxbc[strings + src_off:strings + src_off + src_len])
        raise KeyError("%s not in the SDBG chunk" % filename)
    raise KeyError("no SDBG chunk")


def shader_files(vpo, fpo):
    return {"%s/basic.vsh" % SHADERS: sdbg_source(vpo, "basic.vsh"),
            "%s/basic.fsh" % SHADERS: sdbg_source(fpo, "basic.fsh")}


# ----------------------------------------------------------------------------------------------
def main():
    ap = argparse.ArgumentParser(description=__doc__.split("\n")[0])
    ap.add_argument("--orig", default=os.path.join(ROOT, "original"), help="folder of the original game files")
    ap.add_argument("--out", default=ROOT, help="root to write under (default: this decompilation, in place)")
    ap.add_argument("--check", action="store_true", help="compare with the files under --out; write nothing")
    a = ap.parse_args()

    files = resource_files(Res(load_original(a.orig, LAUNCHER)), Res(load_original(a.orig, GAME)))
    files.update(shader_files(load_original(a.orig, VPO), load_original(a.orig, FPO)))
    bad = 0
    for rel in sorted(files):
        p = os.path.join(a.out, *rel.split("/"))
        old = None
        if os.path.isfile(p):
            with open(p, "rb") as f:
                old = f.read()
        if a.check:
            if old != files[rel]:
                bad += 1
                print("%s: %s" % ("MISSING" if old is None else "DIFFERS", rel))
            continue
        if old != files[rel]:
            os.makedirs(os.path.dirname(p), exist_ok=True)
            with open(p, "wb") as f:
                f.write(files[rel])
            print("wrote", rel)
    if a.check:
        print("%d files checked, %d differ" % (len(files), bad))
        return 1 if bad else 0
    print("%d files up to date under %s" % (len(files), a.out))
    return 0


if __name__ == "__main__":
    sys.exit(main())
