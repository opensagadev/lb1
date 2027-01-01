#!/usr/bin/env python3
"""Alfred: what the repo's GitHub App (lb1-alfred) says, and the chores it does.

    tools/alfred.py note PR      write or amend his one comment on a pull request
    tools/alfred.py tidy         after a push to main: bring his note on every open
                                 PR up to date (conflicts, a red one now behind),
                                 and the branch of one that would merge itself
    tools/alfred.py checked SHA  after `build` or `pr` finished on SHA: amend his note
                                 on the PR whose head it is (what failed, what to do),
                                 and merge that PR if it may merge itself
    tools/alfred.py credit SHA   after the site deployed SHA: tell the authors of
                                 the PRs in it that they are on lb1.dev
    tools/alfred.py audit        the audit after a merge, where res/orig/ has the exe (the
                                 maintainer's machine, docs/pipeline.md): the real
                                 match, the commit status `exe`, and a PR for
                                 whatever make refresh changed
    tools/alfred.py token        print an installation token
    --dry                        say what he would write, write nothing

He writes one comment per pull request and keeps it current, instead
of a new one per event: note() composes it from the PR's state alone, so running
it twice changes nothing. His own refresh PRs get none. Every word he says is in
this file. Keep it plain, short and courteous, and exact about what to type,
since most readers are agents.

He merges a PR himself only if nobody need review it (needs_review) and `build`
is green on a head that has all of main. Whatever he can't tell goes to the
maintainer.

Workflows run this from main's checkout, never a PR's, with the App's token in
GH_TOKEN (pr.yml, alfred.yml). Without GH_TOKEN it mints one from the App's key
in ~/.config/lb1-alfred/ (key.pem, client-id), so he never speaks as you.
"""
import base64, json, math, os, re, subprocess, sys, time, traceback
from functools import lru_cache
from pathlib import Path

ROOT = Path(__file__).resolve().parent.parent
REPO = os.environ.get("GITHUB_REPOSITORY", "opensagadev/lb1")
MAINTAINER = "wasdhjklxyz"  # the person; REPO's owner is an organisation, which cannot review or be assigned
BOT = "lb1-alfred[bot]"
HOME = Path(os.environ.get("ALFRED_HOME", Path.home() / ".config/lb1-alfred"))
SITE = "https://lb1.dev"
MARK = "<!-- lb1-alfred -->"
CREDITED = "<!-- credited -->"
TITLE = re.compile(r"[a-z0-9][a-z0-9./_-]*(, [a-z0-9./_-]+)*: [^ ]")  # pr.yml's title check
BRANCH = "alfred/refresh"
DRY = False

WELCOME = "Hello @{who}, and welcome. Thank you for your first contribution."
AUTO = ("This changes nothing outside {roots}, so it needs no review. I will merge it once `build` is green "
        "and the branch has all of `main`.")
REVIEW = "This needs the maintainer's review: {why}. The maintainer merges it."
# why not
BEYOND = "it changes files outside {roots} ({paths})"
LIBRARY = "it changes files in `src/lib/`, which is for the libraries' own source ({paths})"
NOTES = "it changes `docs/functions/`, which instructs agents here, and is not from a maintainer"
MANY = "it changes more files than GitHub lists"
MODES = "{path} is not an ordinary file (mode 100644)"
LOST = ("it makes functions or variables worse that are exact on `main` ({which}), or removes them. Put them back as `main` has "
        "them, or the maintainer has to agree")
MEASURED = ("it changes `program` or `executable_*` in `matching.json`, which only a refresh with the original changes: take them "
            "from `main`")
UNREADABLE = "its `matching.json` is not one that the tools write"
CACHED = "one of its CI runs left a cache of its own, which a later run would trust (`gh cache list --ref {ref}`)"
OBJECTED = "@{who} has requested changes"
SILENCED = "its title would keep CI from running on `main`"
ELSEWHERE = "it is not aimed at `main`"
UNRELATED = "its branch shares no history with `main`"
DRAFT = "This is a draft, so it will not be merged yet. Mark it ready for review when it is."
APPROVAL = "GitHub holds CI for new contributors until the maintainer approves the run, so `build` is waiting."
BEHIND = ("`build` is green, but `main` has {n} newer commit{s}, and a branch needs them all to merge. "
          "I will update yours.")
UPDATING = ("`build` was green, but `main` had moved on, so I have merged it into your branch. `build` is running "
            "again. Run `git pull` before you push.")
UPDATED = "I merged `main` into your branch ({sha}). Run `git pull` before you push."
STUCK = ("`build` is green, but `main` has moved on and GitHub did not let me update your branch (\"{why}\"). "
         "Please update it: `git fetch origin && git rebase origin/main`, then `git push --force-with-lease`. "
         "I will merge it once `build` is green again.")
HELD = "`build` is green, but GitHub did not let me merge this (\"{why}\"). I will try again when something changes."
BAD_TITLE = ("Please change the title. It becomes the commit subject on `main` and must read `area: what changed`, "
             "for instance `gameapi: match Door_RegisterGizmo`: "
             "`gh pr edit {n} --title \"area: what changed\"`. The `pr` check stays red until then, and nothing merges.")
CONFLICT = ("This has merge conflicts with `main`. Run `git fetch origin && git rebase origin/main`, resolve them, "
            "then `git push --force-with-lease`.")
