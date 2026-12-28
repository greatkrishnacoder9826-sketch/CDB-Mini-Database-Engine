# CDB — 5-Day Build & Learning Log

This document tracks the complete 5-day engineering roadmap, architecture decisions, and C programming concepts applied while building **CDB (Mini Database Engine)** from scratch.

---

## Architecture Overview

```text
[ User Input (CLI) ]
         │
         ▼
[ REPL & Parser (main.c / parser.c) ]
         │  (Validates syntax & extracts tokens)
         ▼
[ In-Memory Table (storage.c) ]
         │  (Dynamic array of Row structs via malloc/realloc)
         ▼
[ Binary Persistence (data/mydb.cdb) ]
            (Direct struct serialization via fwrite/fread)
```

### Core Data Structures (`include/cdb.h`)
- **`Row`**: Fixed-size struct containing `id` (`int`), `name` (`char[32]`), `email` (`char[64]`), and `is_deleted` (`int`).
- **`Table`**: Holds a dynamic pointer `Row *rows`, current `count`, and allocated `capacity`.

---

## 5-Day Execution Roadmap

### Day 1: Project Setup & CLI REPL
**Goal:** Build an interactive terminal loop that reads and parses user commands cleanly.

- [ ] Initialize folder structure (`src/`, `include/`, `data/`) and Git repository.
- [ ] Implement infinite REPL loop (`cdb > `) using `fgets()` (avoiding `scanf` whitespace bugs).
- [ ] Strip trailing newline (`\n`) from input buffer.
- [ ] Parse meta-commands (`.exit`, `.help`) using `strcmp()`.
- [ ] Parse `INSERT <id> <name> <email>` using `sscanf()` and echo extracted values.
- [ ] Compile and test on Windows 11 PowerShell (`gcc src/main.c -o cdb.exe`).

**Key Concepts:** `fgets`, `strcspn`, `strcmp`, `sscanf`, `while(1)`.

---

### Day 2: Data Model & In-Memory Storage
**Goal:** Store and retrieve records dynamically in RAM without fixed limits.

- [ ] Define `Row` and `Table` structs in `include/cdb.h`.
- [ ] Write `init_table()` to allocate initial capacity (10 rows) using `malloc()`.
- [ ] Implement auto-resizing in `insert_row()` using `realloc()` when `count == capacity`.
- [ ] Add duplicate ID validation before inserting a new row.
- [ ] Implement `select_all()` to loop through and print active rows (`is_deleted == 0`).
- [ ] Test by inserting 15+ rows to verify `realloc()` triggers without crashing.

**Key Concepts:** `struct`, pointers, `malloc`, `realloc`, dynamic arrays.

---

### Day 3: Binary File Persistence
**Goal:** Make data survive program restarts using a custom `.cdb` binary file.

- [ ] Implement `save_table()` using `fopen("data/mydb.cdb", "wb")`.
- [ ] Write `table->count` first, followed by the `table->rows` array using `fwrite()`.
- [ ] Implement `load_table()` using `fopen("data/mydb.cdb", "rb")` at startup.
- [ ] Handle first-run case gracefully when `mydb.cdb` does not exist yet.
- [ ] Trigger auto-save after mutations and on `.exit`.
- [ ] Test: Insert rows → `.exit` → Relaunch `cdb.exe` → Run `SELECT` and verify data loads.

**Key Concepts:** Binary File I/O (`"rb"`, `"wb"`), `fwrite`, `fread`, `fclose`.

---

### Day 4: Full CRUD Operations & Edge Cases
**Goal:** Support searching, updating, deleting, and storage compaction.

- [ ] Write `find_row_by_id()` using linear search (returns index or `-1`).
- [ ] Implement `SELECT WHERE id = <id>`.
- [ ] Implement `UPDATE <id> <new_name> <new_email>` using safe string copying (`strncpy`).
- [ ] Implement `DELETE <id>` using soft-delete (`is_deleted = 1`).
- [ ] Implement `.compact` to permanently strip deleted rows and rewrite a smaller `.cdb` file.
- [ ] Handle edge cases: invalid syntax, negative IDs, buffer overflow on long names/emails.

**Key Concepts:** Linear search, soft-delete flags, `strncpy`, defensive input validation.

---

### Day 5: Modularization, CLI Polish & Release
**Goal:** Refactor into clean multi-file C architecture and make the repo portfolio-ready.

- [ ] Split code into `main.c`, `parser.c`, `storage.c`, and `include/cdb.h`.
- [ ] Upgrade `SELECT` output to a formatted ASCII table using `printf` width specifiers (`%-5d | %-15s`).
- [ ] Add `.stats` command showing active rows, deleted rows, and `.cdb` file size in bytes.
- [ ] Write `free_table()` to release all heap memory (`free()`) before exit.
- [ ] Finalize `README.md`, test full build from scratch, and push to GitHub.

**Key Concepts:** Multi-file compilation (`-Iinclude`), header guards (`#ifndef`), memory cleanup (`free`), CLI formatting.

---

## Daily Notes & Bugs Fixed

> *Update this section daily as you build.*

- **Day 1:** _Notes..._
- **Day 2:** _Notes..._
- **Day 3:** _Notes..._
- **Day 4:** _Notes..._
- **Day 5:** _Notes..._