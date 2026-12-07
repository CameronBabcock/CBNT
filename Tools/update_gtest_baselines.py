"""Auto-update CBNT Google Test contract expectations and baselines when drift is detected.

Usage examples:
  # Preview detected differences without touching files:
  python Tools/update_gtest_baselines.py --dry-run

  # Run live suites, update any drifted GTest C++ tables & baseline JSON snapshots:
  python Tools/update_gtest_baselines.py

  # Update drifted tests, rebuild Release|x64 via MSBuild, and re-verify strictly (0 failures):
  python Tools/update_gtest_baselines.py --rebuild

  # Also update reference syscall numbers (NtSyscallNumbers.h + PerFunctionTests.cpp expectedSsn):
  python Tools/update_gtest_baselines.py --update-ssn --rebuild

  # Run in CI check mode (no edits; exits 1 if any behavioral drift or regression is detected):
  python Tools/update_gtest_baselines.py --check-only
"""

from __future__ import annotations

import argparse
import json
import os
import re
import subprocess
import sys
from datetime import datetime, timezone
from pathlib import Path
from typing import Any


def _find_repo_root(start: Path) -> Path:
    cur = start.resolve()
    for cand in (cur, *cur.parents):
        if (cand / "Tests" / "native" / "PerFunctionTests.cpp").exists() and (
            cand / "Tests" / "layers" / "LayerPerFunctionTests.cpp"
        ).exists():
            return cand
    return start.resolve().parent


def _find_msbuild(explicit: str | None) -> Path | None:
    import shutil

    if explicit:
        p = Path(explicit)
        return p if p.exists() else None
    on_path = shutil.which("msbuild") or shutil.which("MSBuild.exe")
    if on_path:
        return Path(on_path)
    vswhere = Path(os.environ.get("ProgramFiles(x86)", r"C:\Program Files (x86)")) / "Microsoft Visual Studio" / "Installer" / "vswhere.exe"
    if vswhere.exists():
        r = subprocess.run(
            [str(vswhere), "-latest", "-prerelease", "-requires", "Microsoft.Component.MSBuild", "-find", r"MSBuild\**\Bin\amd64\MSBuild.exe"],
            capture_output=True,
            text=True,
        )
        for ln in r.stdout.splitlines():
            cand = Path(ln.strip())
            if cand.exists():
                return cand
    return None


def _find_solution(repo_root: Path) -> Path | None:
    for nm in ("CBNT.sln", "CBNT.sln"):
        p = repo_root / nm
        if p.exists():
            return p
    slns = sorted(repo_root.glob("*.sln"))
    return slns[0] if slns else None


def _split_top_level_row(inner: str) -> list[str]:
    """Split a C++ aggregate initializer body on top-level commas, respecting quotes & braces."""
    parts: list[str] = []
    cur: list[str] = []
    depth = 0
    in_str = False
    esc = False
    for ch in inner:
        if in_str:
            cur.append(ch)
            if esc:
                esc = False
            elif ch == "\\":
                esc = True
            elif ch == '"':
                in_str = False
            continue
        if ch == '"':
            in_str = True
            cur.append(ch)
        elif ch in "{([":
            depth += 1
            cur.append(ch)
        elif ch in "})]":
            depth = max(0, depth - 1)
            cur.append(ch)
        elif ch == "," and depth == 0:
            parts.append("".join(cur))
            cur = []
        else:
            cur.append(ch)
    if cur:
        parts.append("".join(cur))
    return parts


def _unquote(tok: str) -> str:
    s = tok.strip()
    if len(s) >= 2 and s[0] == '"' and s[-1] == '"':
        return s[1:-1]
    return s


def _atomic_write_bytes(path: Path, data: bytes) -> None:
    tmp = path.with_suffix(path.suffix + ".tmp")
    tmp.write_bytes(data)
    os.replace(tmp, path)


def _detect_eol(raw: bytes) -> str:
    return "\r\n" if b"\r\n" in raw else "\n"


