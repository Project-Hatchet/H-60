#!/usr/bin/env python3
"""
validate_tree.py - structural checks on addons/ that a Linux runner can enforce
(Phase 3 · WP4d). Every check here passes on the tree the day it is wired; a
check that would fail the tree is added only together with the fix.

    python tools/validate_tree.py            # all checks, exit 1 on any failure
    python tools/validate_tree.py --list     # names of the checks
    python tools/validate_tree.py --only include-case,bom

Checks
  include-case     every #include resolves to an existing file with the exact
                   case on disk (Windows hid 12 of these for years; Linux does not)
  empty-files      no empty or whitespace-only source files
  bom              no UTF-8 byte-order marks (Arma's preprocessor chokes on them
                   in included files)
  prep-parity      every PREP(x) in an XEH_PREP.hpp has functions/fnc_x.sqf, and
                   every functions/fnc_*.sqf in a PREP addon is PREP'd
  addon-layout     every addon folder has config.cpp, $PBOPREFIX$ and addon.toml
  hemtt-portable   the rules learned in the HEMTT migration: no unquoted config
                   expression using an SQF function (HEMTT evaluates it wrongly at
                   build time), no square-bracket arrays (CfgConvert stored them as
                   strings), no ';' after #include
  changelog-fragments
                   every changelog/*.md fragment is bullets only (tools/changelog.py)
  base-layering    the base (h60_config, uh60) names no function of a system addon:
                   only its own and h60_main's. A system adds what a switch does from
                   its own addon (docs/ARCHITECTURE.md, rule 2)
  core-names       every bmkhs_* name used in addons/ exists in HeliSim Core: it is in
                   tools/core_names.txt (generated from Core by tools/core_names.py) or
                   is built from a control, component or tank h60_helisim declares.
                   Core's "internal - do not read" names fail too, except in the
                   developer tools
  mfd-slots        the MFD slot sheet in h60_main/script_macros.hpp (USERMFDV_* values,
                   USERMFDT_* texts) is the only place a slot is claimed: no number is
                   claimed twice in a row, every slot fits in mfdMaxUserValues, and no
                   script or sourceIndex outside h60_helisim uses a bare slot number. A
                   bare userN inside a condition string is accepted when N is claimed
                   (naming it would put a space into the string)
  orphan-headers   REPORT ONLY: .hpp/.inc.sqf files nothing includes
"""

import argparse
import os
import re
import sys

ROOT = os.path.dirname(os.path.dirname(os.path.abspath(__file__)))
ADDONS = os.path.join(ROOT, "addons")
INCLUDE_DIR = os.path.join(ROOT, "include")
SOURCE_EXT = (".hpp", ".cpp", ".h", ".sqf", ".cfg", ".ext", ".rvmat", ".xml")
INCLUDE_RE = re.compile(r'^\s*#include\s+"([^"]+)"(\s*;)?', re.M)

sys.dont_write_bytecode = True  # no __pycache__ in tools/ from a local run
sys.path.insert(0, os.path.dirname(os.path.abspath(__file__)))
import changelog as changelog_fragments  # noqa: E402  (tools/changelog.py)

_listing_cache = {}


def listing(d):
    if d not in _listing_cache:
        try:
            _listing_cache[d] = set(os.listdir(d))
        except OSError:
            _listing_cache[d] = set()
    return _listing_cache[d]


def exact_case_exists(abs_path):
    rel = os.path.relpath(abs_path, ROOT)
    cur = ROOT
    for part in rel.split(os.sep):
        if part in ("", "."):
            continue
        if part not in listing(cur):
            return False
        cur = os.path.join(cur, part)
    return True


def source_files():
    for dp, dn, fn in os.walk(ADDONS):
        for f in fn:
            if f.lower().endswith(SOURCE_EXT):
                yield os.path.join(dp, f)


def read(path):
    with open(path, "rb") as fh:
        return fh.read()


_prefix_map = None


