#!/usr/bin/env python3
"""Sets up a decomp-permuter folder for one function of the Metrowerks code.

    permuter_import.py src/unk/unk_2CD5F0.c func_002CDA30 [--c ATTEMPT.c] [--if0] [-o build/permuter/NAME]

The folder (default build/permuter/<function>, git-ignored) holds what tools/permuter/permuter.py needs:
  base.c       the C attempt plus the file's declarations (the file preprocessed, the other functions dropped)
  target.o     the original function, assembled from asm/nonmatchings/.../NAME.s
  compile.sh   mwccps2 through wibo with the flags configure.py gives the file (the call of scripts/fdiff.py)
  settings.toml  compiler_type = "mwcc", the r5900 objdump
Where the C attempt comes from (first that applies):
  --c FILE     a file holding the function (and the helper declarations it needs)
  --if0        the `#if 0 ... #endif` block just above the INCLUDE_ASM line (the parked near-miss of the round notes)
  otherwise    the function written in the C file, when it is already C (to improve a function that differs)
Then run it with scripts/permuter_run.py, or by hand: tools/permuter/permuter.py FOLDER -j8 --stop-on-zero.
`score 0` in the permuter means the compiled function is identical to the original (relocations compared by name);
check the result with scripts/fdiff.py before applying it (permuter_run.py does this).
Needs tools/permuter (git clone https://github.com/simonlindholm/decomp-permuter tools/permuter; pip install toml
Levenshtein in the venv) and cpp.
"""

import argparse
import re
import shlex
import shutil
import subprocess
import sys
from pathlib import Path

ROOT = Path(__file__).resolve().parent.parent
sys.path.insert(0, str(ROOT))
sys.path.insert(0, str(ROOT / "scripts"))

KEEP_HEAD = re.compile(r"^\s*(typedef|struct|union|enum)\b")


KNR_HEAD = re.compile(r"^[^;(){}=]*\(\s*\w+(?:\s*,\s*\w+)*\s*\)\s*[^;(){}]+;$")


class PreprocessError(RuntimeError):
    pass


def preprocess(path):
    # a library file copied from another decompilation names its own header folders (`ext-include: repo:dir,dir`,
    # configure.py's gcc_extra_includes): without them cpp fails on its #include lines
    head = Path(path).read_text(errors="replace")[:800]
    ext = [f"-I{ROOT / 'include' / 'ext' / repo / d}" for repo, dirs in re.findall(r"ext-include:\s*(\w+):(\S+)", head)
           for d in dirs.split(",")]
    # macOS `cpp` is clang in traditional mode, which keeps `//` comments: run clang -E there
    pp = ["clang", "-E", "-x", "c"] if sys.platform == "darwin" else ["cpp"]
    cmd = [*pp, "-P", "-undef", "-D__MWERKS__", "-D__attribute__(x)=", f"-I{ROOT / 'include'}", f"-I{ROOT / 'src'}",
           *ext, str(path)]
    r = subprocess.run(cmd, capture_output=True, text=True, cwd=ROOT, timeout=120, stdin=subprocess.DEVNULL)
    if r.returncode:
        # an ordinary exception, not SystemExit: a multiprocessing worker that raises SystemExit dies without
        # handing its task back, and Pool.imap_unordered then waits forever (sim_clone.py hung 13 h on this)
        raise PreprocessError(r.stderr[:2000])
    return r.stdout


def chunks(text):
    """Top-level pieces of a preprocessed C file: declarations up to `;` and definitions up to their closing brace."""
    out, depth, cur = [], 0, ""
    for ch in text:
        cur += ch
        if ch == "{":
            depth += 1
        elif ch == "}":
            depth -= 1
            if depth == 0 and not KEEP_HEAD.match(cur) and "=" not in cur.split("{")[0]:
                out.append(cur.strip())
                cur = ""
        elif ch == ";" and depth == 0:
            if KNR_HEAD.match(cur.strip()):
                continue  # `void f(p) u8 *p; {`: the parameter declarations of a K&R definition
            out.append(cur.strip())
            cur = ""
    if cur.strip():
        out.append(cur.strip())
    return out


def is_function_def(chunk):
    head = chunk.split("{")[0]
    return chunk.endswith("}") and "(" in head and not KEEP_HEAD.match(chunk) and "=" not in head


def function_name(chunk):
    # the head only (up to the body's brace): a regex over the whole body backtracks for minutes on big functions
    m = re.match(r"[^(]*?(\w+)\s*\(", chunk.split("{")[0])
    return m.group(1) if m else None


