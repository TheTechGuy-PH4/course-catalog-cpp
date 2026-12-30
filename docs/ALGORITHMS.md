# Data structures and behavior

The catalog owns a vector of courses sorted by normalized code. Binary search locates one course. Loading first builds a temporary index and validates all prerequisite edges, then swaps in the new sorted vector. The prior catalog survives any parsing or graph error.

Cycle detection uses an iterative queue and dependency counts rather than recursive calls. Transitive prerequisite collection uses an explicit work list and a set, so shared prerequisite paths do not inflate the total.

For V courses, E prerequisite edges and B input characters:

| Operation | Cost and interpretation |
|---|---|
| Parse and validate a load | O(B + (V + E) log V), including ordered index lookups and sorting |
| Find a course | O(log V) binary search, excluding bounded identifier normalization |
| Print all records | O(V + E) plus output characters |
| Collect one prerequisite chain | O((Vᵣ + Eᵣ) log V), where only reachable courses/edges are traversed |

These are implementation-based asymptotic bounds, not timing measurements. Direct prerequisites are the requirements written on one course row. All unique prerequisites also include the earlier requirements of those courses. No ordering of semesters, workload balancing or completion-date prediction is produced.