def prefix_map():
    """{lower-case $PBOPREFIX$ parts tuple: addon folder}. Folder names are decoupled
    from the shipped prefix (z\\vtx\\addons\\<x>), so includes resolve through it."""
    global _prefix_map
    if _prefix_map is None:
        _prefix_map = {}
        for addon in os.listdir(ADDONS):
            pf = os.path.join(ADDONS, addon, "$PBOPREFIX$")
            if os.path.isfile(pf):
                val = read(pf).decode("utf-8", "replace").strip().strip("\\")
                _prefix_map[tuple(p.lower() for p in val.split("\\") if p)] = addon
    return _prefix_map


def resolve_include(src_dir, target):
    # Arma paths are written with backslashes; on Linux they must become real separators
    t = target.replace("\\", os.sep).replace("/", os.sep)
    if t.startswith(os.sep):
        parts = t.strip(os.sep).split(os.sep)
        low = tuple(p.lower() for p in parts)
        for pre, addon in prefix_map().items():
            if low[:len(pre)] == pre:
                return os.path.join(ADDONS, addon, *parts[len(pre):])
        return os.path.join(INCLUDE_DIR, *parts)
    cand = os.path.join(src_dir, t)
    if not os.path.exists(cand) and os.path.exists(os.path.join(INCLUDE_DIR, t)):
        return os.path.join(INCLUDE_DIR, t)
    return cand


# --- checks (each returns a list of failure strings) ------------------------

def check_include_case():
    fails = []
    for path in source_files():
        if not path.lower().endswith((".hpp", ".cpp", ".h", ".sqf", ".cfg")):
            continue
        text = read(path).decode("utf-8", "replace")
        for m in INCLUDE_RE.finditer(text):
            cand = resolve_include(os.path.dirname(path), m.group(1))
            rel = os.path.relpath(path, ROOT)
            if not os.path.exists(cand):
                fails.append(f"{rel}: #include \"{m.group(1)}\" -> file not found")
            elif not exact_case_exists(os.path.abspath(cand)):
                fails.append(f"{rel}: #include \"{m.group(1)}\" differs in case from the file on disk")
    return fails


def check_empty_files():
    fails = []
    for path in source_files():
        if not read(path).strip():
            fails.append(f"{os.path.relpath(path, ROOT)}: empty file")
    return fails


def check_bom():
    fails = []
    for path in source_files():
        if read(path).startswith(b"\xef\xbb\xbf"):
            fails.append(f"{os.path.relpath(path, ROOT)}: UTF-8 BOM")
    return fails


PREP_RE = re.compile(r"\bPREP(?:_RECOMPILE)?\s*\(\s*([A-Za-z0-9_]+)\s*\)")


def check_prep_parity():
    fails = []
    for addon in sorted(os.listdir(ADDONS)):
        prep = os.path.join(ADDONS, addon, "XEH_PREP.hpp")
        funcs = os.path.join(ADDONS, addon, "functions")
        if not os.path.isfile(prep):
            continue
        names = set(PREP_RE.findall(COMMENT_RE.sub("", read(prep).decode("utf-8", "replace"))))
        on_disk = {f[4:-4] for f in listing(funcs) if f.startswith("fnc_") and f.endswith(".sqf")} if os.path.isdir(funcs) else set()
        for n in sorted(names - on_disk):
            fails.append(f"addons/{addon}: PREP({n}) but functions/fnc_{n}.sqf does not exist")
        for n in sorted(on_disk - names):
            fails.append(f"addons/{addon}: functions/fnc_{n}.sqf is not PREP'd in XEH_PREP.hpp")
    return fails


def check_addon_layout():
    fails = []
    for addon in sorted(os.listdir(ADDONS)):
        d = os.path.join(ADDONS, addon)
        if not os.path.isdir(d):
            continue
        for required in ("config.cpp", "$PBOPREFIX$", "addon.toml"):
            if required not in listing(d):
                fails.append(f"addons/{addon}: missing {required}")
    return fails