# the jobs of build.yml, by name, and what each looks at; and what failed in one, by the last error in its log
# (tools/decomp-tools/.github/actions/check/action.yml). Nothing else of the run's own wording is repeated: a PR's
# run uses the PR's copy of the workflow.
JOBS = {
    "check (source)": "`make check-source`: the format, and no more odd forms than allowed",
    "check (matches)": "`make check`, `matching.json` and the README's numbers, `make link`",
    "check (tools)": "a new version of the shared tools still finds mistakes",
}
FAULTS = {
    "make check-source failed": "source",
    "make check failed": "matches",
    "run tools/decomp-tools/decomp.py results and commit what it writes": "matching.json",
    "make link failed": "link",
    "this version of decomp-tools misses a mistake in this game": "selfcheck",
    "make vc8 failed": "compiler",
}
GREEN = "`build` passed on {sha}:"
RED = "`build` did not pass on {sha}:"
RED_LINES = "From the log:\n\n```\n{lines}\n```"
RED_MORE = "\n\n{n} more lines of this kind are not shown; `make check` lists them all."
RED_KIND = {
    "DIFF": ("A `DIFF` is a function of `config/symbols.csv` whose compiled bytes, or the things it refers to, "
             "disagree with `config/retail-hashes.csv`. `make match FUNC=0x<address>` shows the difference locally; if it "
             "will not match, put that function back as `main` has it rather than leave it claiming a match."),
    "LINT": ("Each `LINT` line names a file and what to change in it. "
             "One that points to `config/unchecked.tsv` has found something nothing compares with the original: "
             "take it out or give it a row in `config/symbols.csv`, or say in the PR why it must stay, for only the maintainer can allow it."),
    "DUP": ("A `DUP` is something defined already, and each line names both places. If the two are one and "
            "the same, keep only one; if yours is another function, give it another name."),
    "LAYOUT": ("A `LAYOUT` line is a matched function sitting in a file whose address range it falls outside. "
               "`make brief FUNC=0x<address>` names the file it belongs in; move it there."),
    "GAP": ("A `GAP` is a stretch of the game that no matched function has any longer: the function that did is "
            "changed or gone. Fix it, or put it back as `main` has it; if it only has a new name or file, "
            "`make symbols` updates `config/symbols.csv`."),
    "VTABLE": ("A `VTABLE` line names a slot holding another function than the original's. Check the order of the "
               "class's virtual functions, and which of them it overrides."),
}
RED_FORMAT = "The code is not formatted in {files}. Run `make fmt` inside `nix develop` and commit what it changes."
RED_STALE = ("`matching.json`, or the numbers made from it in `README.md` and `docs/badges/`, are not up to date. Run `make proof`, which needs no exe, and "
             "commit what it changes.")
RED_OTHER = ("For {jobs}, see the log linked above. If the failure does not come from your change, "
             "it needs the maintainer.")
RED_BEHIND = ("Your branch is also {n} commit{s} behind `main`, and `build` runs on it merged with `main`, so newer "
              "rules apply. `git fetch origin && git rebase origin/main`, then `make check`, shows the same locally; "
              "`git push --force-with-lease` once it passes.")
ALSO_PR = ("{which} also in #{n}, by @{who}. The second of the two to merge has to drop its copy, or `build` fails "
           "with a `DUP`. Please agree on which that is.")
MERGED = "Merged into `main` as {sha}. " + SITE + " updates within a few minutes."
ON_SITE_FIRST = ("Your work is on `main` as {sha} and on " + SITE + ", where you are listed among "
                 "[the contributors](" + SITE + "/#credits). Thank you.")
ON_SITE = ("Your work is on `main` as {sha} and on " + SITE + ", "
           "[credited to you](" + SITE + "/#credits).")
CLOSED = "Closed without merging. Nothing more is needed from you."
FOOT = "<sub>Alfred keeps this one comment up to date.</sub>"
TWICE = "This was posted twice by mistake; [the first comment]({url}) is the one kept up to date."

# the matching report in his note
MATCHING = ("**Matching report** from `matching.json`, this PR against its merge base\n\n"
            "| | before | this PR |\n|---|---:|---:|\n{figures}")
MATCHING_FUNCTIONS = "| function | before | this PR |\n|---|---|---|\n{rows}"
MATCHING_MORE = "\n\nAnd {n} more functions."

EXE_OK = "Matches the original: {verdict}"
EXE_BAD = "main does not match the original: {verdict}"
AUDIT_TITLE = "The audit finds that main does not match the original"
AUDIT_BODY = ("`main` at {sha} does not match the original executable. "
              "CI cannot see this: it compares against `config/retail-hashes.csv`, which is behind "
              "or mistaken.\n\n```\n{log}\n```\n\nI ran `make match` and `make check`; the commit carries the status `exe`. I will close "
              "this when it matches again.")
AUDIT_AGAIN = "Still failing at {sha}.\n\n```\n{log}\n```"
AUDIT_FIXED = "Fixed as of {sha}: {verdict}. Closing."
REFRESH_TITLE = "tools: update {files} from the exe"
REFRESH_BODY = ("The audit checked `main` at {sha} against the original ({verdict}). `make refresh` then changed:"
                "\n\n```\n{stat}\n```\n\nThese files need the exe, so only this machine can write them "
                "(docs/pipeline.md). Nothing here was written by hand. The maintainer's machine merges it once "
                "`build` is green, unless `config/retail-hashes.csv` changed: then it waits for the maintainer. "
                "The next audit replaces it.")
REFRESH_STALE = "`main` already has this, so it is no longer needed. Closed."


