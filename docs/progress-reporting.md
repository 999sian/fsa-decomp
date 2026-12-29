# Updating the progress tracker

## GameCube executables

The [GameCube snapshot](target-progress.json) records each target independently. Keep the four target IDs and update only the rows with new measurements. Each count pair is matched, then total. Record the measurement date and reset verification to `unknown` when changing measurements. Set `verification` to `verified` only for a confirmed retail checksum on the same revision, or `failed` for a mismatch.

For incomplete comparisons set `partial` to true and record the unmeasured code bytes and functions. Keep those counts in the denominator. The December 15 regional comparisons omitted one file, `SLR1_8014FD5C.cpp`, following a duplicate constructor error.

A target reaches completion only when both exact counts equal their totals, the comparison is complete and verification is recorded. All four must qualify independently.

## GBA clients

Update [Four Swords Adventures](../gba/fsa/progress.json) for the three regions or [Navi Trackers](../gba/navi-trackers/progress.json) for the 19 variants. Record `date` as `YYYY-MM-DD`, `functions` as `[matched, total]` and `set_aside` as a separate count. Count FSA regions separately. Navi shares a function only when its address, instruction mode and bytes agree. Exclude set-aside functions from `total` before reporting it; the dashboard divides `matched` by `total` directly.

For each match, add `src/<name>.c`, its address and byte length in `matches`, and any external references in `symbols.s`. For Navi, list every applicable variant. Update the count and run the checks in the project README before publishing.

A match means the compiler reproduced one C function's original bytes. It does not verify a linked client or contribute to GameCube completion.

## Refreshing the dashboard

Run `python3 tools/target_dashboard.py` to refresh the README and four GameCube version pages. GitHub Actions refreshes those views when any snapshot changes on `main`. The workflow only renders submitted data. It does not run a build or upload local results. The US category breakdown has its own measurement date.
