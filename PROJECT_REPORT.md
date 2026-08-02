# Project Report — Scholar Command Center

## 1. Executive Summary

Scholar Command Center is the enhanced submission for CloudExify Month 1 Project 2. The required Student Record System was redesigned as an academic operations console that manages records and converts them into clear actions. In addition to CRUD, calculations, search, sorting, persistence, and reports, the final application includes a live dashboard, early-warning reasons, merit screening, scholarship eligibility, target planning, personalized feedback, safe recovery, CSV export, and an audit trail.

## 2. Problem and Objectives

Student marks stored without interpretation have limited value. Teachers need both accurate records and a fast view of class health, risk, recognition, and possible interventions. The project therefore aimed to:

1. store and maintain valid student records;
2. calculate averages, grades, and pass/fail outcomes consistently;
3. support fast discovery, sorting, filtering, and ranking;
4. summarize class and subject performance;
5. identify students needing support and explain each signal;
6. recognize high performers through transparent rules;
7. generate human-readable and spreadsheet-ready outputs; and
8. protect changes through snapshots, confirmation, restore, and audit history.

## 3. Program Design

One plain `Student` struct stores internal ID, roll number, name, three subject marks, and attendance. A vector stores the active class. Small reusable functions perform validation, calculations, file access, tables, CRUD operations, analytics, decisions, reports, backups, and menus.

The interface groups functions into five workspaces:

- Records Workspace;
- Student Discovery;
- Analytics Lab;
- Report Studio; and
- Data Center.

This reduces menu overload and gives related tasks a clear location.

## 4. Interface Design

ANSI terminal codes create a cyan/purple command-center theme, with semantic green, yellow, and red notices. Every workspace clears the previous screen and uses reusable headers and menu components. Progress bars make pass rate and attendance easy to interpret. Windows terminal support is enabled conditionally; Linux and macOS use native ANSI behavior. Environment switches support plain CI and accessibility output.

## 5. Academic Logic

### Average, grade, and result

The three marks are averaged equally. Conditional grade bands assign A+ through F. PASS requires all three marks to be at least 40, overall average at least 50, and attendance at least 75%.

### Early warning

A student enters the support queue when the final result is FAIL, the average is below 60, or attendance is below 80%. The application builds a specific reason string, such as a failed subject, low average, low attendance, or attendance watch.

### Merit and scholarship

PASS students averaging at least 80 enter the honor roll. Scholarship demonstration criteria require an 85 average, 90% attendance, and 80 or more in every subject.

### What-if planning

The planner holds two marks constant and solves for the selected third mark needed to reach a chosen overall average. It also detects targets above the 100-mark limit and reports the maximum reachable average.

### Bubble sort

Bubble sort is used for required registry ordering and local merit/rank copies. Viewing class rank no longer changes the stored registry order, which avoids an unnecessary side effect.

## 6. Storage, Export, and Recovery

Versioned readable records use labeled fields inside `BEGIN_STUDENT` and `END_STUDENT` boundaries. Only source marks and attendance are trusted; calculated fields are regenerated.

Before add, update, and delete operations, the active class is written to a safety snapshot. Manual restore preserves the current state in a separate pre-restore snapshot. Reports export to aligned TXT, integrations export to quoted CSV, and timestamped actions append to the audit log.

## 7. Validation and Reliability

All user input is line-based. String streams reject malformed numbers without leaving the input stream broken. Marks and attendance stay within 0–100, roll numbers are positive and unique, required names cannot be empty, and delete/reload/restore actions ask for confirmation. Autosave follows record-changing operations.

## 8. Testing and Delivery Quality

The code compiles under C++17 with `-Wall -Wextra -pedantic` and no warnings. Tests cover calculations, validation, CRUD, search, sorting, dashboards, risk reasons, merit rules, planning, outputs, snapshots, restore, and audit behavior. An isolated automated smoke test is included, and GitHub Actions runs it for each push and pull request.

## 9. Limitations and Future Work

The application models one class and three equally weighted subjects. Files assume one writer at a time. A production system could support multiple terms and sections, configurable subject weights, role-based authentication, a transactional database, encrypted backups, longitudinal trends, and policy configuration.

## 10. Conclusion

Scholar Command Center fulfills the original record-system requirements while demonstrating the larger purpose of academic data: turning accurate records into timely action. The project balances richer functionality and professional presentation with code that remains transparent and appropriate for a foundational C++ internship submission.