# what merges without review: src/, the addresses of what is in it and the list of both are judged by `build`, whoever
# wrote them.
# Nothing judges docs/functions/, which agents take instructions from
ROOTS = ("src/", "config/symbols.csv", "matching.json")
# the numbers of matching.json: `build` fails where they are not the ones that `results` writes. The rest of README.md is not judged
README = "README.md"
NUMBERS = (README, *(f"docs/badges/{name}.svg" for name in ("fuzzy", "exact", "executable", "functions")))
IN_README = re.compile(r"(?<=<!-- progress -->).*?(?=<!-- /progress -->)", re.S)
TRUSTED_ROOTS = (*ROOTS, "docs/functions/")
# other people's source, which a download replaces before `build` looks at it
LIBRARIES = "src/lib/"
# the permissions that make someone trusted: the right to push here (GitHub says maintain as write)
TRUSTED = ("admin", "write")
# what makes GitHub start no workflow for a commit
SKIP = re.compile(r"\[(?:skip ci|ci skip|no ci|skip actions|actions skip)\]|skip-checks", re.I)
# the lines of a PR's commit messages that the squash keeps (site/build.py models_of)
TRAILER = re.compile(r"^(?:co-authored-by: [^<>\n]{1,100} <[^<>\s]{1,200}>|generated-by: [\w .,/()+-]{1,100})(?=\s*$)",
                     re.I | re.M)


class Refused(Exception):
    """What GitHub answered instead."""

    def __str__(self):
        said = re.findall(r"gh: (.*)$", self.args[0], re.M)  # after the answer's JSON, on the same line
        return re.sub(r"[`<>\"]", "'", said[-1] if said else self.args[0])[:300]


def api(path, method="GET", **body):
    """One GitHub REST call as Alfred. path is under the repo unless it starts with /."""
    cmd = ["gh", "api", "-X", method, path[1:] if path.startswith("/") else f"repos/{REPO}/{path}"]
    r = subprocess.run(cmd + (["--input", "-"] if body else []), input=json.dumps(body) if body else None,
                       capture_output=True, text=True)
    if r.returncode:
        print(f"{method} {path}: {(r.stdout + r.stderr).strip()}", file=sys.stderr)
        raise Refused((r.stdout + r.stderr).strip())
    return json.loads(r.stdout) if r.stdout.strip() else None


def write(path, method, **body):
    if DRY:
        print(f"--dry: {method} {path}\n{body.get('body', json.dumps(body))}\n")
        return {}
    return api(path, method, **body)


def token():
    """An installation token minted from the App's key, an hour's worth."""
    b64 = lambda b: base64.urlsafe_b64encode(b).rstrip(b"=")
    now = int(time.time())
    head = b64(b'{"alg":"RS256","typ":"JWT"}') + b"." + b64(json.dumps(
        {"iat": now - 60, "exp": now + 300, "iss": (HOME / "client-id").read_text().strip()}).encode())
    sig = subprocess.run(["openssl", "dgst", "-sha256", "-sign", str(HOME / "key.pem")], input=head,
                         capture_output=True, check=True).stdout
    jwt = "Authorization: Bearer " + (head + b"." + b64(sig)).decode()  # gh's own header says "token"
    gh = lambda *a: json.loads(subprocess.run(["gh", "api", "-H", jwt, *a], capture_output=True, text=True,
                                              check=True).stdout)
    return gh("-X", "POST", f"app/installations/{gh(f'repos/{REPO}/installation')['id']}/access_tokens")["token"]


def settled(n):
    """The PR, once GitHub has worked out whether it still merges."""
    for _ in range(6):
        pr = api(f"pulls/{n}")
        if pr["state"] != "open" or pr["mergeable"] is not None:
            break
        time.sleep(2)
    return pr


def against_base(pr):
    """GitHub's comparison of the PR's head commit with its base branch, or
    None if they have no commit in common."""
    try:
        return api(f"compare/{pr['base']['ref']}...{pr['head']['sha']}?per_page=1")
    except Refused as e:
        if "HTTP 404" in e.args[0]:
            return None
        raise


def check_run(pr):
    """The newest run of build.yml on the PR's head commit, or None. Another PR
    can have the same head commit: its run may have used a cache of its own."""
    head = pr["head"]
    runs = api(f"actions/workflows/build.yml/runs?event=pull_request&head_sha={head['sha']}&per_page=100")
    where = lambda h: (h or {}).get("full_name")  # None: the fork is gone
    return next((r for r in runs["workflow_runs"] if where(head["repo"]) and
                 (r["head_branch"], where(r["head_repository"])) == (head["ref"], where(head["repo"]))), None)


def log_of(job):
    """A job's log. curl, not gh: gh refuses to print a log's escape sequences,
    and curl drops the token when GitHub redirects to where the log is kept."""
    r = subprocess.run(["curl", "-sfL", "--config", "-", f"https://api.github.com/repos/{REPO}/actions/jobs/{job}/logs"],
                       input=f'header = "Authorization: Bearer {os.environ["GH_TOKEN"]}"\n', capture_output=True,
                       text=True)
    return re.sub(r"\x1b\[[0-9;]*m", "", r.stdout)


