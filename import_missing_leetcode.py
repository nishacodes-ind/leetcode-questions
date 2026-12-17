#!/usr/bin/env python3
"""
Import only the MISSING solved LeetCode problems into an existing LeetHub-style repo.

It never edits or deletes anything that already exists: it reads the list of solved
problems from LeetCode, reads the folder names already in the repo, and writes files
only for problems that have no folder yet. One commit, through the Git Data API.

Environment variables
  LEETCODE_SESSION     value of the LEETCODE_SESSION cookie from a logged-in leetcode.com tab
  LEETCODE_CSRF_TOKEN  value of the csrftoken cookie from the same tab
  GITHUB_TOKEN         a token with contents:write on the repo (GitHub Actions supplies one)
  REPO                 owner/name, e.g. nishacodes-ind/leetcode-questions
  LEETCODE_USERNAME    optional, used only for a sanity check against the public profile
  BRANCH               optional, defaults to the repo default branch
  DRY_RUN              "true" (default) prints the plan and writes nothing; "false" commits
  MAX_PROBLEMS         optional cap on how many missing problems to import this run

Stdlib only. Python 3.8+.
"""

import json
import os
import re
import sys
import time
import urllib.error
import urllib.request

LEETCODE_GRAPHQL = "https://leetcode.com/graphql"
GITHUB_API = "https://api.github.com"

SESSION = os.environ.get("LEETCODE_SESSION", "").strip()
CSRF = os.environ.get("LEETCODE_CSRF_TOKEN", "").strip()
TOKEN = os.environ.get("GITHUB_TOKEN", "").strip()
REPO = os.environ.get("REPO", "").strip()
BRANCH = os.environ.get("BRANCH", "").strip()
USERNAME = os.environ.get("LEETCODE_USERNAME", "").strip()
DRY_RUN = os.environ.get("DRY_RUN", "true").strip().lower() not in ("false", "0", "no", "off")
MAX_PROBLEMS = int(os.environ.get("MAX_PROBLEMS", "0") or 0)
IGNORED_TOP_LEVEL = {"Topics", ".github", ".git"}

EXT_BY_LANG = {
    "cpp": "cpp", "c": "c", "csharp": "cs", "java": "java",
    "python": "py", "python3": "py", "pythondata": "py", "pandas": "py",
    "javascript": "js", "typescript": "ts", "golang": "go", "rust": "rs",
    "kotlin": "kt", "swift": "swift", "ruby": "rb", "scala": "scala",
    "php": "php", "dart": "dart", "racket": "rkt", "erlang": "erl",
    "elixir": "ex", "mysql": "sql", "mssql": "sql", "oraclesql": "sql",
    "postgresql": "sql", "bash": "sh",
}

SOLVED_QUERY = """
query problemsetQuestionList($categorySlug: String, $limit: Int, $skip: Int, $filters: QuestionListFilterInput) {
  problemsetQuestionList: questionList(categorySlug: $categorySlug, limit: $limit, skip: $skip, filters: $filters) {
    total: totalNum
    questions: data {
      questionFrontendId
      title
      titleSlug
      difficulty
    }
  }
}
"""

PROFILE_QUERY = """
query userProfile($username: String!) {
  matchedUser(username: $username) {
    username
    submitStatsGlobal {
      acSubmissionNum { difficulty count }
    }
  }
}
"""

SUBMISSIONS_QUERY = """
query Submissions($offset: Int!, $limit: Int!, $lastKey: String, $questionSlug: String) {
  submissionList(offset: $offset, limit: $limit, lastKey: $lastKey, questionSlug: $questionSlug) {
    lastKey
    hasNext
    submissions { id title titleSlug statusDisplay lang timestamp }
  }
}
"""

DETAILS_QUERY = """
query submissionDetails($submissionId: Int!) {
  submissionDetails(submissionId: $submissionId) {
    code
    timestamp
    statusCode
    lang { name verboseName }
    question {
      questionFrontendId
      title
      titleSlug
      content
      difficulty
    }
  }
}
"""


def die(msg):
    print("ERROR: " + msg, file=sys.stderr)
    sys.exit(1)


def request_json(url, payload=None, headers=None, tries=4, label="", method=None):
    """JSON request with backoff on 429/403/5xx."""
    body = json.dumps(payload).encode("utf-8") if payload is not None else None
    verb = method or ("POST" if body else "GET")
    last = None
    for attempt in range(1, tries + 1):
        req = urllib.request.Request(url, data=body, method=verb)
        for key, value in (headers or {}).items():
            req.add_header(key, value)
        if body:
            req.add_header("Content-Type", "application/json")
        try:
            with urllib.request.urlopen(req, timeout=60) as resp:
                return json.loads(resp.read().decode("utf-8") or "{}")
        except urllib.error.HTTPError as exc:
            detail = exc.read().decode("utf-8", "replace")[:300]
            last = "HTTP %s on %s: %s" % (exc.code, label, detail)
            if exc.code in (403, 429, 500, 502, 503) and attempt < tries:
                wait = 5 * attempt
                print("   %s - retrying in %ss" % (last, wait))
                time.sleep(wait)
                continue
            raise SystemExit(last)
        except urllib.error.URLError as exc:
            last = "network error on %s: %s" % (label, exc)
            if attempt < tries:
                time.sleep(5 * attempt)
                continue
            raise SystemExit(last)
    raise SystemExit(last or "request failed")


