#!/usr/bin/env python3
"""Compare two CBNT live GTest baseline JSON snapshots (`--export-baseline`).

Highlights cross-version OS drift between ANY two Windows builds (e.g., Win11 24H2
26100.6584 vs Win11 26H2 26340.10032 or a new Windows Insider update):
  - Added / removed NT & Win32k syscalls
  - Shifted System Service Numbers (SSNs) with numeric deltas
  - Syscall stub-kind changes (e.g. DirectSyscall -> FailFastTombstone / HookedOrUnexpected)
  - Added / removed exports across all 10 intermediate DLL layers above ntdll/win32u
  - Newly failing or newly passing GTest contract tests

Zero third-party dependencies (runs cleanly inside the exported standalone SDK).
"""

from __future__ import annotations

import argparse
import json
import sys
from pathlib import Path
from typing import Any


def _fmt_os(doc: dict[str, Any]) -> str:
    os_d = doc.get("os", {})
    return f"{os_d.get('major', '?')}.{os_d.get('minor', '?')}.{os_d.get('build', '?')}.{os_d.get('ubr', '?')} ({os_d.get('arch', '?')})"


def diff_native(base: dict[str, Any], target: dict[str, Any]) -> dict[str, Any]:
    out: dict[str, Any] = {
        "suite": "native",
        "base_os": _fmt_os(base),
        "target_os": _fmt_os(target),
        "tables": {},
        "newly_failed_tests": sorted(set(target.get("failed_tests", [])) - set(base.get("failed_tests", []))),
        "newly_fixed_tests": sorted(set(base.get("failed_tests", [])) - set(target.get("failed_tests", []))),
    }
    for tbl in ("nt", "win32k"):
        b_map = {e["name"]: e for e in base.get("syscalls", {}).get(tbl, [])}
        t_map = {e["name"]: e for e in target.get("syscalls", {}).get(tbl, [])}
        all_names = sorted(set(b_map) | set(t_map))
        added: list[dict[str, Any]] = []
        removed: list[dict[str, Any]] = []
        ssn_shifted: list[dict[str, Any]] = []
        kind_changed: list[dict[str, Any]] = []
        for nm in all_names:
            be = b_map.get(nm)
            te = t_map.get(nm)
            bp = bool(be and be.get("present"))
            tp = bool(te and te.get("present"))
            if not bp and tp:
                added.append({"name": nm, "ssn": te.get("ssn"), "kind": te.get("kind")})
            elif bp and not tp:
                removed.append({"name": nm, "ssn": be.get("ssn"), "kind": be.get("kind")})
            elif bp and tp:
                if be.get("kind") != te.get("kind"):
                    kind_changed.append({"name": nm, "from": be.get("kind"), "to": te.get("kind")})
                bs, ts = be.get("ssn", -1), te.get("ssn", -1)
                if bs != ts and bs >= 0 and ts >= 0:
                    ssn_shifted.append({"name": nm, "from": bs, "to": ts, "delta": ts - bs})
        out["tables"][tbl] = {
            "added": added,
            "removed": removed,
            "ssn_shifted": ssn_shifted,
            "kind_changed": kind_changed,
        }
    return out


def diff_layers(base: dict[str, Any], target: dict[str, Any]) -> dict[str, Any]:
    out: dict[str, Any] = {
        "suite": "layers",
        "base_os": _fmt_os(base),
        "target_os": _fmt_os(target),
        "modules": {},
    }
    b_mods = base.get("modules", {})
    t_mods = target.get("modules", {})
    for mod in sorted(set(b_mods) | set(t_mods)):
        bm = set(b_mods.get(mod, {}).get("missing", []))
        tm = set(t_mods.get(mod, {}).get("missing", []))
        # Absent in base -> present in target means newly added in target
        added = sorted(bm - tm)
        removed = sorted(tm - bm)
        out["modules"][mod] = {
            "base_present": b_mods.get(mod, {}).get("present_count", 0),
            "target_present": t_mods.get(mod, {}).get("present_count", 0),
            "added_in_target": added,
            "removed_in_target": removed,
        }
    return out


def diff_baselines(base: dict[str, Any], target: dict[str, Any]) -> dict[str, Any]:
    suite = base.get("suite") or target.get("suite")
    if suite != target.get("suite"):
        raise ValueError(f"Mismatched baseline suites: {base.get('suite')!r} vs {target.get('suite')!r}")
    if suite == "native":
        res = diff_native(base, target)
    elif suite == "layers":
        res = diff_layers(base, target)
    else:
        raise ValueError(f"Unsupported baseline suite: {suite!r}")
    res["enum_bound_alerts"] = list(target.get("enum_bound_alerts") or [])
    res["base_enum_bound_alerts"] = list(base.get("enum_bound_alerts") or [])
    res["probable_enum_shifts"] = [d for d in (target.get("behavioral_drifts") or []) if d.get("probable_enum_shift")]
    return res


