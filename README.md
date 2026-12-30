# Course Catalog & Prerequisite Explorer

Load a course list, look up a course, and see which earlier courses it depends on. This **C++17 command-line project** maintains the vector-based implementation from Phillip Hogan's undergraduate **CS300 — Data Structures and Algorithms** work at Southern New Hampshire University.

The maintained edition repairs the loader and menu, makes reloads safe, validates prerequisite relationships, and distinguishes a course's direct requirements from its full prerequisite chain. The original reports, pseudocode, Visual Studio files and source remain preserved.

## Build and run

Requirements: a C++17 compiler, CMake 3.20 or later, and Python 3 for verification.

```bash
cmake -S . -B build -DCMAKE_BUILD_TYPE=Release
cmake --build build --config Release
ctest --test-dir build -C Release --output-on-failure
```

From the repository root on Linux/WSL:

```bash
./build/course-catalog --list
./build/course-catalog --course CSCI300
./build/course-catalog --prerequisites CSCI400
./build/course-catalog
```

With Visual Studio's CMake generator, use `build\Release\course-catalog.exe` on Windows. Running without arguments opens the interactive menu. `--help` lists the noninteractive commands; invalid arguments or input files return a nonzero status.

## What the result means

The sample contains **eight courses**. `CSCI400` directly requires `CSCI301` and `CSCI350`. Following both chains reveals **seven unique prerequisite courses**. A shared prerequisite is counted once; repeated queries do not accumulate a running total.

See the actual [catalog output](docs/examples/catalog.txt) and [prerequisite output](docs/examples/prerequisites.txt). These text captures come from the maintained executable. They are not historical course-run results.

## Supply a catalog

```bash
./build/course-catalog --file "path/to/courses.csv" --list
```

Each nonblank line contains `code,title,optional prerequisite codes`. There is no header. Fields are trimmed; quoted titles may contain commas and escaped double quotes. Multiline quoted fields are not supported. Codes are case-insensitive ASCII identifiers beginning with a letter. A missing prerequisite, duplicate course or prerequisite, or cyclic dependency rejects the entire load. A failed reload leaves the previous catalog unchanged; a successful reload replaces it.

The supplied [`data/Curriculum.csv`](data/Curriculum.csv) is the original eight-course sample, copied without changing its bytes. Limits are 10,000 courses, 10 MiB of text, 65,536 characters per line, and 128 direct prerequisites per course.

## Structure and verification

| Path | Purpose |
|---|---|
| `include/catalog.hpp`, `src/catalog.cpp` | CSV loading, sorted vector, binary search and graph validation |
| `src/main.cpp` | Interactive and scriptable command-line interface |
| `tests/` | Parser/graph regressions and six end-to-end CLI scenarios |
| `archive/coursework/` | All 11 original files, including four DOCX planning/evaluation documents |

```bash
python3 scripts/audit_originals.py
```

[Audit findings](docs/AUDIT_FINDINGS.md) · [Algorithm choices](docs/ALGORITHMS.md) · [Validation](docs/VALIDATION.md) · [Class-to-maintained changes](docs/CLASS_TO_MAINTAINED_CHANGES.md)

The original documents discuss vectors, hash tables and binary trees. The executable implements a **sorted vector**, not three interchangeable data structures or a performance benchmark. It does not create a term-by-term schedule or certify a real university degree plan.

Verified on Linux and Windows: [passing GitHub Actions run](https://github.com/TheTechGuy-PH4/CS300/actions/runs/52804835499).