def _sync_calibrated_json(repo_root: Path, native_diffs: list[dict[str, Any]], layer_diffs: list[dict[str, Any]], dry_run: bool) -> list[str]:
    """Also sync Inventory/NativeApi/calibrated_*.json when running inside a full monorepo checkout."""
    notes: list[str] = []
    inv = repo_root / "Inventory" / "NativeApi"
    if not inv.exists():
        return notes

    # 1. Native calibrated_contracts_26340.json
    nc_path = inv / "calibrated_contracts_26340.json"
    if native_diffs and nc_path.exists():
        doc = json.loads(nc_path.read_text(encoding="utf-8"))
        changed = 0
        pf_by_name = {d["name"]: d for d in native_diffs if d.get("kind") == "per_function"}
        for sec_key in ("nt_syscalls", "win32k_syscalls", "ntdll_exports", "contracts"):
            sec = doc.get(sec_key)
            if isinstance(sec, dict):
                for k, v in sec.items():
                    if k in pf_by_name and isinstance(v, dict) and "expected_ret" in v:
                        new_val = int(pf_by_name[k]["actual_ret"])
                        if v["expected_ret"] != new_val:
                            v["expected_ret"] = new_val
                            changed += 1
        if changed:
            notes.append(f"calibrated_contracts_26340.json: {changed} entries updated")
            if not dry_run:
                _atomic_write_bytes(nc_path, (json.dumps(doc, indent=1) + "\n").encode("utf-8"))

    # 2. Layer calibrated_layer_contracts_26100.json
    lc_path = inv / "calibrated_layer_contracts_26100.json"
    if layer_diffs and lc_path.exists():
        doc = json.loads(lc_path.read_text(encoding="utf-8"))
        changed = 0
        lp_map = {(d.get("suite", ""), d["name"]): d for d in layer_diffs if d.get("kind") == "per_function"}
        if isinstance(doc.get("contracts"), dict):
            for _mod, cmap in doc["contracts"].items():
                if not isinstance(cmap, dict):
                    continue
                for fn, rec in cmap.items():
                    hit = next((v for (s, n), v in lp_map.items() if n == fn), None)
                    if hit and isinstance(rec, dict):
                        if "ret" in rec and rec["ret"] != int(hit["actual_ret"]):
                            rec["ret"] = int(hit["actual_ret"])
                            changed += 1
                        if hit.get("check_gle") and "gle" in rec and rec["gle"] != int(hit["actual_gle"]):
                            rec["gle"] = int(hit["actual_gle"])
                            changed += 1
        if changed:
            notes.append(f"calibrated_layer_contracts_26100.json: {changed} fields updated")
            if not dry_run:
                _atomic_write_bytes(lc_path, (json.dumps(doc, indent=1) + "\n").encode("utf-8"))

    return notes


def patch_nt_syscall_numbers_header(repo_root: Path, native_baseline: dict[str, Any], dry_run: bool) -> list[str]:
    """Update reference SSN constants inside Include/Native/NtSyscallNumbers.h when --update-ssn is set."""
    hdr = repo_root / "Include" / "Native" / "NtSyscallNumbers.h"
    if not hdr.exists():
        return []
    live_map: dict[str, int] = {}
    for tbl in ("nt", "win32k"):
        for e in native_baseline.get("syscalls", {}).get(tbl, []):
            if e.get("present") and e.get("kind") == "DirectSyscall" and isinstance(e.get("ssn"), int) and e["ssn"] >= 0:
                if e["ssn"] != e.get("ref_ssn"):
                    live_map[e["name"]] = int(e["ssn"])
    if not live_map:
        return []

    raw = hdr.read_bytes()
    eol = _detect_eol(raw)
    lines = raw.decode("utf-8").splitlines()
    changes: list[str] = []
    # Match `constexpr std::uint32_t <Name> = 0x...U;` or `{ "<Name>", 0x...U`
    const_re = re.compile(r"^(\s*constexpr\s+std::uint(?:16|32)_t\s+)([A-Za-z0-9_]+)(\s*=\s*)(0x[0-9A-Fa-f]+U?)(;.*)$")
    tbl_re = re.compile(r'^(\s*\{\s*")([A-Za-z0-9_]+)("\s*,\s*)(0x[0-9A-Fa-f]+U?|\d+U?)(.*)$')
    for idx, ln in enumerate(lines):
        m = const_re.match(ln)
        if m and m.group(2) in live_map:
            new_hex = f"0x{live_map[m.group(2)]:X}U"
            if m.group(4) != new_hex:
                changes.append(f"NtSyscallNumbers.h:{idx + 1} {m.group(2)}: {m.group(4)} -> {new_hex}")
                lines[idx] = f"{m.group(1)}{m.group(2)}{m.group(3)}{new_hex}{m.group(5)}"
            continue
        m2 = tbl_re.match(ln)
        if m2 and m2.group(2) in live_map:
            new_hex = f"0x{live_map[m2.group(2)]:X}U"
            if m2.group(4) != new_hex:
                lines[idx] = f"{m2.group(1)}{m2.group(2)}{m2.group(3)}{new_hex}{m2.group(5)}"
    if changes and not dry_run:
        _atomic_write_bytes(hdr, (eol.join(lines) + eol).encode("utf-8"))
    return changes