def leetcode_graphql(query, variables, operation, tries=4):
    headers = {
        "Accept": "application/json",
        "Origin": "https://leetcode.com",
        "Referer": "https://leetcode.com/problemset/",
        "User-Agent": "Mozilla/5.0 (Windows NT 10.0; Win64; x64) leetcode-missing-import",
        "Cookie": "LEETCODE_SESSION=%s; csrftoken=%s" % (SESSION, CSRF),
        "x-csrftoken": CSRF,
    }
    data = request_json(
        LEETCODE_GRAPHQL,
        {"query": query, "variables": variables, "operationName": operation},
        headers,
        tries=tries,
        label=operation,
    )
    if data.get("errors"):
        raise SystemExit("LeetCode error on %s: %s" % (operation, data["errors"][0].get("message")))
    return data.get("data") or {}


def github(path, payload=None, method=None):
    headers = {
        "Accept": "application/vnd.github+json",
        "X-GitHub-Api-Version": "2022-11-28",
        "User-Agent": "leetcode-missing-import",
    }
    if TOKEN:
        headers["Authorization"] = "Bearer " + TOKEN
    return request_json(GITHUB_API + path, payload, headers, label="github " + path, method=method)


def fetch_solved_with_filter():
    """Solved list straight from LeetCode's problem-list query (status AC)."""
    rows = []
    skip = 0
    total = None
    while True:
        data = leetcode_graphql(
            SOLVED_QUERY,
            {"categorySlug": "", "skip": skip, "limit": 100, "filters": {"status": "AC"}},
            "problemsetQuestionList",
        )
        page = data.get("problemsetQuestionList") or {}
        batch = page.get("questions") or []
        if total is None:
            total = int(page.get("total") or 0)
        rows.extend(batch)
        skip += len(batch)
        if not batch or skip >= total:
            break
        time.sleep(0.4)
    return rows, (total or 0)


def fetch_accepted_slugs_from_submissions():
    """Fallback: page through every submission and keep the accepted ones."""
    slugs = []
    seen = set()
    offset = 0
    last_key = None
    while True:
        data = leetcode_graphql(
            SUBMISSIONS_QUERY,
            {"offset": offset, "limit": 20, "lastKey": last_key, "questionSlug": None},
            "Submissions",
        )
        page = data.get("submissionList") or {}
        batch = page.get("submissions") or []
        for row in batch:
            if row.get("statusDisplay") == "Accepted":
                slug = (row.get("titleSlug") or "").strip()
                if slug and slug not in seen:
                    seen.add(slug)
                    slugs.append(slug)
        if not page.get("hasNext") or not batch:
            break
        last_key = page.get("lastKey")
        offset += len(batch)
        time.sleep(0.4)
    return slugs


def public_solved_count():
    if not USERNAME:
        return None
    data = leetcode_graphql(PROFILE_QUERY, {"username": USERNAME}, "userProfile")
    stats = ((data.get("matchedUser") or {}).get("submitStatsGlobal") or {}).get("acSubmissionNum") or []
    for row in stats:
        if row.get("difficulty") == "All":
            return int(row.get("count") or 0)
    return None


def repo_folders():
    """Slug names of the problem folders already in the repo (top level or one level deep)."""
    info = github("/repos/%s" % REPO)
    branch = BRANCH or info.get("default_branch") or "main"
    tree = github("/repos/%s/git/trees/%s?recursive=1" % (REPO, branch))
    names = set()
    for entry in tree.get("tree") or []:
        if entry.get("type") != "tree":
            continue
        path = entry["path"]
        if path.split("/")[0] in IGNORED_TOP_LEVEL:
            continue
        name = path.split("/")[-1].strip().lower()
        names.add(name)
        names.add(re.sub(r"^\d+-", "", name))
    return names, branch


def latest_accepted_submission(slug):
    data = leetcode_graphql(
        SUBMISSIONS_QUERY,
        {"offset": 0, "limit": 20, "lastKey": None, "questionSlug": slug},
        "Submissions",
    )
    for row in ((data.get("submissionList") or {}).get("submissions")) or []:
        if row.get("statusDisplay") == "Accepted":
            return row
    return None


def submission_details(submission_id):
    data = leetcode_graphql(DETAILS_QUERY, {"submissionId": int(submission_id)}, "submissionDetails")
    return data.get("submissionDetails")


def readme_for(slug, frontend_id, title, difficulty, content):
    return '<h2><a href="https://leetcode.com/problems/%s/">%s. %s</a></h2><h3>%s</h3><hr>%s' % (
        slug, frontend_id, title, difficulty,
        content or "<p>(problem statement could not be fetched)</p>",
    )


