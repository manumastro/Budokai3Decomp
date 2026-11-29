#!/usr/bin/env python3
"""gcc-style `__asm__ volatile (...)` statements for the permuter, whose C parser (pycparser) refuses them.

    asmwrap.py hide base.c asm.json      in base.c, each input-only asm statement becomes `B3ASM_k(in0, in1, ...);`
                                         (asm.json keeps each statement with its inputs as @0@, @1@, ...)
    asmwrap.py run asm.json COMPILER...  the compiler call with every `B3ASM_k(...)` of the input file put back
                                         (the input is the argument after -c's options that ends in .c)

permuter_import.py calls `hide` when the attempt has such statements and then puts `run` in front of the compile
(compile.sh and fast.json), so the permuter moves the asm statement around and rewrites its operands like a call.
Statements with outputs (`"=r"(x)`) are left alone: the import then fails as before.
"""

import json
import os
import re
import subprocess
import sys
import tempfile


def balanced(text, i):
    """Index after the parenthesis that closes the one at text[i]; strings and chars skipped."""
    depth, n = 0, len(text)
    while i < n:
        c = text[i]
        if c in "\"'":
            j = i + 1
            while j < n and text[j] != c:
                j += 2 if text[j] == "\\" else 1
            i = j + 1
            continue
        if c == "(":
            depth += 1
        elif c == ")":
            depth -= 1
            if depth == 0:
                return i + 1
        i += 1
    raise ValueError("unbalanced")


def split_top(text, sep):
    """Split at `sep` outside parentheses and strings."""
    out, depth, cur, i = [], 0, "", 0
    while i < len(text):
        c = text[i]
        if c in "\"'":
            j = i + 1
            while j < len(text) and text[j] != c:
                j += 2 if text[j] == "\\" else 1
            cur += text[i:j + 1]
            i = j + 1
            continue
        if c == "(":
            depth += 1
        elif c == ")":
            depth -= 1
        if c == sep and depth == 0:
            out.append(cur)
            cur = ""
        else:
            cur += c
        i += 1
    out.append(cur)
    return out


ASM_RE = re.compile(r"\b(?:__asm__|asm)\s*(?:volatile|__volatile__)?\s*\(")


def hide(text):
    stmts, out, pos = [], "", 0
    for m in ASM_RE.finditer(text):
        if m.start() < pos:
            continue
        end = balanced(text, m.end() - 1)
        semi = re.match(r"\s*;", text[end:])
        if not semi:
            continue
        inner = text[m.end():end - 1]
        parts = split_top(inner, ":")
        if len(parts) < 3 or parts[1].strip():
            continue  # no inputs, or outputs: leave it
        ins = [p.strip() for p in split_top(parts[2], ",") if p.strip()]
        exprs, tmpl_ins = [], []
        for k, op in enumerate(ins):
            mm = re.match(r'(".*?")\s*\((.*)\)\s*$', op, re.S)
            if not mm:
                break
            exprs.append(mm.group(2).strip())
            tmpl_ins.append(f"{mm.group(1)}(@{k}@)")
        else:
            tmpl = text[m.start():m.end()] + parts[0] + ":" + parts[1] + ": " + ", ".join(tmpl_ins) + \
                ("".join(":" + p for p in parts[3:])) + ")"
            k = len(stmts)
            stmts.append(tmpl)
            out += text[pos:m.start()] + f"B3ASM_{k}(" + ", ".join(exprs) + ")"
            pos = end
    return out + text[pos:], stmts


def unhide(text, stmts):
    out, pos = "", 0
    for m in re.finditer(r"\bB3ASM_(\d+)\s*\(", text):
        if m.start() < pos:
            continue
        end = balanced(text, m.end() - 1)
        args = [a.strip() for a in split_top(text[m.end():end - 1], ",")]
        s = stmts[int(m.group(1))]
        for k, a in enumerate(args):
            s = s.replace(f"@{k}@", a)
        out += text[pos:m.start()] + s
        pos = end
    return out + text[pos:]


def main():
    if sys.argv[1] == "hide":
        path, js = sys.argv[2], sys.argv[3]
        text, stmts = hide(open(path).read())
        open(path, "w").write(text)
        json.dump(stmts, open(js, "w"), indent=1)
        print(len(stmts))
        return
    assert sys.argv[1] == "run"
    stmts = json.load(open(sys.argv[2]))
    argv = sys.argv[3:]
    idx = next(i for i, a in enumerate(argv) if a.endswith(".c") and os.path.exists(a))
    fd, tmp = tempfile.mkstemp(suffix=".c", dir=os.path.dirname(os.path.abspath(argv[idx])))
    try:
        with os.fdopen(fd, "w") as f:
            f.write(unhide(open(argv[idx]).read(), stmts))
        argv[idx] = tmp
        sys.exit(subprocess.run(argv).returncode)
    finally:
        os.unlink(tmp)


if __name__ == "__main__":
    main()