def find_if0(src, name):
    """The text of the `#if 0` block just above the INCLUDE_ASM line of `name`, without the trailing comments."""
    m = re.search(rf'^INCLUDE_ASM\(\s*"[^"]+"\s*,\s*{re.escape(name)}\s*\);', src, re.M)
    if not m:
        return None
    before = src[:m.start()].rstrip("\n")
    end = before.rfind("#endif")
    start = before.rfind("#if 0", 0, end)
    if end < 0 or start < 0 or before[end:].strip() != "#endif":
        return None
    body = before[start + len("#if 0"):end]
    body = "\n".join(l for l in body.splitlines() if not l.strip().startswith("//"))
    return body.strip() + "\n"


def main():
    ap = argparse.ArgumentParser(description=__doc__, formatter_class=argparse.RawDescriptionHelpFormatter)
    ap.add_argument("src", type=Path)
    ap.add_argument("name")
    ap.add_argument("--c", type=Path)
    ap.add_argument("--if0", action="store_true")
    ap.add_argument("-o", "--out", type=Path)
    args = ap.parse_args()
    import configure
    src_path = (ROOT / args.src) if not args.src.is_absolute() else args.src
    src = src_path.read_text()
    out = args.out or ROOT / "build" / "permuter" / args.name
    out.mkdir(parents=True, exist_ok=True)
    for old in out.glob("output-*"):
        shutil.rmtree(old)
    folder = re.search(rf'^INCLUDE_ASM\(\s*"([^"]+)"\s*,\s*{re.escape(args.name)}\s*\);', src, re.M)
    if folder:
        asm = ROOT / folder.group(1) / f"{args.name}.s"
    else:
        found = list((ROOT / "asm" / "nonmatchings").rglob(f"{args.name}.s"))
        if not found:
            raise SystemExit(f"no asm for {args.name}")
        asm = found[0]
    # the attempt: the parked `#if 0` block switched on (so the file's macros and typedefs apply to it), or the given
    # C put where the INCLUDE_ASM line is; every other function of the file is dropped below
    inc = re.search(rf'^INCLUDE_ASM\(\s*"[^"]+"\s*,\s*{re.escape(args.name)}\s*\);', src, re.M)
    if args.c:
        if not inc:
            raise SystemExit("no INCLUDE_ASM line for the function")
        scratch_src = src[:inc.start()] + args.c.read_text() + "\n" + src[inc.end():]
    elif args.if0:
        before = src[:inc.start()].rstrip("\n") if inc else ""
        end = before.rfind("#endif")
        start = before.rfind("#if 0", 0, end)
        if not inc or end < 0 or start < 0 or before[end:].strip() != "#endif":
            raise SystemExit("no #if 0 block above the INCLUDE_ASM line")
        scratch_src = src[:start] + "#if 1" + src[start + len("#if 0"):]
    else:
        scratch_src = src
    # context: the file with every function definition and INCLUDE_ASM dropped
    tmp = out / "_ctx.c"
    tmp.write_text(scratch_src)
    ctx = preprocess(tmp)
    tmp.unlink()
    pieces = chunks(ctx)
    keep, mine = [], None
    protos = []
    for c in pieces:
        if is_function_def(c):
            if function_name(c) == args.name:
                mine = c
            else:
                # the other functions of the file stay callable: a prototype from their header (when nothing declares them)
                header = c.split("{")[0].strip()
                knr = re.match(r"^(.*?\b\w+)\s*\([^()]*\)\s*\S", header, re.S)  # `void f(p) u8 *p;` (K&R definition)
                protos.append((function_name(c), (knr.group(1) + "();") if knr else header + ";"))
            continue
        keep.append(c)
    for fname, proto in protos:
        if fname and fname != args.name and not any(re.search(r"\b%s\s*\(" % re.escape(fname), k) for k in keep) \
                and "asm" not in proto.split("(")[0].split():
            keep.append(proto)
    if not mine:
        raise SystemExit("no C function found for the attempt")
    # the file's own prototype of the function is dropped (it could clash with the attempt's), an unprototyped
    # `extern void f();` is kept (a table of the file may name the function); drop duplicates of identical lines
    seen, uniq = set(), []
    for c in keep:
        if re.search(r"\b%s\s*\(" % re.escape(args.name), c) and not is_function_def(c) \
                and not re.search(r"\b%s\s*\(\s*\)\s*;?$" % re.escape(args.name), c):
            continue  # the file's own prototype of the function would clash with the attempt's
        if c not in seen:
            seen.add(c)
            uniq.append(c)
    # data of the file that names the function (a table of function pointers) needs it declared: the attempt's own
    # header as the prototype (the file's prototypes were dropped above, so this one cannot clash)
    use = next((i for i, c in enumerate(uniq) if re.search(r"\b%s\b" % re.escape(args.name), c)), None)
    declared = any(re.search(r"\b%s\s*\(\s*\)\s*;?$" % re.escape(args.name), c) for c in uniq)
    if use is not None and not declared:
        uniq.insert(use, mine.split("{")[0].strip() + ";")
    (out / "base.c").write_text("\n".join(c if c.endswith(("}", ";")) else c + ";" for c in uniq) + "\n\n" + mine + "\n")
    # gcc-style asm statements (VU0 code): pycparser refuses them, so they become B3ASM_k(...) calls in base.c and
    # the compile puts them back (scripts/fastperm/asmwrap.py)
    wrap = []
    if re.search(r"\b(?:__asm__|asm)\s*(?:volatile|__volatile__)?\s*\(", (out / "base.c").read_text()):
        r = subprocess.run([sys.executable, str(ROOT / "scripts/fastperm/asmwrap.py"), "hide", str(out / "base.c"),
                            str(out / "asm.json")], capture_output=True, text=True)
        if r.returncode == 0 and r.stdout.strip() != "0":
            wrap = [sys.executable, str(ROOT / "scripts/fastperm/asmwrap.py"), "run", str(out / "asm.json")]
    else:
        (out / "asm.json").unlink(missing_ok=True)
    # target.o
    tgt = out / "target.s"
    tgt.write_text(f'.include "macro.inc"\n.set gp=64\n' + asm.read_text())
    as_cmd = [str(ROOT / "tools/binutils/mips-ps2-decompals-as"), *configure.AS_FLAGS.split(), str(tgt),
              "-o", str(out / "target.o")]
    r = subprocess.run(as_cmd, capture_output=True, text=True, cwd=ROOT)
    if r.returncode:
        raise SystemExit("assembling the target failed:\n" + r.stderr)
    # compile.sh
    rel = src_path.resolve().relative_to(ROOT)
    flags = configure.mwcc_flags(rel)
    (out / "compile.sh").write_text(f"""#!/bin/bash
# input.c -o output.o, as the permuter calls it: the compiler call of scripts/fdiff.py for {rel}
ROOT={shlex.quote(str(ROOT))}
abspath() {{ case "$1" in /*) echo "$1";; *) echo "$PWD/$1";; esac; }}  # (BSD realpath has no -m)
IN=$(abspath "$1"); OUT=$(abspath "$3")
cd "$ROOT"
MWCIncludes="$ROOT/include" {" ".join(shlex.quote(w) for w in wrap)} "$ROOT/tools/wibo" "$ROOT/tools/mwcps2/{configure.MWCC_VERSION}/mwccps2.exe" -c {flags} "$IN" -o "$OUT"
""")
    (out / "compile.sh").chmod(0o755)
    # fast.json: scripts/fastperm/perm.py runs the same call without bash (wibo is static: no zygote for it)
    import json
    (out / "fast.json").write_text(json.dumps({
        "kind": "mwcc", "cwd": str(ROOT), "env": {"MWCIncludes": str(ROOT / "include")},
        "argv": [*wrap, str(ROOT / "tools/wibo"), str(ROOT / "tools/mwcps2" / configure.MWCC_VERSION / "mwccps2.exe"), "-c",
                 *shlex.split(flags), "{in}", "-o", "{out}"]}))
    objdump = ROOT / "tools/binutils/mips-ps2-decompals-objdump"
    (out / "settings.toml").write_text(f'func_name = "{args.name}"\ncompiler_type = "mwcc"\n'
                                       f'objdump_command = "{objdump} -drz -m mips:5900"\n')
    (out / "function.txt").write_text(args.name + "\n")
    # sanity: does it compile, and how far is it
    (out / "base.o").unlink(missing_ok=True)
    r = subprocess.run(["bash", str(out / "compile.sh"), str(out / "base.c"), "-o", str(out / "base.o")])
    print(f"{out}: " + ("base.c compiles" if (out / "base.o").exists() else "base.c does NOT compile (fix base.c by hand)"))


if __name__ == "__main__":
    main()
