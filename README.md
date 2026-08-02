# CloudExify Project 2 — Scholar Command Center

> CloudExify C++ Internship Program · Month 1 · Project 2  
> Repository name: `CloudExify-Project-2`

Scholar Command Center is a decision-focused Student Record System for teachers and academic administrators. It goes beyond basic CRUD operations by combining validated records, grades, attendance, class analytics, early-warning signals, merit screening, a what-if target planner, personalized report cards, safe recovery, audit history, and spreadsheet-ready exports inside a polished colored console interface.

The implementation stays within foundational C++: functions, conditions, loops, strings, one plain `Student` struct, vectors, bubble sort, formatted output, and text-file handling. No custom classes, inheritance, database, GUI framework, or manual memory management is required.

## Why This Submission Stands Out

- A consistent cyan/purple academic operations theme with clear-screen navigation.
- Five focused workspaces replace an overwhelming flat menu.
- A live mission-control dashboard shows class health at a glance.
- Early-warning logic explains *why* each student is at risk.
- Merit and scholarship screening applies transparent criteria.
- A what-if planner calculates the mark needed to reach a target average.
- Report cards include strongest subject, focus subject, and an action signal.
- Automatic snapshots are created before add, update, and delete operations.
- Restore preserves a separate pre-restore snapshot.
- TXT report, CSV export, manual backup, and human-readable audit trail are included.
- Strict warning-free C++17 build, automated smoke test, CMake, and GitHub Actions CI.

## Feature Map

| Workspace | Included features |
|---|---|
| Records | Add, view, update, delete, duplicate-roll prevention, three sort orders |
| Discovery | Exact roll lookup, case-insensitive partial-name search, result filters, report cards, rank preview |
| Analytics | Live dashboard, class statistics, subject averages, toppers, grade distribution |
| Decision support | Early-warning queue, explained risk signals, honor roll, scholarship screening, target planner |
| Reports | Individual report card, full class TXT report, spreadsheet-ready CSV |
| Data Center | Manual save, reload confirmation, backup, restore, pre-restore snapshot, audit trail |
| Reliability | Range validation, autosave, calculated-field refresh, safe confirmations, readable versioned storage |
| Developer quality | Strict compiler flags, CMake, automated smoke test, GitHub CI, documented test matrix |

## Screenshots

### Mission Control

![Scholar Command Center main menu](screenshots/01-main-menu.png)

### Student Registry

![Complete student registry](screenshots/02-all-students.png)

### Live Class Dashboard

![Live class dashboard](screenshots/03-class-statistics.png)

### Personalized Report Card

![Individual report card](screenshots/04-report-card.png)

### Early-Warning Center

![Early-warning intervention center](screenshots/05-subject-analysis.png)

## Quick Start

Run commands from the repository root so the program can find `data/`.

### Windows

Double-click `build.bat`, or run:

```powershell
g++ -std=c++17 -Wall -Wextra -pedantic main.cpp -o student_system.exe
./student_system.exe
```

### Linux or macOS

```bash
chmod +x build.sh
./build.sh
```

### CMake

```bash
cmake -S . -B build
cmake --build build
./build/student_system
```

## Command Workspaces

| Main option | Purpose |
|---|---|
| Records Workspace | Create and maintain the active registry |
| Student Discovery | Find students and inspect academic outputs |
| Analytics Lab | Turn marks and attendance into decision support |
| Report Studio | Generate reusable TXT and CSV deliverables |
| Data Center | Save, recover, and review data-changing events |
| Quick Add | Open the validated enrollment form directly |

## Academic Rules

### Grade Bands

| Average | Grade |
|---:|:---:|
| 90–100 | A+ |
| 80–89.99 | A |
| 70–79.99 | B |
| 60–69.99 | C |
| 50–59.99 | D |
| Below 50 | F |

A student passes only when every subject is at least 40, overall average is at least 50, and attendance is at least 75%.

### Decision-Support Rules

- **Early-warning queue:** fail result, average below 60, or attendance below 80%.
- **Honor roll:** average at least 80 with a PASS result.
- **Scholarship candidate:** average at least 85, attendance at least 90%, and at least 80 in every subject.
- **Target planner:** required subject mark = `(target average × 3) − other two subject marks`.

These rules are visible in the interface and are intended as transparent demonstration criteria, not institutional policy.

## Data and Recovery Design

| File | Purpose |
|---|---|
| `data/students.txt` | Primary readable student registry |
| `data/students_backup.txt` | Manual or automatic safety snapshot |
| `data/pre_restore_snapshot.txt` | State preserved immediately before a restore |
| `data/class_report.txt` | Formatted full-class report |
| `data/students_export.csv` | Excel/Google Sheets-ready export |
| `data/audit_log.txt` | Timestamped data-changing events |

Calculated values are written for human readability but recalculated from the source marks and attendance whenever the application runs. This avoids trusting stale grades or results.

## Included Demonstration Dataset

Six fictional records exercise A+, A, B, C, D, and F behavior; pass and fail outcomes; low-subject failure; low-attendance failure; intervention signals; honor roll; and scholarship criteria.

## Project Structure

```text
CloudExify-Project-2/
├── .github/workflows/cpp-ci.yml
├── data/
│   ├── audit_log.txt
│   ├── class_report.txt
│   ├── students.txt
│   ├── students_backup.txt
│   └── students_export.csv
├── screenshots/
│   ├── 01-main-menu.png
│   ├── 02-all-students.png
│   ├── 03-class-statistics.png
│   ├── 04-report-card.png
│   └── 05-subject-analysis.png
├── tests/run_tests.sh
├── CMakeLists.txt
├── main.cpp
├── build.bat
├── build.sh
├── PROJECT_REPORT.md
├── TESTING.md
└── README.md
```

`pre_restore_snapshot.txt` is generated when restore is used, so it may not exist in a fresh clone.

## Quality Verification

Run the automated smoke test:

```bash
chmod +x tests/run_tests.sh
./tests/run_tests.sh
```

It creates an isolated data copy, compiles with strict warnings, opens the live dashboard and early-warning center, runs a target scenario, exports CSV, inspects the audit trail, verifies calculated output, and leaves the repository sample data unchanged.

For plain output in logs or accessibility tools:

```bash
NO_COLOR=1 CLOUDEXIFY_NO_CLEAR=1 ./student_system
```

## Submission Status

- [x] Correct repository name
- [x] Original C++ source included
- [x] Colored clear-screen console UI
- [x] Six formatted demonstration records
- [x] Analytics and decision-support features
- [x] TXT and CSV deliverables
- [x] Backup, recovery, and audit controls
- [x] Five current application screenshots
- [x] Project report and testing evidence
- [x] Windows, Linux, macOS, and CMake build paths
- [x] Automated smoke test and GitHub CI
- [x] No generated binaries or IDE files

The folder is ready to upload directly as a public GitHub repository.