TRIG_RE = re.compile(r"\b(sin|cos|tan|atan|atan2|sqrt|abs|exp|log|ln|round|floor|ceil)\b")
STRING_RE = re.compile(r'"(?:[^"]|"")*"')
COMMENT_RE = re.compile(r"//.*?$|/\*.*?\*/", re.S | re.M)


def check_hemtt_portable():
    fails = []
    for path in source_files():
        if not path.lower().endswith((".hpp", ".cpp")):
            continue
        rel = os.path.relpath(path, ROOT)
        text = read(path).decode("utf-8", "replace")
        for m in re.finditer(r'#include\s+"[^"]*"\s*;', text):
            fails.append(f"{rel}: ';' after #include (HEMTT rejects it)")
        stripped = COMMENT_RE.sub("", text)
        for i, line in enumerate(stripped.split("\n"), 1):
            if line.lstrip().startswith("#"):
                # macro bodies are checked where they expand; the QUOTE()d trig
                # macros keep their bare _EXPR forms for composition
                continue
            code = STRING_RE.sub('""', line)
            if TRIG_RE.search(code) and "=" in code:
                fails.append(f"{rel}:{i}: unquoted SQF function in a config value - HEMTT evaluates it at build time with the wrong semantics; QUOTE() it")
            if re.search(r"=\s*\{\s*\[", code):
                fails.append(f"{rel}:{i}: square-bracket array in a config value - CfgConvert shipped it as strings, HEMTT rejects it; use braces")
    return fails


def report_orphan_headers():
    included = set()
    for path in source_files():
        if not path.lower().endswith((".hpp", ".cpp", ".h", ".sqf", ".cfg")):
            continue
        text = read(path).decode("utf-8", "replace")
        for m in INCLUDE_RE.finditer(text):
            cand = resolve_include(os.path.dirname(path), m.group(1))
            included.add(os.path.normcase(os.path.abspath(cand)))
    orphans = []
    for path in source_files():
        low = path.lower()
        if not (low.endswith(".hpp") or low.endswith(".inc.sqf")):
            continue
        if os.path.normcase(os.path.abspath(path)) not in included:
            orphans.append(os.path.relpath(path, ROOT))
    return orphans


# --- variant layering --------------------------------------------------------
# The pack is layered: main -> common base (h60_config + uh60 assets) -> systems ->
# variant PBOs (leaves) -> HeliSim pack and optional compat. A variant's classes are declared and
# configured only inside its own PBO; systems talk to variants through the base
# class and hct_trait_* config, never by name.

VARIANT_ADDONS = {"uh60m", "s70i", "hh60", "mh60m", "mh60s"}
# optional compat addons may re-open variants (they load after them), and so may the
# HeliSim pack: HeliSim Core's pack template keeps every BMKHS_HeliSim declaration in
# the pack, so it re-opens each variant for its seats and loads after them
COMPAT_ADDONS = {"h60_acre", "h60_aar", "h60_air_control", "h60_compat_vtx", "h60_helisim"}
VARIANT_DECL_RE = re.compile(r"^\s*class\s+(hct_\w+)\s*:\s*hct_H60_base\b", re.M | re.I)
LINE_COMMENT_RE = re.compile(r"//[^\n]*")
BLOCK_COMMENT_RE = re.compile(r"/\*.*?\*/", re.S)


def variant_classes():
    names = set()
    for addon in VARIANT_ADDONS:
        d = os.path.join(ADDONS, addon)
        for dp, dn, fn in os.walk(d):
            for f in fn:
                if f.lower().endswith((".hpp", ".cpp")):
                    text = read(os.path.join(dp, f)).decode("utf-8", "replace")
                    names.update(n.lower() for n in VARIANT_DECL_RE.findall(text))
    return names


def strip_comments(text):
    return LINE_COMMENT_RE.sub("", BLOCK_COMMENT_RE.sub("", text))


