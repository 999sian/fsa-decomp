"""Render the four snapshot views. Does not run builds or infer verification."""
import json
from datetime import date
from pathlib import Path

ROOT = Path(__file__).resolve().parents[1]
IDS = ("G4SE01", "G4SJ01", "G4SP01", "G4SJ01_NT")
STATUS = {"unknown": "Unverified", "failed": "Failed", "verified": "Verified"}


def measure(pair, partial):
    done, total = pair
    if type(done) is not int or type(total) is not int or not 0 <= done <= total or total <= 0:
        raise ValueError("Invalid match counts")
    percent = f"{done / total:.2%}"
    if done < total and percent == "100.00%":
        percent = ">99.99%" if not partial else "99.99%"
    return ("≥" if partial else "") + percent, ("≤" if partial else "") + f"{total-done:,}"


def render(root=ROOT):
    docs = root / "docs"
    data = json.loads((docs / "target-progress.json").read_text())
    if sorted(r["id"] for r in data) != sorted(IDS):
        raise ValueError("Expected each of the four target IDs exactly once")
    rows = []
    pages = {}
    count = 0
    for r in data:
        v, partial = r["id"], r["partial"]
        if type(partial) is not bool:
            raise ValueError("Missing comparison status")
        day = date.fromisoformat(r["date"])
        status = "Partial" if partial else STATUS[r["verification"]]
        code, left = measure(r["code"], partial)
        funcs, pending = measure(r["functions"], partial)
        complete = status == "Verified" and left == pending == "0"
        count += int(complete)
        if complete:
            status = "Complete"
        rows.append(f"| [{r['name']}](docs/versions/{v}.md) | **{code}** | {funcs} | {left} | {pending} | {status} | {day} |")
        path = docs / "versions" / (v + ".md")
        old = path.read_text()
        head = old.split("\n\n", 2)[:2]
        body = [*head, f"**{day}** · `{r['executable']}` · [Target configuration](../../config/{v}/)",
                f"**Goal: 100%** · Build verification: {status}",
                "| Metric | Matched | Remaining |\n| --- | --- | ---: |"]
        for k, label, pct, rest in (("code", "Code bytes", code, left), ("functions", "Functions", funcs, pending)):
            a, b = r[k]
            body[-1] += f"\n| {label} | **{pct}** ({a:,} / {b:,}) | {rest} |"
        if partial:
            extra = r.get("unmeasured", {})
            body.append(f"Lower bound. The comparison did not cover {extra['code']:,} bytes and {extra['functions']:,} functions. They count toward the totals.")
        if r.get("local_revision"):
            body.append(f"Local report revision `{r['local_revision']}`.")
        if v == IDS[0]:
            body.append("[US category breakdown](../../README.md#usa-breakdown-g4se01)")
        if v == IDS[-1]:
            body.append("Navi Trackers uses a separate executable on the Japanese disc.")
        body.append("Retail executable SHA-1:" + old.split("Retail executable SHA-1:", 1)[1])
        pages[path] = "\n\n".join(body)
    path = root / "README.md"
    old = path.read_text()
    start, end = "<!-- TARGETS_START -->", "<!-- TARGETS_END -->"
    summary = [start, f"**{count} of 4 targets complete.** Each target needs 100% of code bytes and functions matched, a full comparison and a verified retail build.", "",
               "| Release | Code | Functions | Bytes left | Functions left | Build | Snapshot |",
               "| --- | ---: | ---: | ---: | ---: | --- | --- |", *rows, "",
               "≥ marks a lower bound and ≤ an upper bound. Partial comparisons include unmeasured functions in the totals. Unverified means the snapshot has no recorded build verification.", end]
    if old.count(start) != 1 or old.count(end) != 1:
        raise ValueError("Missing dashboard markers")
    pages[path] = old.split(start)[0] + "\n".join(summary) + old.split(end)[1]
    for path, text in pages.items():
        path.write_text(text)


if __name__ == "__main__":
    render()