def main():
    for name, value in (("LEETCODE_SESSION", SESSION), ("LEETCODE_CSRF_TOKEN", CSRF), ("REPO", REPO)):
        if not value:
            die("%s is not set" % name)
    if not TOKEN and not DRY_RUN:
        die("GITHUB_TOKEN is not set")

    print("Repo: %s" % REPO)
    print("Mode: %s" % ("DRY RUN (nothing will be written)" if DRY_RUN else "WRITE"))

    print("\n1/4 Reading the solved list from LeetCode...")
    solved, total = fetch_solved_with_filter()
    slugs = []
    seen = set()
    for row in solved:
        slug = (row.get("titleSlug") or "").strip()
        if slug and slug not in seen:
            seen.add(slug)
            slugs.append(slug)
    print("   problem-list query returned %d solved problems (LeetCode reports %d)" % (len(slugs), total))

    expected = public_solved_count()
    if expected is not None:
        print("   public profile says %d solved" % expected)

    if expected and len(slugs) < expected:
        print("   falling back to paging through submissions...")
        for slug in fetch_accepted_slugs_from_submissions():
            if slug not in seen:
                seen.add(slug)
                slugs.append(slug)
        print("   combined list: %d solved problems" % len(slugs))

    if not slugs:
        die("no solved problems returned - the LEETCODE_SESSION cookie is probably expired")

    print("\n2/4 Reading folders already in the repo...")
    have, branch = repo_folders()
    print("   branch: %s" % branch)

    missing = [s for s in slugs if s.lower() not in have]
    print("   solved: %d   already in repo: %d   missing: %d" % (len(slugs), len(slugs) - len(missing), len(missing)))
    for slug in missing[:25]:
        print("     + %s" % slug)
    if len(missing) > 25:
        print("     ... and %d more" % (len(missing) - 25))

    if not missing:
        print("\nNothing to import. Done.")
        return

    if MAX_PROBLEMS:
        missing = missing[:MAX_PROBLEMS]
        print("   capped to %d this run (MAX_PROBLEMS)" % len(missing))

    if DRY_RUN:
        print("\nDry run: stopping before fetching code or writing anything.")
        print("Set DRY_RUN=false to import these %d problems in one commit." % len(missing))
        return

    print("\n3/4 Fetching the accepted solution for each missing problem...")
    entries = []
    failures = []
    for index, slug in enumerate(missing, 1):
        try:
            submission = latest_accepted_submission(slug)
            if not submission:
                failures.append((slug, "no accepted submission returned"))
                print("   %d/%d %s - SKIP (no accepted submission)" % (index, len(missing), slug))
                continue
            details = submission_details(submission["id"])
            if not details or not details.get("code"):
                failures.append((slug, "submission details had no code"))
                print("   %d/%d %s - SKIP (no code)" % (index, len(missing), slug))
                continue
            question = details.get("question") or {}
            frontend_id = str(question.get("questionFrontendId") or "").strip()
            if not frontend_id:
                failures.append((slug, "no question id in submission details"))
                print("   %d/%d %s - SKIP (no question id)" % (index, len(missing), slug))
                continue
            lang = ((details.get("lang") or {}).get("name") or "").strip().lower()
            ext = EXT_BY_LANG.get(lang, lang or "txt")
            folder = "%s-%s" % (frontend_id.zfill(4), slug)
            entries.append({
                "path": "%s/README.md" % folder,
                "content": readme_for(slug, frontend_id, question.get("title") or slug,
                                      question.get("difficulty") or "", question.get("content")),
            })
            entries.append({
                "path": "%s/%s.%s" % (folder, folder, ext),
                "content": details["code"].rstrip() + "\n",
            })
            print("   %d/%d %s - ok (%s)" % (index, len(missing), slug, ext))
            time.sleep(0.6)
        except SystemExit as exc:
            failures.append((slug, str(exc)))
            print("   %d/%d %s - SKIP (%s)" % (index, len(missing), slug, exc))

    if not entries:
        die("nothing was fetched, so nothing was committed")
    if failures:
        print("\n   %d problem(s) could not be fetched and were left out:" % len(failures))
        for slug, why in failures:
            print("     - %s: %s" % (slug, why))

    print("\n4/4 Writing %d files for %d problems in one commit..." % (len(entries), len(entries) // 2))
    head = github("/repos/%s/git/ref/heads/%s" % (REPO, branch))
    base_sha = head["object"]["sha"]
    base_commit = github("/repos/%s/git/commits/%s" % (REPO, base_sha))
    tree = github("/repos/%s/git/trees" % REPO, {
        "base_tree": base_commit["tree"]["sha"],
        "tree": [{"path": e["path"], "mode": "100644", "type": "blob", "content": e["content"]} for e in entries],
    })
    commit = github("/repos/%s/git/commits" % REPO, {
        "message": "Import %d missing LeetCode solutions" % (len(entries) // 2),
        "tree": tree["sha"],
        "parents": [base_sha],
    })
    github("/repos/%s/git/refs/heads/%s" % (REPO, branch),
           {"sha": commit["sha"], "force": False}, method="PATCH")
    print("   committed %s" % commit["sha"])
    print("   https://github.com/%s/commit/%s" % (REPO, commit["sha"]))


if __name__ == "__main__":
    main()
