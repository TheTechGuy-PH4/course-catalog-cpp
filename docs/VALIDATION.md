# Validation evidence

The maintained implementation is checked locally where the editing environment permits it and by the repository's GitHub Actions workflow. Final workflow IDs, exact tested commits and outcomes are recorded after the remote checks finish.

Preservation verification compares all archived byte counts and SHA-256 hashes against `original-artifacts-manifest.json`. Historical build products are not used as maintained runtime artifacts.

## Local result — 2026-12-30

Local verification: GCC 14.2.0 Release build passed with warnings treated as errors. Both CTest entries passed: a parser/graph library regression suite and six Python end-to-end CLI scenarios. The original-file audit passed for all 11 artifacts. The catalog and prerequisite sample outputs were captured from this executable.

## Completed remote validation

[GitHub Actions run 52804835499](https://github.com/TheTechGuy-PH4/CS300/actions/runs/52804835499) passed on both Linux and Windows against maintained commit `2428502fd6b93e6f81e555cbe80d6b13b1e053e9`. Original byte preservation, build and behavioral checks passed on both platforms.

Each platform passed both CTest entries: the C++ library regression suite and six Python CLI scenarios. Tests remain active in Release builds; the C++ check helper does not depend on disabled `assert` statements.

The initial Windows inventory comparison failed because native path separators differed from the manifest. The script was corrected to use POSIX-form paths; no archived file bytes were changed. Follow-up documentation-only commits retain the validated application source.
