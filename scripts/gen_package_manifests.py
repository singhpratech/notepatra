#!/usr/bin/env python3
# SPDX-License-Identifier: GPL-3.0-or-later
"""Generate (or check) the package-manager channel files under packaging/.

Every hash in packaging/ comes from a real input, never from a hand edit:

  * release assets   -> the release's SHA256SUMS file
  * files at the tag -> sha256 of the bytes at refs/tags/v<version>
  * MSI ProductCode  -> read out of the published MSI's Property table
  * cargo sources    -> rust-core/Cargo.lock at the tag

Templates live in packaging/templates/ (same relative path as the output,
plus ".in"). Tokens:

  @VERSION@ @TAG@ @REPO@ @RELEASE_DATE@ @TAG_COMMIT@ @MSI_PRODUCT_CODE@
  @SHA256:<asset>@    lowercase sha256 of a release asset ({version} expands)
  @SHA256U:<asset>@   the same, uppercase (winget convention)
  @SHA256GIT:<path>@  sha256 of <path> as committed at the tag

Generated besides the templates: packaging/flatpak/cargo-sources.json,
packaging/aur/notepatra-bin/.SRCINFO (derived from the rendered PKGBUILD
by bash, the way makepkg --printsrcinfo does) and packaging/inputs.json
(the non-hash inputs, so --check can re-render without the network for
anything but SHA256SUMS).

Stdlib only. Run through scripts/gen-package-manifests.sh.
"""

import argparse
import difflib
import hashlib
import json
import os
import re
import struct
import subprocess
import sys
import tempfile
import tomllib
import urllib.error
import urllib.request

REPO = "singhpratech/notepatra"
ROOT = os.path.dirname(os.path.dirname(os.path.abspath(__file__)))
PACKAGING = os.path.join(ROOT, "packaging")
TEMPLATES = os.path.join(PACKAGING, "templates")
UA = "notepatra-packaging-generator"

# What the published MSI must say about itself. A mismatch means the wrong
# file was published under the Lite MSI name (the release job picks MSIs with
# `ls | head -1`), so refuse to generate rather than ship a wrong ProductCode.
MSI_EXPECT = {
    "ProductName": "Notepatra",
    "UpgradeCode": "{8D5E3C42-1F9A-4B7E-9D6C-1A2B3C4D5E6F}",
    "Manufacturer": "Prateek Singh",
}
MSI_ASSET = "notepatra-{version}.msi"

# The first release whose MSIs may go to winget. MSIs up to v0.1.136 were
# built by the step whose light.exe run failed ICE30 in the v0.1.136 log (and
# was published anyway through continue-on-error), and they start Notepatra at
# the end of a silent install, which is how winget installs. packaging/ still renders v0.1.136 (the gate wants it
# to name the latest release) but package-channels.yml refuses to submit it:
# it runs --winget-submittable first.
WINGET_FIRST_VERSION = "0.1.137"


def _vtuple(v):
    return tuple(int(x) for x in v.split("."))


def winget_refusal(version):
    """None if `version` may be submitted to winget, else the reason."""
    if _vtuple(version) < _vtuple(WINGET_FIRST_VERSION):
        return (f"winget: refusing to submit Notepatra v{version}. MSIs up to v0.1.136 come from the "
                f"build step whose light.exe run failed ICE30 (v0.1.136 log) and start Notepatra after "
                f"a silent install, which is how winget installs. The first version winget may get is "
                f"v{WINGET_FIRST_VERSION}; see "
                f"packaging/README.md, \"winget\".")
    return None

# Exit codes for --check (release-check.sh reads them).
EXIT_OK, EXIT_FAIL, EXIT_OFFLINE, EXIT_PRETAG = 0, 1, 2, 3


class GenError(Exception):
    pass


# ── network / git helpers ────────────────────────────────────────────────

def http_get(url, timeout=60):
    """Return (status, bytes). status 0 = unreachable."""
    req = urllib.request.Request(url, headers={"User-Agent": UA})
    try:
        with urllib.request.urlopen(req, timeout=timeout) as r:
            return r.status, r.read()
    except urllib.error.HTTPError as e:
        return e.code, b""
    except (urllib.error.URLError, OSError):
        return 0, b""


def release_url(version, asset):
    return f"https://github.com/{REPO}/releases/download/v{version}/{asset}"


