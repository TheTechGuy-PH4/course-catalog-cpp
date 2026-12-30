# Validation evidence

The maintained implementation is checked locally where the editing environment permits it and by the repository's GitHub Actions workflow. Final workflow IDs, exact tested commits and outcomes are recorded after the remote checks finish.

Preservation verification compares all archived byte counts and SHA-256 hashes against `original-artifacts-manifest.json`. Historical build products are not used as maintained runtime artifacts.

## Local result — 2026-12-30

Local verification: GCC 14.2.0 Release build passed with warnings treated as errors. Both CTest entries passed: a parser/graph library regression suite and six Python end-to-end CLI scenarios. The original-file audit passed for all 11 artifacts. The catalog and prerequisite sample outputs were captured from this executable.
