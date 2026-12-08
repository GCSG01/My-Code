#!/usr/bin/env python3
"""在 CPH-NG（VSCode 插件）与 xcpc practice 目录之间同步测试数据。

CPH-NG 把题目与测试用例保存在 `<workspace>/.cph-ng/<相对目录>/<文件名>.bin`
（gzip 压缩的 JSON）；xcpc 的 practice 目录用 `samples/NN.in` + `samples/NN.ans`
作为唯一测试来源。本脚本在两个方向搬运同一批数据，使两边跑的是同一组用例。

用法：
    # CPH-NG -> xcpc：把 .bin 里的用例写成 samples/
    scripts/cph-xcpc-bridge.py export practice/atc/abc282/G/main.cpp

    # xcpc -> CPH-NG：把 samples/ 写回 .bin（保留原有元数据）
    scripts/cph-xcpc-bridge.py import practice/atc/abc282/G/main.cpp

    # 只看会发生什么
    scripts/cph-xcpc-bridge.py export <file.cpp> --dry-run

说明：
  * `export` 永远安全：只读 .bin，只写 samples/，跳过 isDisabled 的用例。
  * `import` 是实验性的：写 gzip JSON，尽量保留 .bin 里已有的 name/url/checker 等字段；
    若插件升级改变了格式，先备份 .bin 再使用。
"""

from __future__ import annotations

import argparse
import gzip
import hashlib
import json
import os
import re
import sys
import uuid

TARGET_VERSION = "0.7.13"


def find_workspace(start: str) -> str:
    cur = os.path.abspath(start if os.path.isdir(start) else os.path.dirname(start))
    while True:
        if os.path.isdir(os.path.join(cur, ".cph-ng")) or os.path.isfile(
            os.path.join(cur, "workspace.toml")
        ) or os.path.isdir(os.path.join(cur, ".git")):
            return cur
        parent = os.path.dirname(cur)
        if parent == cur:
            raise SystemExit(f"找不到工作区根目录（从 {start} 向上没有 .cph-ng / workspace.toml / .git）")
        cur = parent


def sidecar_path(cpp: str, workspace: str) -> str:
    """与 cph-ng.problem.problemFilePath 默认模板一致。"""
    cpp_abs = os.path.abspath(cpp)
    rel_dir = os.path.relpath(os.path.dirname(cpp_abs), workspace)
    rel_dir = "" if rel_dir == "." else rel_dir
    name = os.path.basename(cpp_abs)
    return os.path.join(workspace, ".cph-ng", rel_dir, name + ".bin")


def load_bin(path: str) -> dict:
    with gzip.open(path, "rb") as fh:
        return json.load(fh)


def save_bin(path: str, data: dict) -> None:
    os.makedirs(os.path.dirname(path), exist_ok=True)
    raw = json.dumps(data, ensure_ascii=False, separators=(",", ":")).encode()
    with gzip.open(path, "wb") as fh:
        fh.write(raw)


def ordered_cases(data: dict) -> list[tuple[str, dict]]:
    cases = data.get("testcases") or {}
    order = data.get("testcaseOrder") or list(cases)
    return [(cid, cases[cid]) for cid in order if cid in cases]


def cmd_export(args: argparse.Namespace) -> int:
    workspace = args.workspace or find_workspace(args.cpp)
    cpp = os.path.abspath(args.cpp)
    bin_path = sidecar_path(cpp, workspace)
    if not os.path.isfile(bin_path):
        print(f"找不到 CPH-NG 数据文件: {bin_path}", file=sys.stderr)
        return 1
    data = load_bin(bin_path)
    out_dir = args.out or os.path.join(os.path.dirname(cpp), "samples")
    cases = ordered_cases(data)
    written = skipped = 0
    for i, (_cid, tc) in enumerate(cases, 1):
        if tc.get("isDisabled"):
            skipped += 1
            continue
        stdin = (tc.get("stdin") or {}).get("data", "")
        answer = (tc.get("answer") or {}).get("data")
        if answer is None:
            answer = (tc.get("result") or {}).get("stdout", {}).get("data", "")
        stem = f"{i:02d}"
        if args.dry_run:
            print(f"[dry-run] {os.path.join(out_dir, stem + '.in')}  ({len(stdin)} B)  ans={len(answer)} B")
            written += 1
            continue
        os.makedirs(out_dir, exist_ok=True)
        with open(os.path.join(out_dir, stem + ".in"), "w", encoding="utf-8") as fh:
            fh.write(stdin)
        with open(os.path.join(out_dir, stem + ".ans"), "w", encoding="utf-8") as fh:
            fh.write(answer)
        written += 1
    print(f"CPH-NG -> samples: 导出 {written} 组，跳过禁用 {skipped} 组 -> {out_dir}")
    return 0