def git(*args):
    r = subprocess.run(["git", "-C", ROOT, *args], capture_output=True)
    return r.returncode, r.stdout


class TagFiles:
    """Bytes of files as committed at a tag: --tree dir, local git, or raw HTTP."""

    def __init__(self, version, tree=None):
        self.version, self.tree = version, tree

    def read(self, path):
        if self.tree:
            p = os.path.join(self.tree, path)
            if not os.path.isfile(p):
                raise GenError(f"--tree has no {path}")
            with open(p, "rb") as f:
                return f.read()
        rc, out = git("show", f"refs/tags/v{self.version}:{path}")
        if rc == 0:
            return out
        st, body = http_get(f"https://raw.githubusercontent.com/{REPO}/v{self.version}/{path}")
        if st == 200:
            return body
        raise GenError(f"cannot read {path} at v{self.version} "
                       f"(no local tag, raw download status {st})")


def tag_commit(version):
    rc, out = git("rev-parse", "--verify", "--quiet", f"refs/tags/v{version}^{{commit}}")
    if rc == 0:
        return out.decode().strip()
    rc, out = git("ls-remote", f"https://github.com/{REPO}.git",
                  f"refs/tags/v{version}^{{}}", f"refs/tags/v{version}")
    if rc == 0 and out:
        lines = dict((l.split("\t")[1], l.split("\t")[0]) for l in out.decode().splitlines())
        return lines.get(f"refs/tags/v{version}^{{}}") or lines.get(f"refs/tags/v{version}")
    return None


def release_date(version):
    st, body = http_get(f"https://api.github.com/repos/{REPO}/releases/tags/v{version}")
    if st == 200:
        return json.loads(body)["published_at"][:10]
    return None


def parse_sums(text):
    sums = {}
    for line in text.splitlines():
        m = re.fullmatch(r"([0-9a-f]{64})\s+\*?(\S+)", line.strip())
        if m:
            sums[m.group(2)] = m.group(1)
    if not sums:
        raise GenError("SHA256SUMS has no entries")
    return sums


def fetch_sums(version):
    """Return (status, text). status: 'ok', 'missing' (404), 'offline'."""
    st, body = http_get(release_url(version, "SHA256SUMS"))
    if st == 200:
        return "ok", body.decode()
    if st == 404:
        return "missing", None
    return "offline", None


# ── MSI ProductCode (Compound File Binary + MSI string pool) ─────────────

_MSI_B64 = "0123456789ABCDEFGHIJKLMNOPQRSTUVWXYZabcdefghijklmnopqrstuvwxyz._"


def _msi_stream_name(name):
    out = []
    for ch in name:
        c = ord(ch)
        if 0x3800 <= c < 0x4800:
            c -= 0x3800
            out.append(_MSI_B64[c & 0x3F])
            out.append(_MSI_B64[(c >> 6) & 0x3F])
        elif 0x4800 <= c < 0x4840:
            out.append(_MSI_B64[c - 0x4800])
        elif c == 0x4840:
            out.append("!")
        else:
            out.append(ch)
    return "".join(out)


