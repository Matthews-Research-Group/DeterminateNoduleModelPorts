"""Sphinx configuration for the determinate_nodule_model documentation."""

from pathlib import Path

project = "determinate_nodule_model"
author = "DeterminateNoduleModel contributors"
copyright = "2026, DeterminateNoduleModel contributors"
release = "0.1.0"
version = "0.1"

here = Path(__file__).resolve().parent

extensions = [
    "sphinx.ext.autodoc",
    "sphinx.ext.napoleon",
    "breathe",
]

# --- Python API (sphinx.ext.autodoc) ---------------------------------------
# autodoc imports the installed extension, so the docs environment must have
# determinate_nodule_model installed (docs/build.sh does this).
autodoc_default_options = {
    "members": True,
    "undoc-members": True,
    "show-inheritance": True,
}
autodoc_member_order = "bysource"
autodoc_preserve_defaults = True
napoleon_google_docstring = False
napoleon_numpy_docstring = False

# --- C++ API (breathe + Doxygen XML) ---------------------------------------
breathe_projects = {
    "determinate_nodule_model": str(here / "_build" / "doxygen" / "xml"),
}
breathe_default_project = "determinate_nodule_model"
breathe_default_members = ("members", "undoc-members")
breathe_domain_by_extension = {"hpp": "cpp"}

# --- HTML output -----------------------------------------------------------
html_theme = "sphinx_rtd_theme"
html_title = "determinate_nodule_model"
html_static_path = []
templates_path = []

exclude_patterns = ["_build", "Doxyfile", "build.sh"]
master_doc = "index"