def judged(pr, run, against):
    """(what to say of `build` on the PR's head, whether it failed), or None
    while run has yet to finish: how each of its jobs ended, and of those that
    failed the lines of their logs that name a fault, what each kind wants done,
    and whether the branch is behind main. The logs are the PR author's text:
    only lines of a known shape are quoted, inside a code fence."""
    sha = pr["head"]["sha"]
    if not run or run["status"] != "completed":
        return None
    jobs = {j["name"]: j for j in api(f"actions/runs/{run['id']}/jobs?per_page=100")["jobs"]}
    if not jobs.keys() & JOBS.keys():  # it ran before build.yml had these jobs
        return None
    bad = run["conclusion"] != "success"
    rows, notes, unread, lines = ["| job | looks at | result |", "|---|---|---|"], [], [], []
    for name, what in JOBS.items():
        job = jobs.get(name) or {"conclusion": "skipped"}
        ended = job["conclusion"]
        if ended == "skipped":
            rows.append(f"| {name} | {what} | " + ("not run |" if bad else "skipped: only docs changed |"))
            continue
        log = "" if ended == "success" else log_of(job["id"])
        step = next((FAULTS[said] for said in reversed(re.findall(r"^\S+ ##\[error\](.*)$", log, re.M)) if said in FAULTS), None)
        result = {"success": "passed", "failure": "**failed**" + (f" at `{step}`" if step else "")}.get(
            ended, "**did not finish**")
        rows.append(f"| {name} | {what} | [{result}]({job['html_url']}) |")
        if ended == "success":
            continue
        files = sorted(set(re.findall(r"^\S+ (src/[\w./-]+):\d+:\d+: error: code should be clang-formatted", log, re.M)))
        if step == "source" and files:
            notes.append(RED_FORMAT.format(files=", ".join(f"`{f}`" for f in files[:10])))
        elif step == "matches" and (new := re.findall(r"^\S+ ((?:DIFF|LINT|DUP|LAYOUT|GAP|VTABLE) +.*)$", log, re.M)):
            lines += [line for line in new if line not in lines]
        elif step == "source" and (new := re.findall(r"^\S+ ((?:oddscan|floatlit): .*)$", log, re.M)):
            lines += [line for line in new if line not in lines]
        elif step == "matching.json":
            notes.append(RED_STALE)
        else:
            unread.append(f"`{name}`")
    said = [(RED if bad else GREEN).format(sha=sha[:7]), "\n".join(rows)]
    if lines:
        # neither the end of the fence nor one of his own markers (CREDITED)
        quoted = "\n".join(l[:300].replace("```", "'''").replace("<!--", "< !--") for l in lines[:30])
        said.append(RED_LINES.format(lines=quoted) + (RED_MORE.format(n=len(lines) - 30) if lines[30:] else ""))
        said += [RED_KIND[k] for k in RED_KIND if any(l.startswith(k) for l in lines)]
    said += notes
    if unread:
        said.append(RED_OTHER.format(jobs=" and ".join(unread)))
    if bad and against and (n := against["behind_by"]):
        said.append(RED_BEHIND.format(n=n, s="" if n == 1 else "s"))
    return "\n\n".join(said), bad


# a function's row in config/symbols.csv that a patch adds or takes away: a variable's has no size
WROTE = re.compile(r"^([+-])0x([0-9a-fA-F]{8}),[^,\n]*,[1-9]", re.M)


def pages(path):
    """All of a REST listing."""
    out, page = [], 1
    while True:
        got = api(f"{path}?per_page=100&page={page}")
        out += got
        if len(got) < 100:
            return out
        page += 1


@lru_cache
def changed(n):
    """The files PR n changes, as GitHub lists them."""
    return pages(f"pulls/{n}/files")


@lru_cache
def written(n):
    """The addresses of the functions PR n writes. One it only moves or
    renames is not its work. GitHub leaves out the patch of a very large file,
    and what is in there goes unseen."""
    added, gone = set(), set()
    for f in changed(n):
        if f["filename"] == "config/symbols.csv":
            for sign, a in WROTE.findall(f.get("patch") or ""):
                (added if sign == "+" else gone).add(int(a, 16))
    return added - gone


@lru_cache
def open_prs():
    return api("pulls?state=open&per_page=100")


def some(addrs):
    """The subject of a sentence about these functions, with its verb."""
    listed = ", ".join(f"`{a:#010x}`" for a in sorted(addrs)[:5])
    more = f" and {len(addrs) - 5} more" if len(addrs) > 5 else ""
    return listed + more + (" is" if len(addrs) == 1 else " are")


def overlaps(pr):
    """What to say of other open PRs that have functions this PR writes."""
    n, mine = pr["number"], written(pr["number"])
    said = []
    for p in open_prs():
        if p["number"] == n:
            continue
        try:
            both = mine & written(p["number"])
        except Refused:  # GitHub can't list its files: no reason to say nothing of this one
            continue
        if both:
            said.append(ALSO_PR.format(which=some(both), n=p["number"], who=p["user"]["login"]))
    return said


def my_comments(n):
    """The comments on n that carry his mark, his own before anyone's who pasted it, oldest first."""
    marked = [c for c in api(f"issues/{n}/comments?per_page=100") if c["body"].startswith(MARK)]
    return sorted(marked, key=lambda c: c["user"]["login"] != BOT)


def post(n, notes, said):
    """Write his one comment on n, or amend it (the first of notes) where it differs. A later one of his own
    (two runs once wrote at the same time) is cut to a line pointing at the first."""
    body = "\n\n".join([MARK, *said, FOOT])
    if not notes:
        write(f"issues/{n}/comments", "POST", body=body)
        return
    first, *later = notes
    if first["body"] != body:
        write(f"issues/comments/{first['id']}", "PATCH", body=body)
    for c in later:
        pointer = f"{MARK}\n\n{TWICE.format(url=first['html_url'])}"
        if c["user"]["login"] == BOT and c["body"] != pointer:
            write(f"issues/comments/{c['id']}", "PATCH", body=pointer)