def cfb_streams(path, wanted):
    """Read the named streams out of an OLE compound file (an .msi)."""
    with open(path, "rb") as f:
        data = f.read()
    if data[:8] != bytes.fromhex("d0cf11e0a1b11ae1"):
        raise GenError(f"{path}: not a compound file")
    ss = 1 << struct.unpack_from("<H", data, 0x1E)[0]
    mss = 1 << struct.unpack_from("<H", data, 0x20)[0]
    first_dir, = struct.unpack_from("<I", data, 0x30)
    cutoff, = struct.unpack_from("<I", data, 0x38)
    first_minifat, = struct.unpack_from("<I", data, 0x3C)
    first_difat, n_difat = struct.unpack_from("<II", data, 0x44)
    END = 0xFFFFFFFE

    def sector(n):
        return data[(n + 1) * ss:(n + 2) * ss]

    fat_sectors = [x for x in struct.unpack_from("<109I", data, 0x4C) if x < 0xFFFFFFFA]
    d = first_difat
    for _ in range(n_difat):
        if d >= 0xFFFFFFFA:
            break
        ent = struct.unpack(f"<{ss // 4}I", sector(d))
        fat_sectors += [x for x in ent[:-1] if x < 0xFFFFFFFA]
        d = ent[-1]
    fat = []
    for s in fat_sectors:
        fat += struct.unpack(f"<{ss // 4}I", sector(s))

    def chain(start, table):
        seen, n = [], start
        while n != END and n < len(table) and len(seen) <= len(table):
            seen.append(n)
            n = table[n]
        return seen

    directory = b"".join(sector(s) for s in chain(first_dir, fat))
    entries = []
    for off in range(0, len(directory), 128):
        e = directory[off:off + 128]
        nlen, = struct.unpack_from("<H", e, 64)
        name = e[:max(nlen - 2, 0)].decode("utf-16-le", "replace")
        etype = e[66]
        start, size = struct.unpack_from("<IQ", e, 116)
        if ss == 512:
            size &= 0xFFFFFFFF
        entries.append((name, etype, start, size))
    root = entries[0]
    ministream = b"".join(sector(s) for s in chain(root[2], fat))
    minifat = []
    for s in chain(first_minifat, fat) if first_minifat != END else []:
        minifat += struct.unpack(f"<{ss // 4}I", sector(s))

    out = {}
    for name, etype, start, size in entries[1:]:
        if etype != 2:
            continue
        decoded = _msi_stream_name(name)
        if decoded not in wanted:
            continue
        if size < cutoff:
            buf = b"".join(ministream[n * mss:(n + 1) * mss] for n in chain(start, minifat))
        else:
            buf = b"".join(sector(n) for n in chain(start, fat))
        out[decoded] = buf[:size]
    missing = set(wanted) - set(out)
    if missing:
        raise GenError(f"{path}: streams not found: {sorted(missing)}")
    return out


def msi_properties(path):
    s = cfb_streams(path, {"!_StringPool", "!_StringData", "!Property"})
    pool, sdata = s["!_StringPool"], s["!_StringData"]
    codepage, = struct.unpack_from("<I", pool, 0)
    refsize = 3 if codepage & 0x80000000 else 2
    strings, off, i = [""], 0, 4
    while i + 4 <= len(pool):
        ln, rc = struct.unpack_from("<HH", pool, i)
        i += 4
        if ln == 0 and rc != 0:  # long string: real length in the next dword
            ln, = struct.unpack_from("<I", pool, i)
            i += 4
        strings.append(sdata[off:off + ln].decode("utf-8", "replace"))
        off += ln
    prop = s["!Property"]
    rows = len(prop) // (2 * refsize)

    def ref(col, row):
        o = (col * rows + row) * refsize
        return strings[int.from_bytes(prop[o:o + refsize], "little")]

    return {ref(0, r): ref(1, r) for r in range(rows)}


def msi_product_code(msi_path, version):
    p = msi_properties(msi_path)
    problems = [f"{k}={p.get(k)!r} (expected {v!r})" for k, v in MSI_EXPECT.items() if p.get(k) != v]
    if p.get("ProductVersion") != version:
        problems.append(f"ProductVersion={p.get('ProductVersion')!r} (expected {version!r})")
    if problems:
        raise GenError(f"{os.path.basename(msi_path)} is not the Lite MSI for {version}: "
                       + "; ".join(problems))
    code = p.get("ProductCode", "")
    if not re.fullmatch(r"\{[0-9A-F]{8}-([0-9A-F]{4}-){3}[0-9A-F]{12}\}", code):
        raise GenError(f"MSI ProductCode looks wrong: {code!r}")
    return code


def product_code_from_release(version, sums):
    asset = MSI_ASSET.format(version=version)
    if asset not in sums:
        raise GenError(f"SHA256SUMS lists no {asset}")
    with tempfile.TemporaryDirectory() as td:
        dest = os.path.join(td, asset)
        st, body = http_get(release_url(version, asset), timeout=600)
        if st != 200:
            raise GenError(f"download of {asset} failed (status {st}); pass --msi or --msi-product-code")
        if hashlib.sha256(body).hexdigest() != sums[asset]:
            raise GenError(f"{asset} does not match SHA256SUMS")
        with open(dest, "wb") as f:
            f.write(body)
        return msi_product_code(dest, version)


# ── rendering ────────────────────────────────────────────────────────────

TOKEN = re.compile(r"@(SHA256U?|SHA256GIT):([^@\s]+)@|@([A-Z_]+)@")