def format_report(
    native_diffs: list[dict[str, Any]],
    layer_diffs: list[dict[str, Any]],
    ssn_changes: list[str],
    json_notes: list[str],
    native_os: dict[str, Any],
    dry_run: bool,
) -> str:
    mode = "DRY-RUN (no files modified)" if dry_run else "APPLIED"
    ts = datetime.now(timezone.utc).strftime("%Y-%m-%dT%H:%M:%SZ")
    os_str = (
        f"{native_os.get('major', 10)}.{native_os.get('minor', 0)}."
        f"{native_os.get('build', '?')}.{native_os.get('ubr', '?')} ({native_os.get('arch', 'x64')})"
    )
    out = [
        f"# GTest Auto-Update Report ({mode})",
        "",
        f"- Timestamp (UTC): `{ts}`",
        f"- Live OS build: `{os_str}`",
        f"- Native contract differences detected: **{len(native_diffs)}**",
        f"- Layer contract differences detected: **{len(layer_diffs)}**",
        f"- Reference SSN updates: **{len(ssn_changes)}**",
        "",
    ]
    if native_diffs:
        out.append("## Native Suite Differences (`Tests/native/`)")
        out.append("")
        out.append("| Kind | Function | Case | Field | Old | New |")
        out.append("| --- | --- | --- | --- | ---: | ---: |")
        for d in native_diffs[:100]:
            out.append(
                f"| `{d.get('kind', '')}` | `{d.get('name', '')}` | `{d.get('case', '')}` | "
                f"`{d.get('field', 'expectedRet')}` | `0x{int(d.get('expected_ret', 0)):X}` | `0x{int(d.get('actual_ret', 0)):X}` |"
            )
        if len(native_diffs) > 100:
            out.append(f"\n_...and {len(native_diffs) - 100} more native differences._")
        out.append("")
    if layer_diffs:
        out.append("## Layer Suite Differences (`Tests/layers/`)")
        out.append("")
        out.append("| Kind | Suite | Test | Old Ret | New Ret | Old GLE | New GLE |")
        out.append("| --- | --- | --- | ---: | ---: | ---: | ---: |")
        for d in layer_diffs[:100]:
            out.append(
                f"| `{d.get('kind', '')}` | `{d.get('suite', '')}` | `{d.get('name', '')}` | "
                f"`0x{int(d.get('expected_ret', 0)):X}` | `0x{int(d.get('actual_ret', 0)):X}` | "
                f"`{int(d.get('expected_gle', 0))}` | `{int(d.get('actual_gle', 0))}` |"
            )
        if len(layer_diffs) > 100:
            out.append(f"\n_...and {len(layer_diffs) - 100} more layer differences._")
        out.append("")
    if ssn_changes:
        out.append("## Syscall Number Shifts (`Include/Native/NtSyscallNumbers.h`)")
        out.append("")
        for c in ssn_changes[:50]:
            out.append(f"- `{c}`")
        if len(ssn_changes) > 50:
            out.append(f"- _...and {len(ssn_changes) - 50} more SSN updates._")
        out.append("")
    if json_notes:
        out.append("## Inventory Calibrated JSON Sync")
        out.append("")
        for n in json_notes:
            out.append(f"- {n}")
        out.append("")
    if not native_diffs and not layer_diffs and not ssn_changes:
        out.append("All live expectations match compiled baselines with **0 differences**.")
        out.append("")
    return "\n".join(out)