def check_variant_layering():
    fails = []
    variants = variant_classes()
    if not variants:
        return ["no variant classes found in " + ", ".join(sorted(VARIANT_ADDONS))]
    class_re = re.compile(r"\bclass\s+(" + "|".join(sorted(variants)) + r")\b", re.I)
    literal_re = re.compile(r'"(' + "|".join(sorted(variants)) + r')"', re.I)
    for path in source_files():
        rel = os.path.relpath(path, ROOT)
        addon = rel.split(os.sep)[1]
        if addon in VARIANT_ADDONS:
            continue
        low = path.lower()
        text = strip_comments(read(path).decode("utf-8", "replace"))
        if low.endswith((".hpp", ".cpp")) and addon not in COMPAT_ADDONS:
            for m in class_re.finditer(text):
                fails.append(f"{rel}: declares variant class {m.group(1)} outside its variant PBO")
        if low.endswith(".sqf"):
            for m in literal_re.finditer(text):
                fails.append(f"{rel}: hard-coded variant classname \"{m.group(1)}\" - use a hct_trait_* (GET_TRAIT/HAS_TRAIT)")
    return fails


BASE_ADDONS = ("h60_config", "uh60")
BASE_MAY_CALL = ("config", "main")
# Two Eden attribute expressions stay in the base. Moving them means re-opening the base's
# Attributes class from h60_misc, and in game that changed its parent and dropped the
# attribute ACE adds to it (in-game dump, 2026-12-12). They are run-time calls.
BASE_EXCEPTIONS = {"hct_h60_misc_fnc_setDoorNumbers", "hct_h60_misc_fnc_fold"}
PACK_FNC_RE = re.compile(r"\bhct_h60_([a-z0-9_]+?)_fnc_\w+")


def check_base_layering():
    fails = []
    for path in source_files():
        rel = os.path.relpath(path, ROOT).replace(os.sep, "/")
        if rel.split("/")[1] not in BASE_ADDONS:
            continue
        text = strip_comments(read(path).decode("utf-8", "replace"))
        for m in PACK_FNC_RE.finditer(text):
            if m.group(1) not in BASE_MAY_CALL and m.group(0) not in BASE_EXCEPTIONS:
                fails.append(f"{rel}: the base names {m.group(0)} - add it from h60_{m.group(1)} instead")
    return fails


CORE_NAMES_FILE = os.path.join(ROOT, "tools", "core_names.txt")
CORE_TOKEN_RE = re.compile(r"bmkhs_[A-Za-z0-9_]+")
INCLUDE_LINE_RE = re.compile(r'^\s*#include\s+"[^"]*"', re.M)
# Placeholders in Core's reference that stand for a name the aircraft's own config gives.
# Each maps to the config keys whose values supply the name.
CORE_CONFIG_PLACEHOLDERS = {
    "auxtank": ("variablename",), "control": ("variablename",), "name": ("variablename",),
    "tank": ("variablename",), "variablename": ("variablename",), "comp": ("variablename",),
    "store": ("variablename",), "statename": ("statename",), "flowingvar": ("flowingvar",),
    "group": ("group",),
}
# Developer tools show Core's debug texts on purpose (Phase 4 ruling R3).
CORE_INTERNAL_ALLOWED = {"addons/h60_misc/functions/fnc_devPanel.sqf", "addons/h60_misc/functions/fnc_quickstart.sqf"}
# Not variables: Core's CfgPatches class and PBO prefix, and its CfgFunctions class.
CORE_LITERALS = {"bmkhs_helisim", "bmkhs_helisim_project"}