def cmd_import(args: argparse.Namespace) -> int:
    workspace = args.workspace or find_workspace(args.cpp)
    cpp = os.path.abspath(args.cpp)
    bin_path = sidecar_path(cpp, workspace)
    sample_dir = args.samples or os.path.join(os.path.dirname(cpp), "samples")
    if not os.path.isdir(sample_dir):
        print(f"找不到样例目录: {sample_dir}", file=sys.stderr)
        return 1

    stems = sorted(
        (os.path.splitext(f)[0] for f in os.listdir(sample_dir) if f.endswith(".in")),
        key=lambda s: (int(s) if s.isdigit() else 10**9, s),
    )
    if not stems:
        print(f"{sample_dir} 里没有 .in 样例", file=sys.stderr)
        return 1

    old = load_bin(bin_path) if os.path.isfile(bin_path) else {}
    data = {
        "version": old.get("version", TARGET_VERSION),
        "name": old.get("name", os.path.splitext(os.path.basename(cpp))[0]),
        "url": old.get("url"),
        "testcases": {},
        "testcaseOrder": [],
        "src": {
            "path": cpp,
            "hash": hashlib.sha256(open(cpp, "rb").read()).hexdigest(),
        },
        "checker": old.get("checker"),
        "interactor": old.get("interactor"),
        "stressTest": old.get("stressTest")
        or {"generator": None, "bruteForce": None, "cnt": 0, "state": "inactive"},
        "timeElapsedMs": old.get("timeElapsedMs", 0),
        "overrides": old.get("overrides")
        or {
            "timeLimitMs": None,
            "memoryLimitMb": None,
            "compiler": None,
            "compilerArgs": None,
            "interpreter": None,
            "interpreterArgs": None,
        },
    }
    for stem in stems:
        in_path = os.path.join(sample_dir, stem + ".in")
        ans_path = os.path.join(sample_dir, stem + ".ans")
        stdin = open(in_path, encoding="utf-8").read()
        answer = open(ans_path, encoding="utf-8").read() if os.path.isfile(ans_path) else ""
        cid = str(uuid.uuid5(uuid.NAMESPACE_URL, f"{cpp}#{stem}"))
        data["testcases"][cid] = {
            "stdin": {"data": stdin},
            "answer": {"data": answer},
            "isExpand": False,
            "isDisabled": False,
            "result": None,
        }
        data["testcaseOrder"].append(cid)

    if args.dry_run:
        print(f"[dry-run] 会写入 {bin_path}，共 {len(stems)} 组")
        return 0
    if os.path.isfile(bin_path) and not args.force:
        backup = bin_path + ".bak"
        os.replace(bin_path, backup)
        print(f"已备份原数据: {backup}")
    save_bin(bin_path, data)
    print(f"samples -> CPH-NG: 写入 {len(stems)} 组 -> {bin_path}")
    return 0


def main() -> int:
    ap = argparse.ArgumentParser(description="CPH-NG <-> xcpc practice 测试数据同步")
    sub = ap.add_subparsers(dest="cmd", required=True)
    for name, fn in (("export", cmd_export), ("import", cmd_import)):
        p = sub.add_parser(name)
        p.add_argument("cpp", help="源文件路径，例如 practice/atc/abc282/G/main.cpp")
        p.add_argument("--samples", "--out", dest="samples", help="样例目录（默认源文件旁的 samples/）")
        p.add_argument("--workspace", help="工作区根目录（默认自动向上查找）")
        p.add_argument("--dry-run", action="store_true")
        p.add_argument("--force", action="store_true", help="import 时覆盖 .bin 且不备份")
        p.set_defaults(func=fn, samples=None, out=None)
    args = ap.parse_args()
    # export 用 --out，import 用 --samples，统一落到 args.samples/args.out
    if args.cmd == "export":
        args.out = args.samples
    return args.func(args)


if __name__ == "__main__":
    raise SystemExit(main())