def main(argv: list[str] | None = None) -> int:
    sys.stdout.reconfigure(encoding="utf-8", errors="replace")
    ap = argparse.ArgumentParser(
        description="Run live CBNT GTests and automatically update expectations/baselines when differences are detected."
    )
    ap.add_argument("--repo-root", type=Path, default=None, help="Repository root containing Tests/ (auto-detected)")
    ap.add_argument("--bin-dir", type=Path, default=None, help="Directory containing Release x64 GTest .exe binaries")
    ap.add_argument("--out-dir", type=Path, default=None, help="Directory for exported live baseline JSON & report")
    ap.add_argument("--mode", default="all", choices=("light", "per-function", "deep", "all"), help="Test tier mode")
    ap.add_argument("--dry-run", action="store_true", help="Detect and report differences without modifying files")
    ap.add_argument("--check-only", action="store_true", help="Do not modify files; exit 1 if any difference is detected")
    ap.add_argument("--update-ssn", action="store_true", help="Also update reference SSNs in PerFunctionTests.cpp and NtSyscallNumbers.h")
    ap.add_argument("--rebuild", action="store_true", help="Rebuild with MSBuild after updating and re-run strict verification")
    ap.add_argument("--msbuild", default=None, help="Explicit path to MSBuild.exe")
    ap.add_argument("--platform", default="x64", choices=("x64", "Win32"))
    ap.add_argument("--config", default="Release", choices=("Release", "Debug"))
    args = ap.parse_args(argv)

    repo_root = args.repo_root.resolve() if args.repo_root else _find_repo_root(Path(__file__).resolve().parent)
    bin_dir = args.bin_dir or (repo_root / "Artifacts" / "Binaries" / args.platform / args.config)
    out_dir = args.out_dir or (repo_root / "Artifacts" / "Baselines")
    out_dir.mkdir(parents=True, exist_ok=True)

    dry = args.dry_run or args.check_only
    native_exe = bin_dir / "native.Tests.exe"
    layers_exe = bin_dir / "layers.Tests.exe"

    native_base_path = out_dir / f"native_live_{args.platform}.json"
    layers_base_path = out_dir / f"layers_live_{args.platform}.json"
    report_path = out_dir / f"gtest_update_report_{args.platform}.md"

    native_diffs: list[dict[str, Any]] = []
    layer_diffs: list[dict[str, Any]] = []
    native_doc: dict[str, Any] = {}
    layer_doc: dict[str, Any] = {}
    other_failures = False

    if native_exe.exists() and args.platform == "x64":
        cmd = [
            str(native_exe),
            f"--mode={args.mode}",
            f"--export-baseline={native_base_path}",
            "--gtest_brief=1",
        ]
        if not args.check_only:
            cmd.append(f"--update-tests={repo_root / 'Tests' / 'native'}")
            if dry:
                cmd.append("--update-dry-run")
            if args.update_ssn:
                cmd.append("--update-ssn")
        print(f"[run] {' '.join(cmd)}", flush=True)
        r = subprocess.run(cmd)
        if native_base_path.exists():
            native_doc = json.loads(native_base_path.read_text(encoding="utf-8"))
            native_diffs = list(native_doc.get("detected_differences", []))
        if r.returncode != 0 and not native_diffs:
            other_failures = True

    if layers_exe.exists():
        cmd = [
            str(layers_exe),
            f"--mode={args.mode}",
            f"--export-baseline={layers_base_path}",
            "--gtest_brief=1",
        ]
        if not args.check_only:
            cmd.append(f"--update-tests={repo_root / 'Tests' / 'layers'}")
            if dry:
                cmd.append("--update-dry-run")
        print(f"[run] {' '.join(cmd)}", flush=True)
        r = subprocess.run(cmd)
        if layers_base_path.exists():
            layer_doc = json.loads(layers_base_path.read_text(encoding="utf-8"))
            layer_diffs = list(layer_doc.get("detected_differences", layer_doc.get("behavioral_drifts", [])))
        if r.returncode != 0 and not layer_diffs:
            other_failures = True

    ssn_changes: list[str] = []
    if args.update_ssn and native_doc:
        ssn_changes = patch_nt_syscall_numbers_header(repo_root, native_doc, dry_run=dry)

    json_notes = _sync_calibrated_json(repo_root, native_diffs, layer_diffs, dry_run=dry)
    os_meta = native_doc.get("os") or layer_doc.get("os") or {}
    report_md = format_report(native_diffs, layer_diffs, ssn_changes, json_notes, os_meta, dry_run=dry)
    _atomic_write_bytes(report_path, report_md.encode("utf-8"))
    print("\n" + report_md)
    print(f"[report] Wrote {report_path}")

    total_diffs = len(native_diffs) + len(layer_diffs) + len(ssn_changes)
    if args.check_only:
        return 1 if (total_diffs > 0 or other_failures) else 0

    if args.rebuild and total_diffs > 0 and not dry:
        msbuild = _find_msbuild(args.msbuild)
        sln = _find_solution(repo_root)
        if not msbuild or not sln:
            print("[error] --rebuild requested, but MSBuild.exe or .sln was not found.", file=sys.stderr)
            return 2
        build_cmd = [
            str(msbuild),
            str(sln),
            f"/p:Configuration={args.config}",
            f"/p:Platform={args.platform}",
            "/m",
            "/v:minimal",
            "/nologo",
        ]
        print(f"[rebuild] {' '.join(build_cmd)}", flush=True)
        subprocess.run(build_cmd, check=True)
        # Re-run strictly WITHOUT --update-tests to confirm 0 failures!
        verify_rc = 0
        if native_exe.exists() and args.platform == "x64":
            vr = subprocess.run([str(native_exe), f"--mode={args.mode}", "--gtest_brief=1"])
            verify_rc |= vr.returncode
        if layers_exe.exists():
            vr = subprocess.run([str(layers_exe), f"--mode={args.mode}", "--gtest_brief=1"])
            verify_rc |= vr.returncode
        if verify_rc != 0:
            print("[error] Strict post-update verification still reported failures.", file=sys.stderr)
            return 1
        print("[ok] Post-update rebuild & strict verification passed with 0 failures!")

    return 1 if other_failures else 0


if __name__ == "__main__":
    raise SystemExit(main())