def render(text, ctx, sums, tagfiles, where):
    def sub(m):
        kind, arg, plain = m.group(1), m.group(2), m.group(3)
        if plain:
            if plain not in ctx:
                raise GenError(f"{where}: unknown token @{plain}@")
            return ctx[plain]
        if kind == "SHA256GIT":
            return hashlib.sha256(tagfiles.read(arg)).hexdigest()
        asset = arg.replace("{version}", ctx["VERSION"])
        if asset not in sums:
            raise GenError(f"{where}: SHA256SUMS for v{ctx['VERSION']} lists no {asset} "
                           "(asset renamed or not published?)")
        h = sums[asset]
        return h.upper() if kind == "SHA256U" else h
    return TOKEN.sub(sub, text)


def cargo_sources(lock_bytes):
    """flatpak-cargo-generator layout for crates.io packages (no git deps)."""
    lock = tomllib.loads(lock_bytes.decode())
    out = []
    for pkg in sorted(lock.get("package", []), key=lambda p: (p["name"], p["version"])):
        src = pkg.get("source")
        if src is None:
            continue  # the workspace crate itself
        if src != "registry+https://github.com/rust-lang/crates.io-index":
            raise GenError(f"Cargo.lock: {pkg['name']} comes from {src}; only crates.io is supported "
                           "(use flatpak-cargo-generator.py for git dependencies)")
        name, ver, ck = pkg["name"], pkg["version"], pkg["checksum"]
        dest = f"cargo/vendor/{name}-{ver}"
        out.append({"type": "archive", "archive-type": "tar-gzip",
                    "url": f"https://static.crates.io/crates/{name}/{name}-{ver}.crate",
                    "sha256": ck, "dest": dest})
        out.append({"type": "inline", "contents": json.dumps({"package": ck, "files": {}}),
                    "dest": dest, "dest-filename": ".cargo-checksum.json"})
    out.append({"type": "inline",
                "contents": '[source.vendored-sources]\ndirectory = "cargo/vendor"\n\n'
                            '[source.crates-io]\nreplace-with = "vendored-sources"\n',
                "dest": "cargo", "dest-filename": "config"})
    return json.dumps(out, indent=4) + "\n"


SRCINFO_SH = r'''
set -e
source "$1"
known_hash_algos=(cksum md5 sha1 sha224 sha256 sha384 sha512 b2)
w() { local k=$1; shift; local v; for v in "$@"; do [[ -n $v ]] && printf '\t%s = %s\n' "$k" "$v"; done; return 0; }
arr() { local n=$1; declare -p "$n" >/dev/null 2>&1 || return 0; local -n r=$n; w "$n" "${r[@]}"; }
printf 'pkgbase = %s\n' "${pkgbase:-$pkgname}"
for a in pkgdesc pkgver pkgrel epoch url install changelog; do [[ -n ${!a:-} ]] && w "$a" "${!a}"; done
for a in arch groups license checkdepends makedepends depends optdepends provides conflicts \
         replaces noextract options backup source validpgpkeys "${known_hash_algos[@]/%/sums}"; do arr "$a"; done
for c in "${arch[@]}"; do
  [[ $c == any ]] && continue
  for a in source provides conflicts depends replaces optdepends makedepends checkdepends \
           "${known_hash_algos[@]/%/sums}"; do arr "${a}_$c"; done
done
printf '\npkgname = %s\n' "$pkgname"
'''


def srcinfo(pkgbuild_path):
    r = subprocess.run(["bash", "-c", SRCINFO_SH, "srcinfo", pkgbuild_path],
                       capture_output=True, text=True)
    if r.returncode != 0:
        raise GenError(f"bash could not source {pkgbuild_path}: {r.stderr.strip()}")
    return r.stdout