def ask_review(pr):
    """Put the maintainer on a PR that waits for him, once per head commit. Drafts wait."""
    n = pr["number"]
    if pr["draft"] or pr["user"]["login"] == MAINTAINER or \
            MAINTAINER in {r["login"] for r in pr["requested_reviewers"]}:
        return
    if any(r["user"] and r["user"]["login"] == MAINTAINER and r["commit_id"] == pr["head"]["sha"]
           for r in api(f"pulls/{n}/reviews?per_page=100")):
        return
    write(f"pulls/{n}/requested_reviewers", "POST", reviewers=[MAINTAINER])


MATCHING_LIMIT = 32 << 20  # bytes; matching.json is about 9 MB
STATES = ("exact", "different", "unwritten")
# of `progress` in matching.json: the keys of the three headline numbers
COUNTS = ("total_bytes", "exact_match_bytes", "executable_matched_bytes", "functions", "exact_functions")
PERCENTS = ("exact_match_percent", "executable_match_percent")


def figures(progress):
    """The three headline numbers as table cells; percentages are cut off, never rounded up."""
    cut = lambda v: f"{math.floor(v * 100 + 1e-9) / 100:.2f}%"
    return {"Exact match": f"{cut(progress['exact_match_percent'])} ({progress['exact_match_bytes']:,} of "
                           f"{progress['total_bytes']:,} bytes)",
            "Whole exe": f"{cut(progress['executable_match_percent'])} "
                         f"({progress['executable_matched_bytes']:,} bytes)",
            "Functions": f"{progress['exact_functions']:,} of {progress['functions']:,}"}


def read_matching(blob):
    """(figures(), {address: matching_diff.Function}) of a matching.json a PR may have written, or None if it is not
    of the expected shape. Only the checked values leave here."""
    from report.matching_diff import Function
    number = lambda v, top: type(v) in (int, float) and 0 <= v <= top  # no bool, NaN or infinity
    try:
        got = json.loads(base64.b64decode(api(f"git/blobs/{blob}")["content"]))
        progress, rows = got["progress"], got["functions"]
        if len(rows) > 100_000 or not all(type(progress[k]) is int and number(progress[k], 10**12) for k in COUNTS) \
                or not all(number(progress[k], 100) for k in PERCENTS):
            return None
        functions = {}
        for row in rows:
            address, status, score = row["address"], row["status"], row["objdiff_percent"]
            if not re.fullmatch(r"0x[0-9a-f]{8}", address) or status not in STATES or not number(score, 100):
                return None
            functions[int(address, 16)] = Function(int(address, 16), str(row["name"])[:100], None, status,
                                                   status == "exact", float(score))
        return figures(progress), functions
    except (KeyError, TypeError, ValueError, RecursionError):
        return None


def code_span(text):
    """text, which a PR wrote, for a table cell: in a code span GitHub reads no markdown, HTML or mention."""
    text = re.sub(r"[^ -~]", "?", text).replace("`", "'").replace("\\", "?").replace("<!--", "< !--")
    return "`" + (text.strip().replace("|", "\\|") or "?") + "`"


def lost(pr, against):
    """Why matching.json keeps PR pr, which needs no review otherwise, from merging by itself, or None: `build` has proven
    that the file says what src/ compiles to, and not that this is as good as `main`. The last rule is about what CI
    can't measure without the original."""
    old, new = (committed(sha) for sha in (against["merge_base_commit"]["sha"], pr["head"]["sha"]))
    try:
        exact = lambda kept, kind: {row["address"] for row in kept[kind] if row["status"] == "exact"}
        others = lambda kept: {row["address"] for row in kept["data"] if row["status"] != "exact"}
        measured = lambda kept: (kept["program"], {k: v for k, v in kept["progress"].items() if k.startswith("executable_")})
        # a variable can become a part of another one, a function can't: its address has to stay
        gone = sorted({*(exact(old, "functions") - exact(new, "functions")), *(exact(old, "data") & others(new))})
        if not all(re.fullmatch(r"0x[0-9a-f]{8}", address) for address in gone):
            return UNREADABLE
        if gone:
            return LOST.format(which=", ".join(f"`{address}`" for address in gone[:3]) + (f" and {len(gone) - 3} more" if gone[3:] else ""))
        if new["progress"]["exact_match_bytes"] < old["progress"]["exact_match_bytes"]:
            return LOST.format(which="by their bytes")
        return MEASURED if measured(old) != measured(new) else None
    except (AttributeError, KeyError, TypeError, ValueError):
        return UNREADABLE


@lru_cache(maxsize=4)
def committed(sha):
    """matching.json of a commit, or None."""
    blob = matching_file(sha)
    try:
        return json.loads(base64.b64decode(api(f"git/blobs/{blob}")["content"])) if blob else None
    except (ValueError, RecursionError):
        return None


def matching_file(sha):
    """The blob of matching.json at a commit, or None where there is none or it is too large to read."""
    try:
        got = api(f"contents/matching.json?ref={sha}")
    except Refused as e:
        if "HTTP 404" in e.args[0]:
            return None
        raise
    return got["sha"] if isinstance(got, dict) and got["type"] == "file" and got["size"] <= MATCHING_LIMIT else None


