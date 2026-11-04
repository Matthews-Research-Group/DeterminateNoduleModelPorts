#!/usr/bin/env bash
# Build the HTML documentation: install the Python extension (for autodoc),
# generate the Doxygen XML and run Sphinx.
set -euo pipefail

here="$(cd "$(dirname "${BASH_SOURCE[0]}")" && pwd)"
root="$(dirname "$here")"
cd "$root"

# autodoc imports the package, so make sure the extension is installed in the
# active (docs) environment.
python -m pip install --no-build-isolation --no-deps --force-reinstall ./python

mkdir -p docs/_build
doxygen docs/Doxyfile

sphinx-build -b html -W docs docs/_build/html "$@"