def core_pattern(name, pack_values):
    """Regex for one line of core_names.txt; <placeholders> become alternatives. None when
    the aircraft declares nothing for a config-named placeholder (the name cannot exist),
    or when the pattern is too open to check anything."""
    out = []
    for part in re.split(r"(<[^>]+>|\[n\])", name):
        if part == "[n]":
            out.append(r"\d*")
        elif part.startswith("<"):
            keys = CORE_CONFIG_PLACEHOLDERS.get(part[1:-1].lower())
            if keys:
                values = set().union(*(pack_values.get(k, set()) for k in keys))
                if not values:
                    return None
                out.append("(?:" + "|".join(sorted(map(re.escape, values), key=len, reverse=True)) + ")")
            elif "".join(out) == "bmkhs_":
                return None  # an open placeholder right after the prefix would match every name
            else:
                out.append("[A-Za-z0-9]+")
        else:
            out.append(re.escape(part))
    return "".join(out)


def check_core_names():
    if not os.path.isfile(CORE_NAMES_FILE):
        return ["tools/core_names.txt is missing - run tools/core_names.py refresh <HeliSim Core checkout>"]
    pack_dir = os.path.join(ADDONS, "h60_helisim")
    pack_values = {}
    for dp, dn, fn in os.walk(pack_dir):
        for f in fn:
            if f.lower().endswith((".hpp", ".cpp")):
                text = strip_comments(read(os.path.join(dp, f)).decode("utf-8", "replace"))
                for key, value in re.findall(r'\b(variableName|stateName|flowingVar|group)\s*=\s*"(\w+)"', text):
                    pack_values.setdefault(key.lower(), set()).add(value)
    pack_names = pack_values.get("variablename", set()) | pack_values.get("statename", set())
    exact = {"published": set(), "internal": set()}
    patterns = {"published": [], "internal": []}
    stems = set()  # the fixed start of every pattern, for names built with format or ##
    for line in read(CORE_NAMES_FILE).decode("utf-8").splitlines():
        if not line.strip() or line.startswith("#"):
            continue
        kind, name = line.split(None, 1)
        kind = "internal" if kind == "internal" else "published"
        if "<" in name or "[" in name:
            pattern = core_pattern(name.strip(), pack_values)
            if pattern:
                patterns[kind].append(pattern)
                stems.add(re.split(r"[<\[]", name.strip())[0])
        else:
            exact[kind].add(name.strip())
    regex = {k: re.compile("(?:" + "|".join(v) + r")\Z") if v else None for k, v in patterns.items()}

    def known(kind, token):
        return token in exact[kind] or bool(regex[kind] and regex[kind].match(token))

    all_exact = sorted(exact["published"] | exact["internal"])
    fails = []
    for path in source_files():
        if not path.lower().endswith((".sqf", ".hpp", ".cpp")):
            continue
        rel = os.path.relpath(path, ROOT).replace(os.sep, "/")
        text = strip_comments(read(path).decode("utf-8", "replace"))
        text = INCLUDE_LINE_RE.sub("", text)  # file paths are not names
        seen = set()
        for m in CORE_TOKEN_RE.finditer(text):
            token = m.group(0)
            if token in seen or token in CORE_LITERALS:
                continue
            seen.add(token)
            if text[m.end():m.end() + 1] in ("%", "#") or token.endswith("_"):
                # A name built with format or ##: only its start can be checked.
                if not (any(n.startswith(token) for n in all_exact)
                        or any(len(st) > len("bmkhs_") and (st.startswith(token) or token.startswith(st)) for st in stems)
                        or any(("bmkhs_" + n).startswith(token) or token.startswith("bmkhs_" + n) for n in pack_names)):
                    fails.append(f"{rel}: no HeliSim Core name starts with {token}")
                continue
            if known("published", token):
                continue
            if known("internal", token):
                if rel not in CORE_INTERNAL_ALLOWED:
                    fails.append(f"{rel}: {token} is on Core's 'internal - do not read' list")
                continue
            fails.append(f"{rel}: {token} is not a HeliSim Core name (tools/core_names.txt)")
    return fails