def matching(pr, against):
    """The matching report of a PR, or None where no function and no headline number differs from the merge base.
    Both files are read through the API, as data."""
    if not against:
        return None
    old, new = matching_file(against["merge_base_commit"]["sha"]), matching_file(pr["head"]["sha"])
    if not old or not new or old == new:
        return None
    sys.path.insert(0, str(ROOT / "tools/decomp-tools"))
    from report.matching_diff import compare
    old, new = read_matching(old), read_matching(new)
    if not old or not new:
        return None
    changes = compare(old[1], new[1])
    if not changes and old[0] == new[0]:
        return None

    def state(f):
        return "absent" if f is None else f"different ({math.floor(f.score * 100) / 100:.2f}%)" \
            if f.status == "different" else f.status

    said = [MATCHING.format(figures="\n".join(f"| {k} | {v} | {new[0][k]} |" for k, v in old[0].items()))]
    if changes:
        rows = "\n".join(f"| {code_span(c.current.label)} `{c.current.address:#010x}` | {state(c.old)} | "
                         f"{state(c.new)} |" for c in changes[:20])
        said.append(MATCHING_FUNCTIONS.format(rows=rows) +
                    (MATCHING_MORE.format(n=len(changes) - 20) if changes[20:] else ""))
    return "\n\n".join(said)


def tree(sha):
    """{path: (mode, blob)} of a commit, or None where GitHub cuts it short."""
    got = api(f"git/trees/{sha}?recursive=1")
    return None if got["truncated"] else {e["path"]: (e["mode"], e["sha"]) for e in got["tree"] if e["type"] != "tree"}


def named(roots):
    *most, last = [f"`{r}`" for r in roots]
    return ", ".join(most) + " and " + last


@lru_cache
def trusted(login):
    """Not by author_association: on an organisation's repo that says MEMBER of
    anyone in it, whatever they may do here, and hides a private membership."""
    return api(f"collaborators/{login}/permission")["permission"] in TRUSTED


def roots_for(pr):
    return TRUSTED_ROOTS if trusted(pr["user"]["login"]) else ROOTS


def own_text(blob):
    """README.md without the numbers that `decomp.py results` writes into it."""
    return IN_README.sub("", base64.b64decode(api(f"git/blobs/{blob}")["content"]).decode(errors="replace"), count=1)


def needs_review(pr, against):
    """Why PR pr may not merge without the maintainer, or None. against:
    against_base(pr). The head's tree is compared too, not only the list of
    files: that one is of whatever the head is by now, the tree is of the
    commit that would merge."""
    n, roots = pr["number"], roots_for(pr)
    if pr["base"]["ref"] != "main" or pr["base"]["repo"]["full_name"] != REPO:
        return ELSEWHERE
    if not against:
        return UNRELATED
    if SKIP.search(pr["title"]):
        return SILENCED
    files = pages(f"pulls/{n}/files")
    old, new = tree(against["merge_base_commit"]["sha"]), tree(pr["head"]["sha"])
    if len(files) != pr["changed_files"] or len(files) >= 3000 or old is None or new is None:
        return MANY
    changes = {p for p in old.keys() | new.keys() if old.get(p) != new.get(p)}
    # a rename has two paths
    paths = changes | {f["filename"] for f in files} | {f["previous_filename"] for f in files if "previous_filename" in f}
    shown = lambda p: "`" + re.sub(r"[^\w./+-]", "?", p)[:120] + "`"
    named_few = lambda ps: ", ".join(map(shown, ps[:3])) + (" and more" if ps[3:] else "")
    judged_by_check = set(NUMBERS)
    if README in paths and not (README in old and README in new and own_text(old[README][1]) == own_text(new[README][1])):
        judged_by_check.remove(README)
    if out := sorted(p for p in paths if not p.startswith(roots) and p not in judged_by_check):
        if all(p.startswith(TRUSTED_ROOTS) for p in out):
            return NOTES
        return BEYOND.format(roots=named(roots), paths=named_few(out))
    if libraries := sorted(p for p in paths if p.startswith(LIBRARIES)):
        return LIBRARY.format(paths=named_few(libraries))
    if odd := sorted(p for p in changes if p in new and new[p][0] != "100644"):
        return MODES.format(path=shown(odd[0]))
    ref = f"refs/pull/{n}/merge"
    if api(f"actions/caches?ref={ref}")["total_count"]:
        return CACHED.format(ref=ref)
    if why := lost(pr, against):
        return why
    last = {}
    for r in pages(f"pulls/{n}/reviews"):
        if r["user"] and r["state"] in ("APPROVED", "CHANGES_REQUESTED", "DISMISSED") and trusted(r["user"]["login"]):
            last[r["user"]["login"]] = r["state"]
    if objected := [who for who, state in last.items() if state == "CHANGES_REQUESTED"]:
        return OBJECTED.format(who=objected[0])
    return None


def brought_up_to_date(pr):
    """The head commit's short sha if it is Alfred's own merge of main, else None."""
    head = api(f"commits/{pr['head']['sha']}")
    mine = (head.get("author") or {}).get("login") == BOT and len(head["parents"]) == 2
    return head["sha"][:7] if mine else None


def co_authors(pr):
    """The squash commit's message: who else wrote the PR's commits, and the
    models they name. Nothing more of their messages: a [skip ci] in one would
    keep `build` from running on main."""
    lines = {}
    for c in pages(f"pulls/{pr['number']}/commits"):
        by, login = c["commit"]["author"], (c["author"] or {}).get("login")
        said = c["commit"]["message"]
        if login not in (pr["user"]["login"], BOT):
            said += f"\nCo-authored-by: {by['name']} <{by['email']}>"
        for line in TRAILER.findall(said):
            if not SKIP.search(line):
                lines.setdefault(line.lower(), line)
    return "\n".join(lines.values())


