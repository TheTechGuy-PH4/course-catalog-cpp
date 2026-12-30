# Audit findings

| Original issue | Project consequence | Maintained correction |
|---|---|---|
| Uninitialized menu choice before the loop | Startup behavior was undefined | Line-based initialized control flow; EOF exits cleanly |
| `while (!eof())` with a reused course object | Extra/stale records and fragile parsing | Successful-line reads into a fresh candidate catalog |
| Shared open file and append-only reload | Repeated loading could duplicate data or reuse a failed stream | A new stream and atomic replacement on each load |
| Handwritten comma counting and erase loops | Malformed input could fail unpredictably or stop making progress | Bounded CSV parser with explicit diagnostics and quoted-field support |
| Not-found message tied to the final iteration | A found course could still print an error | One binary-search result controls the outcome |
| Prerequisite sum retained between queries | Repeated queries could inflate counts | Per-query direct list and unique transitive traversal |
| No reference or cycle validation | Invalid prerequisite chains looked usable | Missing-reference, duplicate and cycle checks before accepting a catalog |
| Historical complexity explanations conflated structures | The README could overstate what was implemented | Explicit sorted-vector implementation and separate planning documents |

The preserved DOCX files remain unchanged. Their discussions of hash tables and trees are planning material, not evidence that those implementations were executed or benchmarked. The maintained sample and terminal captures are separately identified.