def report_own_function_calls(source):
    """Convert-when-touched (Phase 4): in the given files, list calls an addon makes to its
    own functions by their full name where FUNC(name) would do. Report only."""
    src = sys.stdin if source == "-" else open(source, encoding="utf-8")
    with src:
        files = [l.strip().replace("\\", "/") for l in src if l.strip()]
    total = 0
    for rel in files:
        parts = rel.split("/")
        path = os.path.join(ROOT, *parts)
        if len(parts) < 3 or parts[0] != "addons" or not rel.lower().endswith(".sqf") or not os.path.isfile(path):
            continue
        comp_file = os.path.join(ADDONS, parts[1], "script_component.hpp")
        if not os.path.isfile(comp_file):
            continue
        m = re.search(r"#define\s+COMPONENT\s+(\w+)", read(comp_file).decode("utf-8", "replace"))
        if not m:
            continue
        own = re.compile(r"\bhct_" + re.escape(m.group(1)) + r"_fnc_(\w+)")
        text = read(path).decode("utf-8", "replace")
        names = sorted(set(own.findall(text)))
        if names:
            total += len(names)
            print(f"info {rel}: FUNC() candidates - " + ", ".join(names))
    print(f"info own-function-calls: {total} longhand name(s) in {len(files)} changed file(s); report only")
    return 0


SLOT_SHEET = "addons/h60_main/script_macros.hpp"
SLOT_SIZE_FILE = "addons/h60_anvishud/config/cfgVehicles.hpp"
# h60_helisim keeps HeliSim Core's header regime, and its two cockpit scripts write their
# slots by number with a comment (ruled 2026-12-13). Everything else uses the names.
SLOT_EXEMPT_ADDONS = {"h60_helisim"}
SLOT_DEFINE_RE = re.compile(r"^[ \t]*#define[ \t]+(USERMFD([VT])_\w+)[ \t]+(\S+)", re.M)
SLOT_NAME_RE = re.compile(r"\bUSERMFD[VT]_\w+")
SLOT_SQF_BARE = (
    (re.compile(r"setUserMFD(?:Value|Text)\s*\[\s*\d+\s*,", re.I), "writes a slot by bare number"),
    (re.compile(r"getUserMFD(?:Value|Text)\s+(?:\w+|\([^()]*\))\s*\)?\s*(?:#|select)\s*\d+\b", re.I), "reads a slot by bare number"),
    (re.compile(r"\[[^\[\],]+,\s*\d+\s*,[^\[\]]*?\]\s*call\s+hct_h60_mfd_fnc_setUserText", re.I), "writes a text slot by bare number"),
)
SLOT_SOURCEINDEX_RE = re.compile(r"sourceIndex\s*=\s*(\d+)\s*;", re.I)
SLOT_SOURCE_RE = re.compile(r'\bsource\s*=\s*"?(\w+)"?', re.I)
SLOT_USERN_RE = re.compile(r"\buser(\d+)\b")
# Drawing macros whose argument becomes a user / userText sourceIndex: (argument position,
# row), or the position of the argument that names the source when the row is not fixed.
SLOT_MACROS = (
    (re.compile(r"\bTEXT_(?:LEFT|MID|RIGHT)_SCALED_USERTEXT\("), 3, "T"),
    (re.compile(r"\bTEXT_LEFT_MID_USERTEXT\("), 3, "T"),
    (re.compile(r"\bEICAS_LINE_(?:TEXT_)?USERTEXT\("), 3, "T"),
    (re.compile(r"\bBOXEDTEXT_USER\("), 5, "T"),
    (re.compile(r"\bTEXT_LEFT_SCALED_USERVAL\("), 3, "V"),
    (re.compile(r"\bEICAS_LABEL_VAL\("), 3, "V"),
    (re.compile(r"\bTEXT_(?:LEFT|MID|RIGHT)_SCALED_SOURCE\("), 5, 4),
)