def format_markdown(report: dict[str, Any]) -> str:
    lines = [
        f"# CBNT Baseline Diff ({report['suite']})",
        f"- **Base OS:** `{report['base_os']}`",
        f"- **Target OS:** `{report['target_os']}`",
        "",
    ]
    if report["suite"] == "native":
        for tbl, d in report["tables"].items():
            lines.append(f"## Table `{tbl}`")
            lines.append(
                f"- Added: **{len(d['added'])}** | Removed: **{len(d['removed'])}** | "
                f"SSN shifted: **{len(d['ssn_shifted'])}** | Stub kind changed: **{len(d['kind_changed'])}**"
            )
            for item in d["added"][:20]:
                ssn_s = f"0x{item['ssn']:X}" if isinstance(item["ssn"], int) and item["ssn"] >= 0 else "n/a"
                lines.append(f"  - `+ {item['name']}` ({item['kind']}, SSN `{ssn_s}`)")
            for item in d["removed"][:20]:
                lines.append(f"  - `- {item['name']}` ({item['kind']})")
            for item in d["kind_changed"][:20]:
                lines.append(f"  - `~ {item['name']}`: `{item['from']}` -> `{item['to']}`")
            if d["ssn_shifted"]:
                sample = ", ".join(
                    f"{x['name']}(0x{x['from']:X}->0x{x['to']:X})" for x in d["ssn_shifted"][:8]
                )
                lines.append(f"  - Sample SSN shifts: {sample}" + (" ..." if len(d["ssn_shifted"]) > 8 else ""))
            lines.append("")
        lines.append(
            f"- Newly failed tests: **{len(report['newly_failed_tests'])}** | "
            f"Newly fixed tests: **{len(report['newly_fixed_tests'])}**"
        )
    else:
        lines.append("| Module | Base Present | Target Present | Added | Removed |")
        lines.append("| --- | ---: | ---: | ---: | ---: |")
        for mod, d in report["modules"].items():
            lines.append(
                f"| `{mod}` | {d['base_present']} | {d['target_present']} | "
                f"{len(d['added_in_target'])} | {len(d['removed_in_target'])} |"
            )
    eba = report.get("enum_bound_alerts") or []
    pes = report.get("probable_enum_shifts") or []
    if eba:
        lines.append("")
        lines.append(f"### Enum Bound Alerts ({len(eba)})")
        lines.append("New OS enum/info-class values accepted above cataloged bounds -- update `NtEnums.h` & tests:")
        for a in eba[:25]:
            lines.append(f"- `{a.get('enum')}` value **`{a.get('value')}`** (> max `{a.get('max_known')}`) accepted by `{a.get('api')}` (`{a.get('status_hex')}`, reqBytes=`{a.get('required_bytes')}`)")
    if pes:
        lines.append("")
        lines.append(f"### Probable Internal Enum / Struct-Size Shifts ({len(pes)})")
        lines.append("Cross-build status changes matching info-class / length / parameter shifts (check for enum renumbering on newer Windows build):")
        for d in pes[:25]:
            lines.append(f"- `{d.get('suite')}.{d.get('name')}`: expected `{d.get('expected_ret')}` (gle `{d.get('expected_gle')}`), actual `{d.get('actual_ret')}` (gle `{d.get('actual_gle')}`)")
    return "\n".join(lines) + "\n"


def synthesize_ref_26340_native(live_doc: dict[str, Any]) -> dict[str, Any]:
    """Build a synthetic Build 26340.10032 reference snapshot from a live native baseline's embedded ref_ssn fields."""
    syn: dict[str, Any] = {
        "schema": "cbnt.baseline.v1",
        "suite": "native",
        "os": {"major": 10, "minor": 0, "build": 26340, "ubr": 10032, "arch": "x64"},
        "syscalls": {},
        "failed_tests": [],
        "skipped_tests": [],
    }
    for tbl in ("nt", "win32k"):
        syn["syscalls"][tbl] = [
            {
                "name": e["name"],
                "present": True,
                "kind": "JumpThunk" if e["name"] == "NtQuerySystemTime" else "DirectSyscall",
                "ssn": -1 if e["name"] == "NtQuerySystemTime" else e.get("ref_ssn", -1),
                "ref_ssn": e.get("ref_ssn", -1),
            }
            for e in live_doc.get("syscalls", {}).get(tbl, [])
        ]
    return syn


def main(argv: list[str] | None = None) -> int:
    sys.stdout.reconfigure(encoding="utf-8", errors="replace")
    ap = argparse.ArgumentParser(description="Diff two CBNT live GTest baseline JSON snapshots.")
    ap.add_argument("base", type=Path, help="Base baseline JSON path")
    ap.add_argument("target", type=Path, nargs="?", default=None, help="Target baseline JSON path (or pass --vs-ref-26340)")
    ap.add_argument("--vs-ref-26340", action="store_true", help="Compare base native snapshot against embedded 26340.10032 reference")
    ap.add_argument("--json-out", type=Path, default=None, help="Optional JSON diff report output path")
    ap.add_argument("--fail-on-regressions", action="store_true", help="Exit 1 if any newly failed test or removed export is found")
    ap.add_argument("--fail-on-enum-alerts", action="store_true", help="Exit 1 if any new OS enum upper-bound alert is detected")
    ap.add_argument("--fail-on-probable-enum-shifts", action="store_true", help="Exit 1 if any cross-build probable enum/struct-size shift heuristic is flagged")
    args = ap.parse_args(argv)

    base_doc = json.loads(args.base.read_text(encoding="utf-8"))
    if args.vs_ref_26340:
        target_doc = synthesize_ref_26340_native(base_doc)
    elif args.target is not None:
        target_doc = json.loads(args.target.read_text(encoding="utf-8"))
    else:
        ap.error("Provide a target JSON file or --vs-ref-26340")

    report = diff_baselines(base_doc, target_doc)
    print(format_markdown(report))

    if args.json_out is not None:
        args.json_out.parent.mkdir(parents=True, exist_ok=True)
        args.json_out.write_text(json.dumps(report, indent=2) + "\n", encoding="utf-8")

    if args.fail_on_regressions:
        if report["suite"] == "native":
            if report["newly_failed_tests"] or any(d["removed"] for d in report["tables"].values()):
                return 1
        elif any(d["removed_in_target"] for d in report["modules"].values()):
            return 1
    if args.fail_on_enum_alerts and report.get("enum_bound_alerts"):
        return 1
    if args.fail_on_probable_enum_shifts and report.get("probable_enum_shifts"):
        return 1
    return 0


if __name__ == "__main__":
    raise SystemExit(main())
