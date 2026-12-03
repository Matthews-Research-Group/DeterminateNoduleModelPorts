#!/usr/bin/env python3
"""Update the project version everywhere listed in VERSION_LOCATIONS.md.

Usage:
    pixi run set-version           # next patch after the latest git tag
    pixi run set-version 1.2.3      # explicit version
"""

from __future__ import annotations

import re
import subprocess
import sys
from pathlib import Path

# Regexes capture the version assignment so surrounding formatting is kept.
PATTERNS = {
    "pixi.toml": (r'(?m)^(version\s*=\s*)"[^"]+"', r'\g<1>"{version}"'),
    "python/pyproject.toml": (r'(?m)^(version\s*=\s*)"[^"]+"', r'\g<1>"{version}"'),
    "python/determinate_nodule_model/__init__.py": (
        r'(?m)^(__version__\s*=\s*)"[^"]+"',
        r'\g<1>"{version}"',
    ),
    "cpp/CMakeLists.txt": (r'(?m)^(\s*VERSION\s+)[0-9][^\s)]*', r'\g<1>{version}'),
    "docs/conf.py": (r'(?m)^(\s*release\s*=\s*)"[^"]+"', r'\g<1>"{version}"'),
}

SEMVER = re.compile(r"\d+\.\d+\.\d+(?:[-+][0-9A-Za-z.+-]+)?\Z")
BASE_VERSION = re.compile(r"v?(\d+)\.(\d+)\.(\d+)(?:[-+][0-9A-Za-z.+-]+)?\Z")
PIXI_VERSION = re.compile(r'(?m)^version\s*=\s*"([^"]+)"')


def parse_base(value: str) -> tuple[int, int, int] | None:
    """Return (major, minor, patch), ignoring an optional v prefix/suffix."""
    match = BASE_VERSION.fullmatch(value.strip())
    if match is None:
        return None
    return tuple(int(part) for part in match.groups())


def next_patch(base: tuple[int, int, int]) -> str:
    major, minor, patch = base
    return f"{major}.{minor}.{patch + 1}"


def version_from_git(root: Path) -> tuple[tuple[int, int, int], str] | None:
    """Use the tag nearest HEAD, falling back to the highest version tag."""
    try:
        nearest = subprocess.run(
            ["git", "describe", "--tags", "--abbrev=0"],
            cwd=root,
            capture_output=True,
            text=True,
            check=False,
        )
        tags = subprocess.run(
            ["git", "tag", "--list", "--sort=-v:refname"],
            cwd=root,
            capture_output=True,
            text=True,
            check=False,
        )
    except OSError:
        return None

    candidates = [nearest.stdout.strip()] if nearest.returncode == 0 else []
    if tags.returncode == 0:
        candidates.extend(tags.stdout.splitlines())

    for tag in candidates:
        base = parse_base(tag)
        if base is not None:
            return base, f"git tag {tag}"
    return None


def version_from_pixi(root: Path) -> tuple[tuple[int, int, int], str]:
    match = PIXI_VERSION.search((root / "pixi.toml").read_text())
    if match is None:
        raise ValueError("no version found in pixi.toml")
    base = parse_base(match.group(1))
    if base is None:
        raise ValueError(f"invalid version in pixi.toml: {match.group(1)}")
    return base, "version in pixi.toml"


def main() -> int:
    args = sys.argv[1:]
    if len(args) > 1:
        print("usage: pixi run set-version [X.Y.Z]", file=sys.stderr)
        return 2

    root = Path(__file__).resolve().parents[1]

    if args:
        version = args[0]
        if SEMVER.fullmatch(version) is None:
            print(f"error: invalid version: {version}", file=sys.stderr)
            return 2
        source = "argument"
    else:
        try:
            base, source = version_from_git(root) or version_from_pixi(root)
        except (OSError, ValueError) as exc:
            print(f"error: cannot determine the next version: {exc}", file=sys.stderr)
            return 1
        version = next_patch(base)
        print(f"Next version: {version} (after {source})")

    locations = [
        line.strip()
        for line in (root / "VERSION_LOCATIONS.md").read_text().splitlines()
        if line.strip() and not line.strip().startswith("#")
    ]

    failed = False
    for relative in locations:
        pattern = PATTERNS.get(relative)
        if pattern is None:
            print(f"error: no version pattern defined for {relative}", file=sys.stderr)
            failed = True
            continue

        path = root / relative
        if not path.is_file():
            print(f"error: missing file {relative}", file=sys.stderr)
            failed = True
            continue

        regex, replacement = pattern
        text = path.read_text()
        updated, count = re.subn(
            regex, replacement.format(version=version), text, count=1
        )
        if count != 1:
            print(f"error: version not found in {relative}", file=sys.stderr)
            failed = True
            continue
        if updated != text:
            path.write_text(updated)
            print(f"updated {relative} -> {version}")
        else:
            print(f"unchanged {relative}")

    return 1 if failed else 0


if __name__ == "__main__":
    raise SystemExit(main())