def carry_on(pr, run, against):
    """Merge PR pr, which needs no review, or bring its branch up to date, if
    it has come to that. What to say of it (None: it is merged), or "" if it
    has not."""
    n, sha = pr["number"], pr["head"]["sha"]
    if pr["draft"] or pr["mergeable"] is not True or not TITLE.match(pr["title"]) or not run or \
            (run["head_sha"], run["event"], run["status"], run["conclusion"]) != (
                sha, "pull_request", "completed", "success"):
        return ""
    if against["behind_by"]:
        try:
            write(f"pulls/{n}/update-branch", "PUT", expected_head_sha=sha)
        except Refused as e:  # a fork that lets no maintainer push, or main's workflows changed (alfred.yml)
            return STUCK.format(why=e)
        return UPDATING
    try:
        write(f"pulls/{n}/merge", "PUT", sha=sha, merge_method="squash", commit_title=f"{pr['title']} (#{n})",
              commit_message=co_authors(pr))
    except Refused as e:  # main or the branch moved meanwhile: that starts another round
        return HELD.format(why=e)
    return None


def note(n, credited=False, act=False):
    """Compose Alfred's comment on PR n from what the PR is now, and write it
    if it differs from what is there. He stays silent on a pull request that
    needs nothing said: a returning contributor's that merges itself.
    How `build` ended is in it, and a red one is read out on a draft as on any
    other. act: merge the PR, or update its branch, if it is ready for that."""
    pr = settled(n)
    labels = {l["name"] for l in pr["labels"]}
    notes = my_comments(n)
    credited = credited or bool(notes and CREDITED in notes[0]["body"])
    first = "first-time contributor" in labels and pr["user"]["type"] == "User"
    sha = (pr.get("merge_commit_sha") or "")[:7]
    said = [WELCOME.format(who=pr["user"]["login"])] if first else []
    speak = first or bool(notes)
    if pr["merged"]:
        if credited:
            said.append((ON_SITE_FIRST if first else ON_SITE).format(sha=sha) + "\n" + CREDITED)
        else:
            said.append(MERGED.format(sha=sha))
    elif pr["state"] != "open":
        said.append(CLOSED)
    else:
        if not TITLE.match(pr["title"]):
            said.append(BAD_TITLE.format(n=n))
            speak = True
        if pr["mergeable"] is False:
            said.append(CONFLICT)
            speak = True
        run, against = check_run(pr), against_base(pr)
        if pr["draft"]:
            said.append(DRAFT)
        elif why := needs_review(pr, against):
            said.append(REVIEW.format(why=why))
            speak = True
            ask_review(pr)
        else:
            done = carry_on(pr, run, against) if act else ""
            if done is None:
                if not DRY:
                    note(n)  # it is merged: say so
                return
            said.append(AUTO.format(roots=named(roots_for(pr))))
            if done:
                said.append(done)
                speak = True
            elif run and run["conclusion"] == "success" and (late := against["behind_by"]):
                said.append(BEHIND.format(n=late, s="" if late == 1 else "s"))
            elif sha := brought_up_to_date(pr):
                said.append(UPDATED.format(sha=sha))
                speak = True
        if run and run["conclusion"] == "action_required":
            said.append(APPROVAL)
        if shared := overlaps(pr):
            said += shared
            speak = True
        if verdict := judged(pr, run, against):
            said.append(verdict[0])
            speak = speak or verdict[1]
        if report := matching(pr, against):
            said.append(report)
            speak = True
    # his refresh PR says for itself what it is
    if speak and (pr["user"]["login"], pr["head"]["ref"]) != (BOT, BRANCH):
        post(n, notes, said)


def attend(prs):
    """note() each of prs, and act. One that fails keeps none of the others waiting."""
    failed = []
    for p in prs:
        try:
            note(p["number"], act=True)
        except Exception:
            traceback.print_exc()
            failed.append(f"#{p['number']}")
    if failed:
        sys.exit("could not see to " + ", ".join(failed))


def tidy():
    # main moved: what his note says of every open PR (conflicts, how far
    # behind a red one is) may have changed. note() is silent where it has not.
    attend(open_prs())


def checked(sha):
    attend([p for p in open_prs() if p["head"]["sha"] == sha])


def credit(sha):
    """The PRs merged in the last day whose commit the deployed site has. Not
    just sha's own: a deploy overtaken by the next push is cancelled."""
    on_main = {c["sha"] for c in api(f"commits?sha={sha}&per_page=100")}
    since = time.strftime("%Y-%m-%dT%H:%M:%SZ", time.gmtime(time.time() - 86400))
    for i in api("issues?state=closed&sort=updated&direction=desc&per_page=40"):
        if ((i.get("pull_request") or {}).get("merged_at") or "") < since:
            continue
        if i["comments"] or "first-time contributor" in {l["name"] for l in i["labels"]}:
            if api(f"pulls/{i['number']}")["merge_commit_sha"] in on_main:
                note(i["number"], credited=True)


def sh(*cmd, check=True):
    r = subprocess.run(cmd, cwd=ROOT, capture_output=True, text=True)
    if check and r.returncode:
        said = f"{' '.join(cmd)}: {(r.stdout + r.stderr).strip()}"
        sys.exit("alfred: " + said.replace(os.environ.get("GH_TOKEN") or "\0", "***"))
    return r


# each check of the audit, and the line it prints once it has judged src/
JUDGES = ((["tools/decomp-tools/decomp.py", "match"], r"\d+/\d+ bytes matched, \d+ function\(s\) differ"),
          (["make", "-s", "check"], r"\d+ functions match the hashes, \d+ differ"))


