#!/usr/bin/env python3
"""Zero-dependency CLI lookup tool for CBNT's bottom-up clean-room function reference
(25,566 documented hypercalls, VTL1 secure calls/syscalls, Ring 0 kernel exports,
NT/Win32k syscalls, ntdll exports & internals, and all 20 intermediate DLL layers).

Examples:
    python Tools/cbnt_doc.py ReadFile
    python Tools/cbnt_doc.py ntdll!NtReadFile
    python Tools/cbnt_doc.py --search "overlapped" --limit 15
    python Tools/cbnt_doc.py kernelbase!ReadFile --json
    python Tools/cbnt_doc.py --stats
"""

from __future__ import annotations

import argparse
import gzip
import json
import pathlib
import sys
from typing import Any


def locate_docs_dir() -> pathlib.Path:
    here = pathlib.Path(__file__).resolve()
    candidates = [
        here.parents[1] / "Audit" / "FunctionDocs",
        here.parents[1] / "Inventory" / "NativeApi" / "FunctionDocs",
        here.parents[2] / "Inventory" / "NativeApi" / "FunctionDocs",
        pathlib.Path.cwd() / "Audit" / "FunctionDocs",
        pathlib.Path.cwd() / "Inventory" / "NativeApi" / "FunctionDocs",
    ]
    for c in candidates:
        if (c / "docs_manifest.json").exists():
            return c
    raise FileNotFoundError(
        "Could not locate docs_manifest.json under Audit/FunctionDocs or Inventory/NativeApi/FunctionDocs"
    )


def print_card(rec: dict[str, Any]) -> None:
    print(f"=== {rec['id']} ===")
    meta = []
    for k, lbl in (
        ("kind", "Kind"),
        ("ssn", "SSN"),
        ("code", "Code"),
        ("ordinal", "Ordinal"),
        ("rva", "RVA"),
        ("cc", "CC"),
        ("kernel_handler", "KernelHandler"),
        ("forwarder", "Forwarder"),
        ("min_build", "MinBuild"),
    ):
        if rec.get(k) is not None and rec.get(k) != "":
            meta.append(f"{lbl}={rec[k]}")
    if rec.get("x86_bytes") is not None:
        meta.append(f"x86Stack={rec['x86_bytes']}B")
    if meta:
        print("  " + " | ".join(meta))
    if rec.get("msdn_url"):
        print(f"  Docs: {rec['msdn_url']}")
    if rec.get("sig"):
        print(f"  Sig : {rec['sig']}")
    print(f"\nSummary:\n  {rec['summary']}")
    if rec.get("transition"):
        print(f"\nBoundary Transition:\n  {rec['transition']}")
    if rec.get("modes"):
        print("\nInternal Behavior / Modes:")
        for m in rec["modes"]:
            print(f"  - {m}")
    for k, lbl in (
        ("objects", "Kernel Objects"),
        ("privs", "Security / Privileges"),
        ("sync", "Synchronization / Locks"),
        ("callees", "Direct Callees"),
        ("syscalls", "Syscall Reach"),
    ):
        if rec.get(k):
            print(f"  {lbl}: {', '.join(rec[k])}")
    if rec.get("callers"):
        print(f"  Callers ({rec.get('caller_count', len(rec['callers'])):,}): {', '.join(rec['callers'])}")
    if rec.get("params"):
        print("\nParameters:")
        for i, p in enumerate(rec["params"]):
            d = p.get("dir", "in") + (", opt" if p.get("opt") else "")
            print(f"  [{i}] {p['name']} ({p['type']}, {d}, {p['w64']}/{p['w86']}B): {p['desc']}")
    print(f"\nReturns:\n  {rec['returns']}")
    if rec.get("errors"):
        print(f"\nPossible Error / Status Codes ({len(rec['errors'])}):\n  {', '.join(rec['errors'])}")
    if rec.get("example"):
        print("\nC++23 Example:")
        for ln in rec["example"].splitlines():
            print(f"  {ln}")
    print()


def main() -> int:
    sys.stdout.reconfigure(encoding="utf-8", errors="replace")
    ap = argparse.ArgumentParser(description="Query CBNT bottom-up clean-room function reference.")
    ap.add_argument("query", nargs="?", help="Symbol name or <dll>!<symbol> (case-insensitive).")
    ap.add_argument("--search", help="Substring search across name & summary.")
    ap.add_argument("--domain", help="Restrict lookup to one domain/DLL stem (e.g. kernelbase, nt_syscalls).")
    ap.add_argument("--limit", type=int, default=10, help="Max matches to print (default: 10).")
    ap.add_argument("--json", action="store_true", help="Emit raw JSON array.")
    ap.add_argument("--stats", action="store_true", help="Print per-domain coverage table.")
    args = ap.parse_args()

    docs_dir = locate_docs_dir()
    manifest = json.loads((docs_dir / "docs_manifest.json").read_text(encoding="utf-8"))

    if args.stats or (not args.query and not args.search):
        print(
            f"CBNT Bottom-Up Reference (Build {manifest['build']}): "
            f"{manifest['total_documented_entries']:,} entries | "
            f"{manifest['total_parameters_documented']:,} params | "
            f"{manifest['total_msdn_backed']:,} Microsoft Learn links | 0 third-party sources"
        )
        for dom, info in manifest["domains"].items():
            print(f"  {dom:20s} {info['count']:6,d} docs | {info['params']:6,d} params | {info['msdn_backed']:5,d} Learn")
        return 0

    want_dom = args.domain.lower() if args.domain else None
    q_sym = (args.query or "").strip()
    if "!" in q_sym:
        dp, q_sym = q_sym.split("!", 1)
        want_dom = dp.lower().removesuffix(".dll").removesuffix(".exe").removesuffix(".sys")
    ql = q_sym.lower()
    sl = (args.search or "").strip().lower()

    dom_keys = list(manifest["domains"].keys())
    if want_dom:
        if want_dom == "ntdll":
            dom_keys = [k for k in ("nt_syscalls", "ntdll_exports", "ntdll_internals") if k in manifest["domains"]]
        elif want_dom in manifest["domains"]:
            dom_keys = [want_dom]
        else:
            dom_keys = [k for k in dom_keys if want_dom in k]

    matches: list[dict[str, Any]] = []
    for dk in dom_keys:
        info = manifest["domains"][dk]
        with gzip.open(docs_dir / info["json_gz"], "rt", encoding="utf-8") as f:
            data = json.load(f)
        for rec in data["functions"]:
            if sl:
                if sl in rec["id"].lower() or sl in rec["summary"].lower():
                    matches.append(rec)
            elif rec["name"].lower() == ql or rec["id"].lower() == ql:
                matches.append(rec)
            if len(matches) >= args.limit:
                break
        if len(matches) >= args.limit:
            break

    if not matches and ql:
        # Fallback substring match on symbol name
        for dk in dom_keys:
            info = manifest["domains"][dk]
            with gzip.open(docs_dir / info["json_gz"], "rt", encoding="utf-8") as f:
                data = json.load(f)
            for rec in data["functions"]:
                if ql in rec["name"].lower():
                    matches.append(rec)
                if len(matches) >= args.limit:
                    break
            if len(matches) >= args.limit:
                break

    if args.json:
        print(json.dumps(matches, indent=2))
        return 0
    if not matches:
        print(f"No matches found for {args.query or args.search!r}.", file=sys.stderr)
        return 1
    for rec in matches:
        print_card(rec)
    return 0


if __name__ == "__main__":
    raise SystemExit(main())