def generate(out_dir, inputs, sums, tagfiles):
    """Render everything into out_dir. Returns the list of relative paths written."""
    ctx = {
        "VERSION": inputs["version"],
        "TAG": "v" + inputs["version"],
        "REPO": REPO,
        "RELEASE_DATE": inputs["release_date"],
        "TAG_COMMIT": inputs["tag_commit"],
        "MSI_PRODUCT_CODE": inputs["msi_product_code"],
    }
    written = []
    for base, _dirs, files in os.walk(TEMPLATES):
        for fn in sorted(files):
            if not fn.endswith(".in"):
                continue
            src = os.path.join(base, fn)
            rel = os.path.relpath(src, TEMPLATES)[:-3]
            with open(src, encoding="utf-8") as f:
                text = render(f.read(), ctx, sums, tagfiles, rel)
            dst = os.path.join(out_dir, rel)
            os.makedirs(os.path.dirname(dst), exist_ok=True)
            with open(dst, "w", encoding="utf-8", newline="\n") as f:
                f.write(text)
            written.append(rel)
    rel = "flatpak/cargo-sources.json"
    with open(os.path.join(out_dir, rel), "w", encoding="utf-8", newline="\n") as f:
        f.write(cargo_sources(tagfiles.read("rust-core/Cargo.lock")))
    written.append(rel)
    pkgbuild = os.path.join(out_dir, "aur/notepatra-bin/PKGBUILD")
    rel = "aur/notepatra-bin/.SRCINFO"
    with open(os.path.join(out_dir, rel), "w", encoding="utf-8", newline="\n") as f:
        f.write(srcinfo(pkgbuild))
    written.append(rel)
    rel = "inputs.json"
    with open(os.path.join(out_dir, rel), "w", encoding="utf-8", newline="\n") as f:
        f.write(json.dumps({k: inputs[k] for k in
                            ("version", "release_date", "tag_commit", "msi_product_code")},
                           indent=2) + "\n")
    written.append(rel)
    return sorted(written)


# ── winget schema validation (JSON Schema draft-07 subset the winget schemas use) ──

WINGET_SCHEMA_VERSION = "1.28.0"
WINGET_KINDS = {"version": "version", "installer": "installer", "defaultLocale": "defaultLocale"}


def _schema_errors(inst, schema, root, path="$"):
    if "$ref" in schema:
        ref = schema["$ref"]
        if not ref.startswith("#/"):
            return [f"{path}: unsupported $ref {ref}"]
        node = root
        for part in ref[2:].split("/"):
            node = node[part]
        return _schema_errors(inst, node, root, path)
    errs = []
    types = schema.get("type")
    if types is not None:
        types = types if isinstance(types, list) else [types]
        ok = {
            "string": lambda v: isinstance(v, str),
            "integer": lambda v: isinstance(v, int) and not isinstance(v, bool),
            "number": lambda v: isinstance(v, (int, float)) and not isinstance(v, bool),
            "boolean": lambda v: isinstance(v, bool),
            "array": lambda v: isinstance(v, list),
            "object": lambda v: isinstance(v, dict),
            "null": lambda v: v is None,
        }
        if not any(ok[t](inst) for t in types):
            return [f"{path}: {inst!r} is not of type {types}"]
    if "const" in schema and inst != schema["const"]:
        errs.append(f"{path}: {inst!r} != const {schema['const']!r}")
    if "enum" in schema and inst not in schema["enum"]:
        errs.append(f"{path}: {inst!r} not in enum")
    if isinstance(inst, str):
        if "minLength" in schema and len(inst) < schema["minLength"]:
            errs.append(f"{path}: shorter than {schema['minLength']}")
        if "maxLength" in schema and len(inst) > schema["maxLength"]:
            errs.append(f"{path}: longer than {schema['maxLength']}")
        if "pattern" in schema and not re.search(schema["pattern"], inst):
            errs.append(f"{path}: {inst!r} does not match {schema['pattern']}")
        if schema.get("format") == "date" and not re.fullmatch(r"\d{4}-\d{2}-\d{2}", inst):
            errs.append(f"{path}: {inst!r} is not a YYYY-MM-DD date")
    if isinstance(inst, (int, float)) and not isinstance(inst, bool):
        if "minimum" in schema and inst < schema["minimum"]:
            errs.append(f"{path}: below minimum")
        if "maximum" in schema and inst > schema["maximum"]:
            errs.append(f"{path}: above maximum")
    if isinstance(inst, list):
        if "minItems" in schema and len(inst) < schema["minItems"]:
            errs.append(f"{path}: fewer than {schema['minItems']} items")
        if "maxItems" in schema and len(inst) > schema["maxItems"]:
            errs.append(f"{path}: more than {schema['maxItems']} items")
        if schema.get("uniqueItems") and len({json.dumps(i, sort_keys=True) for i in inst}) != len(inst):
            errs.append(f"{path}: items not unique")
        if "items" in schema:
            for i, v in enumerate(inst):
                errs += _schema_errors(v, schema["items"], root, f"{path}[{i}]")
    if isinstance(inst, dict):
        for k in schema.get("required", []):
            if k not in inst:
                errs.append(f"{path}: missing required {k}")
        props = schema.get("properties", {})
        for k, v in inst.items():
            if k in props:
                errs += _schema_errors(v, props[k], root, f"{path}.{k}")
            elif schema.get("additionalProperties") is False:
                errs.append(f"{path}: unexpected property {k}")
    if "oneOf" in schema:
        n = sum(1 for s in schema["oneOf"] if not _schema_errors(inst, s, root, path))
        if n != 1:
            errs.append(f"{path}: matches {n} of oneOf (need exactly 1)")
    if "not" in schema and not _schema_errors(inst, schema["not"], root, path):
        errs.append(f"{path}: matches a 'not' schema")
    return errs