def macro_args(text, open_paren):
    """Arguments of the macro call whose '(' is at open_paren, split at top-level commas."""
    depth, args, start, quoted = 0, [], open_paren + 1, False
    for i in range(open_paren, len(text)):
        c = text[i]
        if c == '"':
            quoted = not quoted
        elif not quoted:
            if c == "(":
                depth += 1
            elif c == ")":
                depth -= 1
                if depth == 0:
                    args.append(text[start:i])
                    return args
            elif c == "," and depth == 1:
                args.append(text[start:i])
                start = i + 1
    return None


def slot_source_near(lines, i):
    """The source = "..." that goes with the sourceIndex on line i: the same line, else the
    nearest line above or below inside the same class body. None when it is inherited."""
    m = SLOT_SOURCE_RE.findall(lines[i])
    if m:
        return m[-1].lower()
    for step in (-1, 1):
        j = i + step
        while 0 <= j < len(lines) and abs(j - i) <= 12:
            m = SLOT_SOURCE_RE.findall(lines[j])
            if m:
                return m[-1].lower()
            if "}" in lines[j] or re.search(r"\bclass\s+\w+", lines[j]) or (step < 0 and re.match(r"\s*[A-Z][A-Z0-9_]+\(", lines[j])):
                break
            j += step
    return None


def check_mfd_slots():
    fails = []
    sheet_text = strip_comments(read(os.path.join(ROOT, SLOT_SHEET)).decode("utf-8", "replace"))
    rows = {"V": {}, "T": {}}          # row -> number -> first name
    value = {}                         # name -> number
    pending = []
    for name, row, raw in SLOT_DEFINE_RE.findall(sheet_text):
        if name in value or any(name == p[0] for p in pending):
            fails.append(f"{SLOT_SHEET}: {name} is defined twice")
        elif raw.isdigit():
            n = int(raw)
            if n in rows[row]:
                fails.append(f"{SLOT_SHEET}: {name} and {rows[row][n]} both claim slot {n}; "
                             f"a share is written as #define {name} {rows[row][n]}")
            else:
                rows[row][n] = name
            value[name] = n
        else:
            pending.append((name, row, raw))
    for name, row, raw in pending:     # shares: a name that points at another name
        if raw in value and raw[7] == row:
            value[name] = value[raw]
        else:
            fails.append(f"{SLOT_SHEET}: {name} points at {raw}, which is not a slot name of the same row")
    if not rows["V"] or not rows["T"]:
        return [f"{SLOT_SHEET}: no USERMFDV_ / USERMFDT_ definitions found"]

    size_m = re.search(r"mfdMaxUserValues\s*=\s*(\d+)", read(os.path.join(ROOT, SLOT_SIZE_FILE)).decode("utf-8", "replace"))
    if not size_m:
        fails.append(f"{SLOT_SIZE_FILE}: mfdMaxUserValues not found")
    size = int(size_m.group(1)) if size_m else 0
    for name, n in sorted(value.items(), key=lambda kv: kv[1]):
        if size and n >= size:
            fails.append(f"{SLOT_SHEET}: {name} is slot {n}, past mfdMaxUserValues = {size}")

    for path in source_files():
        rel = os.path.relpath(path, ROOT).replace(os.sep, "/")
        low = rel.lower()
        if not low.endswith((".sqf", ".hpp", ".cpp")):
            continue
        raw_text = read(path).decode("utf-8", "replace")
        text = strip_comments(raw_text)
        if rel != SLOT_SHEET:
            for name, _, _ in SLOT_DEFINE_RE.findall(text):
                fails.append(f"{rel}: defines {name} - slots are claimed only in {SLOT_SHEET}")
        for name in sorted(set(SLOT_NAME_RE.findall(text))):
            if name not in value:
                fails.append(f"{rel}: {name} is not on the slot sheet ({SLOT_SHEET})")
        if rel.split("/")[1] in SLOT_EXEMPT_ADDONS:
            continue
        if low.endswith(".sqf"):
            if SLOT_NAME_RE.search(text) and not re.search(r'#include\s+"[^"]*script_component\.hpp"', text):
                fails.append(f"{rel}: uses a slot name without including script_component.hpp, so the name stays unresolved")
            for rx, what in SLOT_SQF_BARE:
                for m in rx.finditer(text):
                    fails.append(f"{rel}: {what} - use the USERMFDV_ / USERMFDT_ name: {' '.join(m.group(0).split())[:70]}")
            continue
        lines = text.split("\n")
        for i, line in enumerate(lines):
            if re.match(r"\s*#define\b", line):
                continue
            for m in SLOT_SOURCEINDEX_RE.finditer(line):
                src = slot_source_near(lines, i)
                if src in ("user", "usertext"):
                    fails.append(f"{rel}:{i + 1}: sourceIndex = {m.group(1)} on a {src} source - use the slot name")
                elif src is None:
                    fails.append(f"{rel}:{i + 1}: sourceIndex = {m.group(1)} with an inherited source - "
                                 f"use the slot name, or state the source in this class")
            for m in SLOT_USERN_RE.finditer(line):
                if int(m.group(1)) not in rows["V"]:
                    fails.append(f"{rel}:{i + 1}: user{m.group(1)} is not claimed on the slot sheet")
            for rx, pos, row in SLOT_MACROS:
                for m in rx.finditer(line):
                    args = macro_args(line, m.end() - 1)
                    if not args or len(args) <= pos or not args[pos].strip().isdigit():
                        continue
                    if not isinstance(row, str) and args[row].strip().strip('"').lower() not in ("user", "usertext"):
                        continue
                    fails.append(f"{rel}:{i + 1}: {m.group(0)[:-1]} is given slot {args[pos].strip()} as a bare number - use the slot name")
    return fails