def audit():
    """Judge HEAD against the exe and post the verdict on its commit. Only
    verdict lines leave the machine: never the exe's bytes or disassembly.
    A check that could not run (no compiler, say) is no verdict: it stops
    here and nothing is posted."""
    if not Path(os.environ.get("EXE", ROOT / "res/orig/LEGOBatman.exe")).exists():
        sys.exit("alfred: the audit needs the exe (res/orig/LEGOBatman.exe or $EXE)")
    sha = sh("git", "rev-parse", "HEAD").stdout.strip()
    if any(s["context"] == "exe" for s in api(f"commits/{sha}/statuses?per_page=100")):
        print(f"alfred: {sha[:7]} is already audited")
        return
    log, verdict, failed = [], "", ""
    for cmd, judged in JUDGES:
        r = sh(*cmd, check=False)
        lines = (r.stdout + r.stderr).strip().splitlines() or ["(no output)"]
        last = next((l for l in lines if re.match(judged, l)), None)
        if last is None:
            sys.exit(f"alfred: {' '.join(cmd)} judged nothing (exit {r.returncode}), so I post nothing: {lines[-1]}")
        verdict = verdict or last
        if r.returncode:
            failed = failed or last
        log += [f"$ {' '.join(cmd)}  (exit {r.returncode})"]
        log += [l for l in lines if re.match(r"(DIFF|MISS|LINT|DUP|LAYOUT|STALE|WRONG|VTABLE|GAP)\b", l)][:40] + [last]
    ok, verdict = not failed, failed or verdict
    log = "\n".join(log)
    print(log)
    sha7 = sha[:7]
    opened = [i for i in api("issues?state=open&labels=audit&per_page=20") if i["user"]["login"] == BOT]
    if ok:
        for i in opened:
            write(f"issues/{i['number']}/comments", "POST", body=AUDIT_FIXED.format(sha=sha7, verdict=verdict))
            write(f"issues/{i['number']}", "PATCH", state="closed", state_reason="completed")
        refresh(sha, verdict)
    elif opened:
        write(f"issues/{opened[0]['number']}/comments", "POST", body=AUDIT_AGAIN.format(sha=sha7, log=log))
    else:
        write("issues", "POST", title=AUDIT_TITLE, body=AUDIT_BODY.format(sha=sha7, log=log),
              labels=["audit"], assignees=[MAINTAINER])
    # last: the rest should not wait on it
    try:
        write(f"statuses/{sha}", "POST", context="exe", state="success" if ok else "failure",
              description=(EXE_OK if ok else EXE_BAD).format(verdict=verdict)[:140])
    except Refused as e:
        sys.exit(f"alfred: the status `exe` was refused; the App needs Commit statuses read/write. {e}")
    sys.exit(0 if ok else 1)


def refresh(sha, verdict):
    """make refresh; what it changed in tracked files becomes Alfred's one
    open PR from BRANCH. He cannot merge it: it touches tools/."""
    sh("make", "-s", "refresh")
    stat = sh("git", "diff", "--stat", "HEAD").stdout.rstrip()
    prs = api(f"pulls?state=open&head={REPO.split('/')[0]}:{BRANCH}")
    if not stat:
        for p in prs:
            write(f"issues/{p['number']}/comments", "POST", body=REFRESH_STALE)
            write(f"pulls/{p['number']}", "PATCH", state="closed")
        return
    print(stat)
    files = [Path(p).name for p in sh("git", "diff", "--name-only", "HEAD").stdout.splitlines()]
    title = REFRESH_TITLE.format(files=", ".join(files[:3]) + (f" and {len(files) - 3} more" if files[3:] else ""))
    if DRY:
        return
    uid = api("/users/" + BOT.replace("[", "%5B").replace("]", "%5D"))["id"]
    sh("git", "checkout", "-q", "-B", BRANCH)
    sh("git", "add", "-u")
    sh("git", "-c", f"user.name={BOT}", "-c", f"user.email={uid}+{BOT}@users.noreply.github.com",
       "-c", "commit.gpgsign=false", "commit", "-q", "-m",
       f"{title}\n\nmake refresh at {sha[:7]}, where res/orig/ has the exe.")
    sh("git", "push", "-q", "--force", f"https://x-access-token:{os.environ['GH_TOKEN']}@github.com/{REPO}.git",
       f"HEAD:refs/heads/{BRANCH}")
    body = REFRESH_BODY.format(sha=sha[:7], verdict=verdict, stat=stat)
    if prs:
        write(f"pulls/{prs[0]['number']}", "PATCH", title=title, body=body)
    else:
        write("pulls", "POST", title=title, head=BRANCH, base="main", body=body)


def main(argv):
    global DRY
    DRY = "--dry" in argv
    argv = [a for a in argv if a != "--dry"]
    if not argv or argv[0] not in ("note", "tidy", "credit", "checked", "audit", "token") or \
            len(argv) != 1 + (argv[0] in ("note", "credit", "checked")):
        sys.exit(__doc__)
    if not os.environ.get("GH_TOKEN"):
        os.environ["GH_TOKEN"] = token()
    if argv[0] == "token":
        print(os.environ["GH_TOKEN"])
    elif argv[0] == "note":
        note(int(argv[1]))
    elif argv[0] in ("credit", "checked"):
        {"credit": credit, "checked": checked}[argv[0]](argv[1])
    else:
        {"tidy": tidy, "audit": audit}[argv[0]]()


if __name__ == "__main__":
    main(sys.argv[1:])