def _yaml_load(path):
    """Load a winget manifest. PyYAML when present; winget YAML is plain enough that
    a missing PyYAML is reported instead of guessed at."""
    try:
        import yaml  # noqa: PLC0415 (optional dependency, validation only)
    except ImportError:
        raise GenError("PyYAML is needed for --validate-winget")

    class StrDates(yaml.SafeLoader):
        pass
    # Keep ReleaseDate a string, as winget reads it (the schema says format: date).
    StrDates.yaml_implicit_resolvers = {
        k: [(tag, rx) for tag, rx in v if tag != "tag:yaml.org,2002:timestamp"]
        for k, v in yaml.SafeLoader.yaml_implicit_resolvers.items()}
    with open(path, encoding="utf-8") as f:
        return yaml.load(f, Loader=StrDates)


def validate_winget(manifest_root, schema_dir):
    """Validate every winget manifest under manifest_root. Returns error list."""
    errors, seen = [], 0
    for base, _d, files in os.walk(manifest_root):
        for fn in sorted(files):
            if not fn.endswith(".yaml"):
                continue
            p = os.path.join(base, fn)
            doc = _yaml_load(p)
            kind = doc.get("ManifestType")
            if kind not in WINGET_KINDS:
                errors.append(f"{p}: unknown ManifestType {kind!r}")
                continue
            if doc.get("ManifestVersion") != WINGET_SCHEMA_VERSION:
                errors.append(f"{p}: ManifestVersion {doc.get('ManifestVersion')} != {WINGET_SCHEMA_VERSION}")
            sp = os.path.join(schema_dir, f"manifest.{WINGET_KINDS[kind]}.{WINGET_SCHEMA_VERSION}.json")
            with open(sp, encoding="utf-8") as f:
                schema = json.load(f)
            errors += [f"{os.path.relpath(p, manifest_root)}: {e}" for e in _schema_errors(doc, schema, schema)]
            seen += 1
    if seen == 0:
        errors.append(f"no winget manifests under {manifest_root}")
    return errors


# ── modes ────────────────────────────────────────────────────────────────

def cmake_version():
    with open(os.path.join(ROOT, "CMakeLists.txt"), encoding="utf-8") as f:
        m = re.search(r"project\(Notepatra VERSION (\d+\.\d+\.\d+)", f.read())
    return m.group(1)


def load_sums(args, version):
    if args.sums:
        with open(args.sums, encoding="utf-8") as f:
            return parse_sums(f.read())
    st, text = fetch_sums(version)
    if st != "ok":
        raise GenError(f"SHA256SUMS for v{version}: {st} "
                       f"({'release not published yet' if st == 'missing' else 'network unreachable'})")
    return parse_sums(text)


def cmd_generate(args):
    version = args.version
    if not re.fullmatch(r"\d+\.\d+\.\d+", version):
        raise GenError(f"bad version {version!r}")
    sums = load_sums(args, version)
    tagfiles = TagFiles(version, args.tree)
    if args.msi_product_code:
        code = args.msi_product_code.upper()
    elif args.msi:
        if hashlib.sha256(open(args.msi, "rb").read()).hexdigest() != sums.get(MSI_ASSET.format(version=version)):
            raise GenError(f"{args.msi} does not match SHA256SUMS")
        code = msi_product_code(args.msi, version)
    else:
        code = product_code_from_release(version, sums)
    inputs = {
        "version": version,
        "release_date": args.release_date or release_date(version),
        "tag_commit": args.tag_commit or tag_commit(version),
        "msi_product_code": code,
    }
    for k in ("release_date", "tag_commit"):
        if not inputs[k]:
            raise GenError(f"could not determine {k}; pass --{k.replace('_', '-')}")
    refusal = winget_refusal(version)
    if refusal:
        print(f"  ⚠ {refusal} The winget files below are rendered for the packaging/ gate only.")
    out = args.out or PACKAGING
    # Render everything first: a missing asset or file must not leave a
    # half-updated packaging/ behind.
    with tempfile.TemporaryDirectory() as td:
        written = generate(td, inputs, sums, tagfiles)
        for rel in written:
            dst = os.path.join(out, rel)
            os.makedirs(os.path.dirname(dst), exist_ok=True)
            with open(os.path.join(td, rel), "rb") as fi, open(dst, "wb") as fo:
                fo.write(fi.read())
            shown = os.path.relpath(dst, ROOT) if dst.startswith(ROOT + os.sep) else dst
            print(f"  wrote {shown}")
    return EXIT_OK


