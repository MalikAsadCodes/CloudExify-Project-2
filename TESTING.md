# Testing Record — Scholar Command Center

## Verified Build

```bash
g++ -std=c++17 -Wall -Wextra -pedantic main.cpp -o student_system
```

Result: **passed with zero compiler warnings**.

## Automated Smoke Test

Run:

```bash
./tests/run_tests.sh
```

The script works from an isolated temporary data copy and leaves the repository sample files unchanged. It verifies:

- strict C++17 compilation;
- loading all six demonstration records;
- live dashboard calculations;
- early-warning reasons;
- a what-if target calculation;
- CSV export and required columns;
- timestamped audit output; and
- clean save and exit.

## Calculation Checks

| Student | Average | Grade | Result | Main signal |
|---|---:|:---:|:---:|---|
| Ayesha Khan | 91.00 | A+ | PASS | Scholarship candidate |
| Bilal Ahmed | 71.67 | B | PASS | Stable |
| Hamza Ali | 52.00 | D | FAIL | Math below 40 |
| Iqra Noor | 87.33 | A | PASS | Scholarship candidate |
| Sara Malik | 60.67 | C | FAIL | Attendance below 75% |
| Zain Raza | 48.00 | F | FAIL | Average below 50; attendance watch |

Expected class values: average **68.44%**, pass rate **50.0%**, average attendance **82.33%**, risk queue **3**, scholarship candidates **2**.

## Functional Test Matrix

| # | Test | Expected result | Status |
|---:|---|---|:---:|
| 1 | Launch in supported terminal | Colored splash and main workspace render | Pass |
| 2 | Run with `NO_COLOR=1` | Plain output is emitted | Pass |
| 3 | Load sample file | Six valid records load | Pass |
| 4 | Add a valid student | Record saves and audit event is added | Pass |
| 5 | Add duplicate roll | Duplicate is rejected | Pass |
| 6 | Enter letters for marks | Validation retries safely | Pass |
| 7 | Enter mark above 100 | Range validation rejects it | Pass |
| 8 | Update selected fields | Other values remain unchanged | Pass |
| 9 | Cancel deletion | Registry remains unchanged | Pass |
| 10 | Confirm deletion | Snapshot is created and record is removed | Pass |
| 11 | Search roll 104 | Iqra Noor displays | Pass |
| 12 | Search partial `ali` | Matching names display case-insensitively | Pass |
| 13 | View registry | Table alignment and calculations are correct | Pass |
| 14 | Sort by average | Highest average appears first | Pass |
| 15 | Sort by name | Names appear A–Z | Pass |
| 16 | Sort by roll | Rolls appear low to high | Pass |
| 17 | Preview rank | Ordered copy displays without changing registry | Pass |
| 18 | Open dashboard | KPIs, bars, risk, scholarship, topper display | Pass |
| 19 | Open class statistics | Counts, rates, and extremes are correct | Pass |
| 20 | Open subject analysis | Three averages and toppers are correct | Pass |
| 21 | Open grade chart | Six grade-band counts are correct | Pass |
| 22 | Open warning center | Three students and reasons display | Pass |
| 23 | Open merit board | Two scholarship candidates display | Pass |
| 24 | Model Ayesha target 90 in Math | Required result is 88/100 | Pass |
| 25 | Model impossible target | Limit warning and best reachable average display | Pass |
| 26 | Open report card | Strength, focus, and action signal display | Pass |
| 27 | Export TXT report | Complete formatted class report is created | Pass |
| 28 | Export CSV | Quoted names and all calculated fields export | Pass |
| 29 | Create backup | Readable snapshot is created | Pass |
| 30 | Restore backup | Primary updates and pre-restore snapshot remains | Pass |
| 31 | View audit trail | Latest 15 timestamped events display | Pass |
| 32 | Exit | Primary records save and process returns 0 | Pass |

## Sample-State Note

All records are fictional. The automated test performs exports and audit operations only inside a temporary workspace, protecting the clean demonstration state included with the repository.
