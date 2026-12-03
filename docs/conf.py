"""Sphinx configuration for the determinate_nodule_model documentation."""

from pathlib import Path
from datetime import date
from importlib.metadata import version as _version

project = "DeterminateNoduleModelPorts"
python_project = "determinate_nodule_model"
author = "Rourou Ji, Joshua A.M. Kaste, and Megan L. Matthews"
copyright = f"{date.today().year}, {author}"
github_org = "Matthews-Research-Group"
github_repo_url = f"https://github.com/{github_org}/{project}"
# TODO: Verify this works
try:
    release = _version(python_project)
except Exception:
    release = "0.1.0"
version = ".".join(release.split(".")[:2])

here = Path(__file__).resolve().parent

extensions = [
    "sphinx.ext.autodoc",
    "sphinx.ext.autosummary",
    "sphinx.ext.doctest",
    "sphinx.ext.napoleon",
    "sphinx.ext.intersphinx",
    "sphinx.ext.mathjax",
    "sphinx.ext.viewcode",
    "sphinx.ext.extlinks",
    "myst_parser",
    "numpydoc",
    "sphinx_copybutton",
    "breathe",
]

# --- Python API (sphinx.ext.autodoc) ---------------------------------------
# autodoc imports the installed extension, so the docs environment must have
# determinate_nodule_model installed (docs/build.sh does this).
autosummary_generate = True
autodoc_typehints = "description"
autodoc_default_options = {
    "members": True,
    "undoc-members": True,
    "show-inheritance": True,
}
autodoc_member_order = "bysource"
autodoc_preserve_defaults = True
napoleon_google_docstring = False
napoleon_numpy_docstring = False
napoleon_use_rtype = True
napoleon_use_param = True
numpydoc_show_class_members = False
numpydoc_class_members_toctree = False

# --- C++ API (breathe + Doxygen XML) ---------------------------------------
breathe_projects = {
    python_project: str(here / "_build" / "doxygen" / "xml"),
}
breathe_default_project = python_project
breathe_default_members = ("members", "undoc-members")
breathe_domain_by_extension = {"hpp": "cpp"}

# --- HTML output -----------------------------------------------------------
html_theme = "sphinx_book_theme"
html_static_path = ["_static"]
html_title = f"{project} {release}"
html_theme_options = {
    "repository_url": github_repo_url,
    "repository_branch": "main",
    "path_to_docs": "docs",
    "use_edit_page_button": True,
    "use_issues_button": True,
    "use_repository_button": True,
}
html_context = {
    "github_user": f"{github_org}",
    "github_repo": f"{project}",
    "github_version": "main",
    "doc_path": "docs",
}

htmlhelp_basename = f"{project}-doc"

templates_path = ["_templates"]
exclude_patterns = ["_build", "Thumbs.db", ".DS_Store", "**.ipynb_checkpoints", "Doxyfile", "build.sh"]
source_suffix = {".rst": "restructuredtext", ".md": "markdown"}
master_doc = "index"

intersphinx_mapping = {
    "python": ("https://docs.python.org/3", None),
    "numpy": ("https://numpy.org/doc/stable", None),
    "scipy": ("https://docs.scipy.org/doc/scipy", None),
    "sympy": ("https://docs.sympy.org/latest", None),
}

extlinks = {
    "issue": (
        "https://github.com/Matthews-Research-Group/DeterminateNoduleModelPorts/issues/%s",
        "#%s"),
    "pr": (
        "https://github.com/Matthews-Research-Group/DeterminateNoduleModelPorts/pull/%s",
        "#%s"),
}

# numpydoc renders a docstring References section as a footnote-style citation,
# which Sphinx flags as unreferenced because no inline [1] marker points at it.
# The references are rendered correctly, so the warning is noise here.
suppress_warnings = ["ref.citation", "myst.header"]

latex_documents = [
    (master_doc, f"{project}.tex", f"{project} Documentation", author, "manual"),
]
man_pages = [(master_doc, project, f"{project} Documentation", [author], 1)]
texinfo_documents = [
    (
        master_doc,
        project,
        f"{project} Documentation",
        author,
        project,
        "C++/Python ports of the MATLAB DeterminateNoduleModel model",
        "Miscellaneous",
    ),
]