def compare(out_dir, inputs, sums, tagfiles):
    """Re-render into a temp dir and diff against out_dir. Returns problem list."""
    problems = []
    with tempfile.TemporaryDirectory() as td:
        try:
            written = generate(td, inputs, sums, tagfiles)
        except GenError as e:
            return [str(e)]
        for rel in written:
            want_p, have_p = os.path.join(td, rel), os.path.join(out_dir, rel)
            with open(want_p, encoding="utf-8") as f:
                want = f.read()
            if not os.path.isfile(have_p):
                problems.append(f"{rel}: missing")
                continue
            with open(have_p, encoding="utf-8") as f:
                have = f.read()
            if want != have:
                diff = list(difflib.unified_diff(have.splitlines(), want.splitlines(),
                                                 f"packaging/{rel}", "regenerated", lineterm="", n=0))
                problems.append(f"{rel}: differs from a fresh render\n      "
                                + "\n      ".join(diff[2:12]))
    return problems


def latest_published():
    st, body = http_get(f"https://api.github.com/repos/{REPO}/releases/latest")
    if st == 200:
        return json.loads(body)["tag_name"].lstrip("v")
    return None


def cmd_check(args):
    out = args.out or PACKAGING
    current = args.version or os.environ.get("VERSION") or cmake_version()
    try:
        with open(os.path.join(out, "inputs.json"), encoding="utf-8") as f:
            inputs = json.load(f)
    except (OSError, ValueError) as e:
        print(f"  ✗ packaging/inputs.json unreadable ({e}); run scripts/gen-package-manifests.sh <version>")
        return EXIT_FAIL
    recorded = inputs["version"]

    def verify(version, sums_text):
        problems = compare(out, inputs, parse_sums(sums_text), TagFiles(version, args.tree))
        commit = None if args.tree else tag_commit(version)
        if commit and commit != inputs["tag_commit"]:
            problems.append(f"inputs.json tag_commit {inputs['tag_commit']} != v{version} -> {commit}")
        return problems

    if args.sums:  # offline/test mode: the caller vouches these are v<recorded>'s sums
        with open(args.sums, encoding="utf-8") as f:
            cur_status, cur_text = "ok", f.read()
        if recorded != current:
            cur_status = "missing"
    else:
        cur_status, cur_text = fetch_sums(current)

    if cur_status == "offline":
        print(f"  ⚠ GitHub unreachable: packaging/ (v{recorded}) not verified against any SHA256SUMS")
        return EXIT_OFFLINE

    if cur_status == "ok":
        if recorded != current:
            print(f"  ✗ v{current} is published but packaging/ still names v{recorded}")
            print(f"      fix: bash scripts/gen-package-manifests.sh {current}   # then commit packaging/")
            return EXIT_FAIL
        problems = verify(current, cur_text)
        if problems:
            print(f"  ✗ packaging/ (v{current}) does not match the published release:")
            for p in problems:
                print(f"      {p}")
            print(f"      fix: bash scripts/gen-package-manifests.sh {current}")
            return EXIT_FAIL
        print(f"  ✓ packaging/ names v{current}; every hash matches its SHA256SUMS and tag")
        return EXIT_OK

    # Pre-tag: the release being cut does not exist yet. packaging/ must then be
    # current as of the LATEST published release, and correct for it.
    print(f"  ⚠ v{current} is not published yet (pre-tag): packaging/ cannot name it until the "
          "release assets exist")
    latest = args.latest or latest_published()
    if latest is None:
        print(f"  ⚠ could not ask GitHub for the latest release: packaging/ (v{recorded}) unverified")
        return EXIT_OFFLINE
    if recorded != latest:
        print(f"  ✗ packaging/ names v{recorded} but the latest published release is v{latest} "
              "(channel files rotted)")
        print(f"      fix: bash scripts/gen-package-manifests.sh {latest}")
        return EXIT_FAIL
    if args.sums:
        prev_status, prev_text = "ok", cur_text
    else:
        prev_status, prev_text = fetch_sums(recorded)
    if prev_status != "ok":
        print(f"  ⚠ SHA256SUMS for v{recorded}: {prev_status}; packaging/ unverified")
        return EXIT_OFFLINE
    problems = verify(recorded, prev_text)
    if problems:
        print(f"  ✗ packaging/ (v{recorded}) does not match its own release:")
        for p in problems:
            print(f"      {p}")
        return EXIT_FAIL
    print(f"  ✓ packaging/ matches v{recorded}, the latest published release")
    print(f"  → after v{current} is published: bash scripts/gen-package-manifests.sh {current}")
    return EXIT_PRETAG


