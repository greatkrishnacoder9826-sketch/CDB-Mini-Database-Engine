# CDB — Mini Database Engine

A lightweight, persistent, file-based database engine built completely from scratch in **C** for **Windows 11 (CLI)**. Designed to understand how real-world databases handle storage, memory management, CRUD operations, and binary persistence under the hood.

---

## Features

- **Interactive CLI (REPL):** Custom `cdb >` shell with command parsing and meta-commands.
- **Persistent Binary Storage:** Saves and loads structured records directly to/from `.cdb` binary files (`fopen`, `fwrite`, `fread`).
- **Dynamic In-Memory Table:** Auto-scaling row storage using `malloc` and `realloc`.
- **Full CRUD Support:** `INSERT`, `SELECT`, `SELECT WHERE`, `UPDATE`, and `DELETE` (soft delete + `.compact` storage reclamation).
- **Formatted Output:** Clean ASCII table rendering right in PowerShell / Command Prompt.
- **Zero External Dependencies:** Written in pure Standard C.

---

## Project Structure

```text
CDB/
├── include/
│   └── cdb.h          # Data structures (Row, Table) & function prototypes
├── src/
│   ├── main.c         # Entry point & interactive REPL loop
│   ├── parser.c       # Command tokenizer & syntax validation
│   └── storage.c      # In-memory CRUD & binary file I/O (.cdb)
├── data/
│   └── mydb.cdb       # Auto-generated binary database file
├── LEARNING.md        # 5-day build roadmap & engineering notes
└── README.md
```

---

## Getting Started (Windows 11)

### Prerequisites
- **GCC (MinGW-w64)** installed and added to System PATH.
- PowerShell, Command Prompt, or VS Code Terminal.

### Clone & Build

```powershell
git clone [https://github.com/greatkrishnacoder9826-sketch/CDB.git](https://github.com/greatkrishnacoder9826-sketch/CDB.git)
cd CDB
gcc src/main.c src/parser.c src/storage.c -Iinclude -o cdb.exe
```

### Run

```powershell
.\cdb.exe
```

---

## Supported Commands

### Data Queries
| Command | Description | Example |
| :--- | :--- | :--- |
| `INSERT <id> <name> <email>` | Add a new record | `INSERT 1 Krishna krishna@example.com` |
| `SELECT` | Display all active records | `SELECT` |
| `SELECT WHERE id = <id>` | Search record by ID | `SELECT WHERE id = 1` |
| `UPDATE <id> <name> <email>` | Update an existing record | `UPDATE 1 Krishna new@example.com` |
| `DELETE <id>` | Soft-delete a record by ID | `DELETE 1` |

### Meta Commands
| Command | Description |
| :--- | :--- |
| `.help` | Show available commands and usage |
| `.stats` | Display total rows, deleted rows, and `.cdb` file size |
| `.compact` | Permanently remove soft-deleted rows and shrink file size |
| `.exit` | Save state, free memory, and exit cleanly |

---

## Sample Session

```text
CDB v1.0 — Mini Database Engine
Type '.help' for commands or '.exit' to quit.

cdb > INSERT 1 Aarav aarav@mail.com
[OK] Record inserted.

cdb > INSERT 2 Meera meera@mail.com
[OK] Record inserted.

cdb > SELECT
+-------+-----------------+---------------------------+
| ID    | Name            | Email                     |
+-------+-----------------+---------------------------+
| 1     | Aarav           | aarav@mail.com            |
| 2     | Meera           | meera@mail.com            |
+-------+-----------------+---------------------------+

cdb > .exit
[OK] Database saved. Goodbye!
```

---

## Tech Stack & Core Concepts
- **Language:** C (C11)
- **Concepts:** Structs, Pointers, Dynamic Memory (`malloc`, `realloc`, `free`), Binary File I/O, Modular Header Design, CLI Parsing.
- **Platform:** Windows 11 (MinGW / GCC)

---

## Author
**Krishna** — [GitHub](https://github.com/greatkrishnacoder9826-sketch)