CHECKS = [
    ("include-case", check_include_case),
    ("empty-files", check_empty_files),
    ("bom", check_bom),
    ("prep-parity", check_prep_parity),
    ("addon-layout", check_addon_layout),
    ("hemtt-portable", check_hemtt_portable),
    ("variant-layering", check_variant_layering),
    ("base-layering", check_base_layering),
    ("core-names", check_core_names),
    ("mfd-slots", check_mfd_slots),
    ("changelog-fragments", changelog_fragments.lint_errors),
]


def main():
    ap = argparse.ArgumentParser(description=__doc__, formatter_class=argparse.RawDescriptionHelpFormatter)
    ap.add_argument("--list", action="store_true")
    ap.add_argument("--only", help="comma-separated check names")
    ap.add_argument("--no-report", action="store_true", help="skip the report-only sections")
    ap.add_argument("--own-function-calls", metavar="FILE",
                    help="report only: longhand calls to an addon's own functions (FUNC() candidates) in the "
                         "files listed in FILE, or - for stdin; runs no other check and never fails")
    args = ap.parse_args()
    if args.own_function_calls:
        return report_own_function_calls(args.own_function_calls)
    if args.list:
        for name, _ in CHECKS:
            print(name)
        print("orphan-headers (report only)")
        return 0
    wanted = set(args.only.split(",")) if args.only else None
    failed = 0
    for name, fn in CHECKS:
        if wanted and name not in wanted:
            continue
        fails = fn()
        print(f"{'FAIL' if fails else 'ok  '} {name}" + (f"  ({len(fails)})" if fails else ""))
        for f in fails[:200]:
            print(f"       {f}")
        failed += len(fails)
    if not args.no_report and (not wanted or "orphan-headers" in wanted):
        orphans = report_orphan_headers()
        print(f"info orphan-headers  ({len(orphans)} not included by anything; report only)")
        for o in orphans[:60]:
            print(f"       {o}")
    print(f"\n{'FAILED' if failed else 'PASSED'}: {failed} problem(s)")
    return 1 if failed else 0


if __name__ == "__main__":
    sys.exit(main())