class _Parser(argparse.ArgumentParser):
    # argparse exits 2 on a usage error, which --check reserves for "offline";
    # a typo in release-check.sh must read as a failure, not a soft warning.
    def error(self, message):
        self.print_usage(sys.stderr)
        print(f"{self.prog}: error: {message}", file=sys.stderr)
        sys.exit(EXIT_FAIL)


def main(argv):
    ap = _Parser(prog="gen-package-manifests.sh", description=__doc__.split("\n")[0])
    ap.add_argument("version", nargs="?", help="release version to generate, e.g. 0.1.136")
    ap.add_argument("--check", action="store_true",
                    help="verify packaging/ instead of writing it (exit 0 ok, 1 fail, 2 offline, 3 pre-tag)")
    ap.add_argument("--out", help="output directory (default: packaging/)")
    ap.add_argument("--sums", help="use this SHA256SUMS file instead of downloading it")
    ap.add_argument("--msi", help="local copy of the release MSI (ProductCode source)")
    ap.add_argument("--msi-product-code", help="MSI ProductCode, skips reading the MSI")
    ap.add_argument("--release-date", help="YYYY-MM-DD (default: GitHub release published_at)")
    ap.add_argument("--tag-commit", help="commit the tag points at (default: git)")
    ap.add_argument("--tree", help="directory standing in for the tagged source tree (tests)")
    ap.add_argument("--latest", help="--check: latest published version (tests; default: GitHub API)")
    ap.add_argument("--msi-info", metavar="MSI", help="print an MSI's Property table and exit")
    ap.add_argument("--winget-submittable", action="store_true",
                    help=f"exit 0 if <version> may be submitted to winget (>= {WINGET_FIRST_VERSION}), "
                         "else print why and exit 1")
    ap.add_argument("--validate-winget", nargs=2, metavar=("MANIFEST_DIR", "SCHEMA_DIR"),
                    help=f"validate winget manifests against the {WINGET_SCHEMA_VERSION} JSON schemas")
    args = ap.parse_args(argv)
    try:
        if args.validate_winget:
            errs = validate_winget(*args.validate_winget)
            for e in errs:
                print(f"  ✗ {e}")
            if not errs:
                print(f"  ✓ winget manifests valid against schema {WINGET_SCHEMA_VERSION}")
            return EXIT_FAIL if errs else EXIT_OK
        if args.msi_info:
            for k, v in sorted(msi_properties(args.msi_info).items()):
                print(f"{k} = {v}")
            return EXIT_OK
        if args.winget_submittable:
            if not args.version or not re.fullmatch(r"\d+\.\d+\.\d+", args.version):
                ap.error("--winget-submittable needs a version like 0.1.137")
            refusal = winget_refusal(args.version)
            if refusal:
                print(f"  ✗ {refusal}")
                return EXIT_FAIL
            print(f"  ✓ winget: v{args.version} may be submitted (>= v{WINGET_FIRST_VERSION})")
            return EXIT_OK
        if args.check:
            return cmd_check(args)
        if not args.version:
            ap.error("version is required unless --check")
        return cmd_generate(args)
    except GenError as e:
        print(f"error: {e}", file=sys.stderr)
        return EXIT_FAIL


if __name__ == "__main__":
    sys.exit(main(sys.argv[1:]))
