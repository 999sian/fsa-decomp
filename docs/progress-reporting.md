# Updating the progress tracker

The [snapshot](target-progress.json) records each target independently. Keep the four target IDs and update only the rows with new measurements. Each count pair is matched, then total. Record the measurement date and reset verification to `unknown` when changing measurements. Set `verification` to `verified` only for a confirmed retail checksum on the same revision, or `failed` for a mismatch.

For incomplete comparisons set `partial` to true and record the unmeasured code bytes and functions. Keep those counts in the denominator. The December 15 regional comparisons omitted one file, `SLR1_8014FD5C.cpp`, following a duplicate constructor error.

Run `python3 tools/target_dashboard.py` to preview the README and four version pages. GitHub Actions refreshes those views when the snapshot changes on main. The workflow only renders submitted data. It does not run a build or upload local results. The US category breakdown has its own measurement date.

A target reaches completion only when both exact counts equal their totals, the comparison is complete and verification is recorded. All four must qualify independently.
