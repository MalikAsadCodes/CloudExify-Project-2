// CloudExify Internship - Month 1, Project 2
// Scholar Command Center
//
// Beginner-level C++ only:
// - functions
// - loops and conditions
// - strings, plain structs, and vectors
// - text-file input/output
// No custom classes, inheritance, databases, or manual memory management are used.

#include <iostream>
#include <fstream>
#include <sstream>
#include <string>
#include <vector>
#include <iomanip>
#include <cctype>
#include <cstdlib>
#include <ctime>
#include <algorithm>

#ifdef _WIN32
#include <windows.h>
#endif

using namespace std;

const string STUDENTS_FILE = "data/students.txt";
const string BACKUP_FILE = "data/students_backup.txt";
const string REPORT_FILE = "data/class_report.txt";
const string CSV_FILE = "data/students_export.csv";
const string AUDIT_FILE = "data/audit_log.txt";
const string PRE_RESTORE_FILE = "data/pre_restore_snapshot.txt";

struct Student {
    int id;
    int rollNumber;
    string name;
    double math;
    double physics;
    double english;
    double attendance;
};

vector<Student> students;

bool colorsEnabled = true;
bool clearEnabled = true;

const string RESET = "\033[0m";
const string BOLD = "\033[1m";
const string CYAN = "\033[96m";
const string BLUE = "\033[94m";
const string PURPLE = "\033[95m";
const string GREEN = "\033[92m";
const string YELLOW = "\033[93m";
const string RED = "\033[91m";
const string WHITE = "\033[97m";
const string GRAY = "\033[90m";

// --------------------------- BASIC HELPERS ---------------------------

string repeatCharacter(char character, int amount) {
    return string(amount, character);
}

string padRight(string text, int width) {
    if ((int)text.size() >= width) return text.substr(0, width);
    return text + string(width - text.size(), ' ');
}

string centerText(string text, int width) {
    if ((int)text.size() >= width) return text.substr(0, width);
    int left = (width - text.size()) / 2;
    return string(left, ' ') + text + string(width - text.size() - left, ' ');
}

string paint(string text, string color) {
    if (!colorsEnabled) return text;
    return color + text + RESET;
}

void initializeTerminal() {
    colorsEnabled = (getenv("NO_COLOR") == 0);
    clearEnabled = (getenv("CLOUDEXIFY_NO_CLEAR") == 0);
#ifdef _WIN32
    SetConsoleOutputCP(CP_UTF8);
    HANDLE output = GetStdHandle(STD_OUTPUT_HANDLE);
    DWORD mode = 0;
    if (output != INVALID_HANDLE_VALUE && GetConsoleMode(output, &mode)) {
        SetConsoleMode(output, mode | ENABLE_VIRTUAL_TERMINAL_PROCESSING);
    }
#endif
}

void clearScreen() {
    if (clearEnabled) cout << "\033[2J\033[H";
}

void menuItem(string key, string title, string detail) {
    cout << "  " << paint("[" + key + "]", CYAN + BOLD)
         << " " << paint(title, WHITE + BOLD);
    if (!detail.empty()) cout << "  " << paint(detail, GRAY);
    cout << "\n";
}

string progressBar(double value, double maximum, int width) {
    if (maximum <= 0) maximum = 1;
    value = max(0.0, min(value, maximum));
    int filled = (int)(value * width / maximum);
    return "[" + repeatCharacter('#', filled)
           + repeatCharacter('-', width - filled) + "]";
}

void showNotice(string label, string message, string color) {
    cout << "\n  " << paint("[" + label + "]", color + BOLD)
         << " " << message << "\n";
}

string currentTimestamp() {
    time_t now = time(0);
    tm timeInfo = {};
#ifdef _WIN32
    localtime_s(&timeInfo, &now);
#else
    localtime_r(&now, &timeInfo);
#endif
    stringstream output;
    output << put_time(&timeInfo, "%Y-%m-%d %H:%M:%S");
    return output.str();
}

void appendAudit(string action) {
    ifstream existing(AUDIT_FILE);
    bool needsHeader = !existing.is_open() || existing.peek() == EOF;
    existing.close();
    ofstream file(AUDIT_FILE, ios::app);
    if (file.is_open()) {
        if (needsHeader) file << "# SCHOLAR COMMAND CENTER - AUDIT TRAIL\n";
        file << currentTimestamp() << " | " << action << "\n";
    }
}

void printHeader(string title) {
    clearScreen();
    cout << paint("+========================================================================================+", CYAN) << "\n";
    cout << paint("| ", CYAN) << paint(padRight("CLOUDEXIFY // SCHOLAR COMMAND CENTER", 86), PURPLE + BOLD)
         << paint(" |", CYAN) << "\n";
    cout << paint("+----------------------------------------------------------------------------------------+", CYAN) << "\n";
    cout << "  " << paint(title, WHITE + BOLD) << "\n";
    cout << paint(repeatCharacter('-', 90), BLUE) << "\n";
}

void printSmallHeader(string title) {
    cout << "\n" << paint("  // " + title, PURPLE + BOLD) << "\n";
    cout << paint(repeatCharacter('-', 68), GRAY) << "\n";
}

void pauseScreen() {
    string unused;
    cout << "\n" << paint("  Press ENTER to continue...", GRAY);
    getline(cin, unused);
}

string readText(string prompt) {
    string value;
    cout << paint(prompt, CYAN);
    getline(cin, value);
    return value;
}

string readRequiredText(string prompt) {
    while (true) {
        string value = readText(prompt);
        if (!value.empty()) {
            return value;
        }
        showNotice("INVALID", "Input cannot be empty. Please try again.", RED);
    }
}

int readInteger(string prompt, int minimum, int maximum) {
    while (true) {
        string input = readText(prompt);
        stringstream converter(input);
        int value;
        char extra;

        if ((converter >> value) && !(converter >> extra)
            && value >= minimum && value <= maximum) {
            return value;
        }

        showNotice("INVALID", "Enter a whole number from " + to_string(minimum)
                   + " to " + to_string(maximum) + ".", RED);
    }
}

double readDecimal(string prompt, double minimum, double maximum) {
    while (true) {
        string input = readText(prompt);
        stringstream converter(input);
        double value;
        char extra;

        if ((converter >> value) && !(converter >> extra)
            && value >= minimum && value <= maximum) {
            return value;
        }

        showNotice("INVALID", "Enter a number from " + to_string((int)minimum)
                   + " to " + to_string((int)maximum) + ".", RED);
    }
}

bool askYesNo(string prompt) {
    while (true) {
        string answer = readText(prompt + " (y/n): ");
        if (answer == "y" || answer == "Y") return true;
        if (answer == "n" || answer == "N") return false;
        showNotice("INVALID", "Please enter y or n.", RED);
    }
}

int textToInteger(string text, int fallbackValue) {
    stringstream converter(text);
    int value;
    char extra;
    if ((converter >> value) && !(converter >> extra)) {
        return value;
    }
    return fallbackValue;
}

double textToDecimal(string text, double fallbackValue) {
    stringstream converter(text);
    double value;
    char extra;
    if ((converter >> value) && !(converter >> extra)) {
        return value;
    }
    return fallbackValue;
}

string getKey(string line) {
    int position = (int)line.find('=');
    if (position < 0) return "";
    return line.substr(0, position);
}

string getValue(string line) {
    int position = (int)line.find('=');
    if (position < 0) return "";
    return line.substr(position + 1);
}

string toLowerText(string text) {
    for (int i = 0; i < (int)text.size(); i++) {
        text[i] = (char)tolower(text[i]);
    }
    return text;
}

string shortenText(string text, int width) {
    if ((int)text.size() <= width) return text;
    return text.substr(0, width - 3) + "...";
}

// --------------------------- STUDENT CALCULATIONS ---------------------------

double calculateAverage(Student student) {
    return (student.math + student.physics + student.english) / 3.0;
}

string calculateGrade(double average) {
    if (average >= 90) return "A+";
    if (average >= 80) return "A";
    if (average >= 70) return "B";
    if (average >= 60) return "C";
    if (average >= 50) return "D";
    return "F";
}

string calculateStatus(Student student) {
    bool passedSubjects = student.math >= 40
                          && student.physics >= 40
                          && student.english >= 40;
    bool enoughAttendance = student.attendance >= 75;
    bool enoughAverage = calculateAverage(student) >= 50;
    return (passedSubjects && enoughAttendance && enoughAverage) ? "PASS" : "FAIL";
}

int nextStudentId() {
    int largestId = 0;
    for (int i = 0; i < (int)students.size(); i++) {
        if (students[i].id > largestId) {
            largestId = students[i].id;
        }
    }
    return largestId + 1;
}

int findStudentByRoll(int rollNumber) {
    for (int i = 0; i < (int)students.size(); i++) {
        if (students[i].rollNumber == rollNumber) {
            return i;
        }
    }
    return -1;
}

// --------------------------- FILE STORAGE ---------------------------

bool saveStudentsToFile(string filename, bool showMessage) {
    ofstream file(filename);
    if (!file.is_open()) {
        cout << "Error: could not open " << filename << " for writing.\n";
        return false;
    }

    file << "# CLOUDEXIFY SCHOLAR COMMAND CENTER - DATA FILE\n";
    file << "# Format version: 2.0\n";
    file << "# Every student is stored in a labeled, human-readable block.\n";
    file << "TOTAL_RECORDS=" << students.size() << "\n\n";
    file << fixed << setprecision(2);

    for (int i = 0; i < (int)students.size(); i++) {
        Student student = students[i];
        file << repeatCharacter('=', 64) << "\n";
        file << "BEGIN_STUDENT\n";
        file << "ID=" << student.id << "\n";
        file << "ROLL_NUMBER=" << student.rollNumber << "\n";
        file << "NAME=" << student.name << "\n";
        file << "MATH_MARKS=" << student.math << "\n";
        file << "PHYSICS_MARKS=" << student.physics << "\n";
        file << "ENGLISH_MARKS=" << student.english << "\n";
        file << "ATTENDANCE_PERCENT=" << student.attendance << "\n";
        file << "AVERAGE=" << calculateAverage(student) << "\n";
        file << "LETTER_GRADE=" << calculateGrade(calculateAverage(student)) << "\n";
        file << "RESULT_STATUS=" << calculateStatus(student) << "\n";
        file << "END_STUDENT\n";
        file << repeatCharacter('=', 64) << "\n\n";
    }

    file.close();
    if (showMessage) {
        cout << "Saved " << students.size()
             << " student record(s) to " << filename << ".\n";
    }
    return true;
}

bool loadStudentsFromFile(string filename, bool showMessage) {
    ifstream file(filename);
    if (!file.is_open()) {
        if (showMessage) {
            cout << "Error: could not open " << filename << ".\n";
        }
        return false;
    }

    vector<Student> loadedStudents;
    string line;
    Student student = {};
    bool readingStudent = false;

    while (getline(file, line)) {
        if (line == "BEGIN_STUDENT") {
            student = {};
            readingStudent = true;
        } else if (line == "END_STUDENT" && readingStudent) {
            bool valid = student.id > 0
                         && student.rollNumber > 0
                         && !student.name.empty();
            if (valid) {
                loadedStudents.push_back(student);
            }
            readingStudent = false;
        } else if (readingStudent) {
            string key = getKey(line);
            string value = getValue(line);

            if (key == "ID") student.id = textToInteger(value, 0);
            else if (key == "ROLL_NUMBER") student.rollNumber = textToInteger(value, 0);
            else if (key == "NAME") student.name = value;
            else if (key == "MATH_MARKS") student.math = textToDecimal(value, 0);
            else if (key == "PHYSICS_MARKS") student.physics = textToDecimal(value, 0);
            else if (key == "ENGLISH_MARKS") student.english = textToDecimal(value, 0);
            else if (key == "ATTENDANCE_PERCENT") student.attendance = textToDecimal(value, 0);
        }
    }
    file.close();

    students = loadedStudents;
    if (showMessage) {
        cout << "Loaded " << students.size()
             << " student record(s) from " << filename << ".\n";
    }
    return true;
}

void saveStudents() {
    saveStudentsToFile(STUDENTS_FILE, true);
}

void loadStudents() {
    loadStudentsFromFile(STUDENTS_FILE, true);
}

// --------------------------- TABLE DISPLAY ---------------------------

void printTableHeading() {
    cout << left
         << setw(5) << "ID"
         << setw(9) << "Roll"
         << setw(23) << "Name"
         << setw(8) << "Math"
         << setw(9) << "Physics"
         << setw(9) << "English"
         << setw(9) << "Avg"
         << setw(7) << "Grade"
         << setw(9) << "Attend"
         << setw(7) << "Result" << "\n";
    cout << paint(repeatCharacter('-', 95), BLUE) << "\n";
}

void printStudentRow(Student student) {
    cout << left << fixed << setprecision(1)
         << setw(5) << student.id
         << setw(9) << student.rollNumber
         << setw(23) << shortenText(student.name, 21)
         << setw(8) << student.math
         << setw(9) << student.physics
         << setw(9) << student.english
         << setw(9) << calculateAverage(student)
         << setw(7) << calculateGrade(calculateAverage(student))
         << setw(9) << student.attendance
         << setw(7) << calculateStatus(student) << "\n";
}

void displayAllStudents() {
    printHeader("RECORD REGISTRY // ALL STUDENTS");
    if (students.empty()) {
        cout << "No student records are available.\n";
        pauseScreen();
        return;
    }

    printTableHeading();
    for (int i = 0; i < (int)students.size(); i++) {
        printStudentRow(students[i]);
    }
    cout << paint(repeatCharacter('-', 95), BLUE) << "\n";
    cout << "Total students: " << students.size() << "\n";
    pauseScreen();
}

// --------------------------- CRUD FEATURES ---------------------------

void addStudent() {
    printHeader("RECORD WORKSPACE // ADD STUDENT");

    string name = readRequiredText("Full name: ");
    int rollNumber;
    while (true) {
        rollNumber = readInteger("Roll number (1-999999): ", 1, 999999);
        if (findStudentByRoll(rollNumber) == -1) {
            break;
        }
        cout << "That roll number already belongs to another student.\n";
    }

    Student student = {};
    student.id = nextStudentId();
    student.rollNumber = rollNumber;
    student.name = name;
    student.math = readDecimal("Math marks (0-100): ", 0, 100);
    student.physics = readDecimal("Physics marks (0-100): ", 0, 100);
    student.english = readDecimal("English marks (0-100): ", 0, 100);
    student.attendance = readDecimal("Attendance percentage (0-100): ", 0, 100);

    saveStudentsToFile(BACKUP_FILE, false);
    students.push_back(student);
    saveStudentsToFile(STUDENTS_FILE, false);
    appendAudit("ADD | Roll " + to_string(student.rollNumber) + " | " + student.name);

    showNotice("ADDED", "Student record created successfully.", GREEN);
    cout << "Average: " << fixed << setprecision(2)
         << calculateAverage(student)
         << " | Grade: " << calculateGrade(calculateAverage(student))
         << " | Result: " << calculateStatus(student) << "\n";
    pauseScreen();
}

void searchByRollNumber() {
    printHeader("SEARCH BY ROLL NUMBER");
    int rollNumber = readInteger("Enter roll number: ", 1, 999999);
    int index = findStudentByRoll(rollNumber);

    if (index == -1) {
        cout << "No student was found with roll number " << rollNumber << ".\n";
    } else {
        printTableHeading();
        printStudentRow(students[index]);
    }
    pauseScreen();
}

void searchByName() {
    printHeader("SEARCH BY NAME");
    string searchText = toLowerText(readRequiredText("Enter full or partial name: "));
    bool found = false;

    printTableHeading();
    for (int i = 0; i < (int)students.size(); i++) {
        string name = toLowerText(students[i].name);
        if (name.find(searchText) != string::npos) {
            printStudentRow(students[i]);
            found = true;
        }
    }

    if (!found) {
        cout << "No matching student name was found.\n";
    }
    pauseScreen();
}

void openSearchMenu() {
    printHeader("SEARCH CONSOLE");
    menuItem("1", "Roll Lookup", "Exact roll-number search");
    menuItem("2", "Name Discovery", "Case-insensitive partial search");
    menuItem("0", "Return", "Back to workspace");
    int choice = readInteger("\nChoose: ", 0, 2);
    if (choice == 1) searchByRollNumber();
    else if (choice == 2) searchByName();
}

void updateStudent() {
    printHeader("UPDATE STUDENT RECORD");
    int rollNumber = readInteger("Current roll number: ", 1, 999999);
    int index = findStudentByRoll(rollNumber);

    if (index == -1) {
        cout << "Student not found.\n";
        pauseScreen();
        return;
    }

    Student original = students[index];
    saveStudentsToFile(BACKUP_FILE, false);
    cout << "\nEditing: " << original.name << "\n";
    cout << "Enter 0 for roll number or -1 for marks/attendance to keep the old value.\n";
    cout << "Leave the name empty to keep it.\n\n";

    string newName = readText("New full name [" + original.name + "]: ");
    if (!newName.empty()) {
        students[index].name = newName;
    }

    int newRoll = readInteger("New roll number [0 keeps current]: ", 0, 999999);
    if (newRoll != 0 && newRoll != original.rollNumber) {
        if (findStudentByRoll(newRoll) != -1) {
            cout << "That roll number already exists. Original roll number kept.\n";
        } else {
            students[index].rollNumber = newRoll;
        }
    }

    double value = readDecimal("New Math marks [-1 keeps current]: ", -1, 100);
    if (value >= 0) students[index].math = value;

    value = readDecimal("New Physics marks [-1 keeps current]: ", -1, 100);
    if (value >= 0) students[index].physics = value;

    value = readDecimal("New English marks [-1 keeps current]: ", -1, 100);
    if (value >= 0) students[index].english = value;

    value = readDecimal("New attendance [-1 keeps current]: ", -1, 100);
    if (value >= 0) students[index].attendance = value;

    saveStudentsToFile(STUDENTS_FILE, false);
    appendAudit("UPDATE | Roll " + to_string(original.rollNumber) + " | " + original.name);
    showNotice("UPDATED", "Student record saved. Safety snapshot is available.", GREEN);
    pauseScreen();
}

void deleteStudent() {
    printHeader("DELETE STUDENT RECORD");
    int rollNumber = readInteger("Roll number to delete: ", 1, 999999);
    int index = findStudentByRoll(rollNumber);

    if (index == -1) {
        cout << "Student not found.\n";
        pauseScreen();
        return;
    }

    cout << "Selected: " << students[index].name
         << " (Roll " << students[index].rollNumber << ")\n";
    if (!askYesNo("Delete this record")) {
        cout << "Deletion cancelled.\n";
        pauseScreen();
        return;
    }

    Student deleted = students[index];
    saveStudentsToFile(BACKUP_FILE, false);
    for (int i = index; i < (int)students.size() - 1; i++) {
        students[i] = students[i + 1];
    }
    students.pop_back();
    saveStudentsToFile(STUDENTS_FILE, false);
    appendAudit("DELETE | Roll " + to_string(deleted.rollNumber) + " | " + deleted.name);

    showNotice("DELETED", "Record removed. Use restore to undo from safety snapshot.", GREEN);
    pauseScreen();
}

// --------------------------- ANALYSIS FEATURES ---------------------------

void showClassStatistics() {
    printHeader("CLASS STATISTICS");
    if (students.empty()) {
        cout << "No student records are available.\n";
        pauseScreen();
        return;
    }

    int topperIndex = 0;
    int lowestIndex = 0;
    int passed = 0;
    double totalAverage = 0;
    double totalAttendance = 0;

    for (int i = 0; i < (int)students.size(); i++) {
        double average = calculateAverage(students[i]);
        totalAverage += average;
        totalAttendance += students[i].attendance;

        if (average > calculateAverage(students[topperIndex])) {
            topperIndex = i;
        }
        if (average < calculateAverage(students[lowestIndex])) {
            lowestIndex = i;
        }
        if (calculateStatus(students[i]) == "PASS") {
            passed++;
        }
    }

    double classAverage = totalAverage / students.size();
    double averageAttendance = totalAttendance / students.size();
    double passRate = passed * 100.0 / students.size();

    cout << left << fixed << setprecision(2);
    cout << setw(28) << "Total Students" << ": " << students.size() << "\n";
    cout << setw(28) << "Class Average" << ": " << classAverage << "%\n";
    cout << setw(28) << "Average Attendance" << ": " << averageAttendance << "%\n";
    cout << setw(28) << "Passed" << ": " << passed << "\n";
    cout << setw(28) << "Failed" << ": " << students.size() - passed << "\n";
    cout << setw(28) << "Pass Rate" << ": " << passRate << "%\n";
    cout << setw(28) << "Class Topper" << ": "
         << students[topperIndex].name << " ("
         << calculateAverage(students[topperIndex]) << "%)\n";
    cout << setw(28) << "Needs Most Improvement" << ": "
         << students[lowestIndex].name << " ("
         << calculateAverage(students[lowestIndex]) << "%)\n";
    pauseScreen();
}

void showSubjectAnalysis() {
    printHeader("SUBJECT-WISE ANALYSIS");
    if (students.empty()) {
        cout << "No student records are available.\n";
        pauseScreen();
        return;
    }

    double mathTotal = 0;
    double physicsTotal = 0;
    double englishTotal = 0;
    int mathTopper = 0;
    int physicsTopper = 0;
    int englishTopper = 0;

    for (int i = 0; i < (int)students.size(); i++) {
        mathTotal += students[i].math;
        physicsTotal += students[i].physics;
        englishTotal += students[i].english;

        if (students[i].math > students[mathTopper].math) mathTopper = i;
        if (students[i].physics > students[physicsTopper].physics) physicsTopper = i;
        if (students[i].english > students[englishTopper].english) englishTopper = i;
    }

    cout << left << fixed << setprecision(2);
    cout << setw(12) << "Subject"
         << setw(16) << "Class Average"
         << setw(24) << "Subject Topper"
         << setw(10) << "Marks" << "\n";
    cout << repeatCharacter('-', 62) << "\n";
    cout << setw(12) << "Math"
         << setw(16) << mathTotal / students.size()
         << setw(24) << shortenText(students[mathTopper].name, 22)
         << setw(10) << students[mathTopper].math << "\n";
    cout << setw(12) << "Physics"
         << setw(16) << physicsTotal / students.size()
         << setw(24) << shortenText(students[physicsTopper].name, 22)
         << setw(10) << students[physicsTopper].physics << "\n";
    cout << setw(12) << "English"
         << setw(16) << englishTotal / students.size()
         << setw(24) << shortenText(students[englishTopper].name, 22)
         << setw(10) << students[englishTopper].english << "\n";
    pauseScreen();
}

void sortByAverage(bool showMessage) {
    for (int i = 0; i < (int)students.size() - 1; i++) {
        for (int j = 0; j < (int)students.size() - i - 1; j++) {
            if (calculateAverage(students[j])
                < calculateAverage(students[j + 1])) {
                Student temporary = students[j];
                students[j] = students[j + 1];
                students[j + 1] = temporary;
            }
        }
    }
    if (showMessage) cout << "Sorted by average: highest to lowest.\n";
}

void sortByName() {
    for (int i = 0; i < (int)students.size() - 1; i++) {
        for (int j = 0; j < (int)students.size() - i - 1; j++) {
            if (toLowerText(students[j].name)
                > toLowerText(students[j + 1].name)) {
                Student temporary = students[j];
                students[j] = students[j + 1];
                students[j + 1] = temporary;
            }
        }
    }
    cout << "Sorted by name: A to Z.\n";
}

void sortByRollNumber() {
    for (int i = 0; i < (int)students.size() - 1; i++) {
        for (int j = 0; j < (int)students.size() - i - 1; j++) {
            if (students[j].rollNumber > students[j + 1].rollNumber) {
                Student temporary = students[j];
                students[j] = students[j + 1];
                students[j + 1] = temporary;
            }
        }
    }
    cout << "Sorted by roll number: lowest to highest.\n";
}

void openSortMenu() {
    printHeader("SORT STUDENT RECORDS");
    if (students.empty()) {
        cout << "No student records are available.\n";
        pauseScreen();
        return;
    }

    menuItem("1", "Performance Order", "Average: highest to lowest");
    menuItem("2", "Alphabetical Order", "Name: A to Z");
    menuItem("3", "Registry Order", "Roll number: lowest to highest");
    menuItem("0", "Return", "Keep current order");
    int choice = readInteger("\nChoose: ", 0, 3);

    if (choice == 0) return;
    if (choice == 1) sortByAverage(true);
    else if (choice == 2) sortByName();
    else sortByRollNumber();

    saveStudentsToFile(STUDENTS_FILE, false);
    appendAudit("SORT | Option " + to_string(choice));
    cout << "The new order was saved.\n";
    pauseScreen();
}

void showGradeDistribution() {
    printHeader("GRADE DISTRIBUTION");
    int aPlus = 0;
    int a = 0;
    int b = 0;
    int c = 0;
    int d = 0;
    int f = 0;

    for (int i = 0; i < (int)students.size(); i++) {
        string grade = calculateGrade(calculateAverage(students[i]));
        if (grade == "A+") aPlus++;
        else if (grade == "A") a++;
        else if (grade == "B") b++;
        else if (grade == "C") c++;
        else if (grade == "D") d++;
        else f++;
    }

    cout << left;
    cout << setw(10) << "Grade" << setw(10) << "Count" << "Visual\n";
    cout << paint(repeatCharacter('-', 42), BLUE) << "\n";
    cout << setw(10) << "A+" << setw(10) << aPlus << paint(repeatCharacter('#', aPlus), PURPLE) << "\n";
    cout << setw(10) << "A" << setw(10) << a << paint(repeatCharacter('#', a), GREEN) << "\n";
    cout << setw(10) << "B" << setw(10) << b << paint(repeatCharacter('#', b), GREEN) << "\n";
    cout << setw(10) << "C" << setw(10) << c << paint(repeatCharacter('#', c), CYAN) << "\n";
    cout << setw(10) << "D" << setw(10) << d << paint(repeatCharacter('#', d), YELLOW) << "\n";
    cout << setw(10) << "F" << setw(10) << f << paint(repeatCharacter('#', f), RED) << "\n";
    pauseScreen();
}

void filterByResult() {
    printHeader("FILTER STUDENTS BY RESULT");
    cout << "1. Show passed students\n";
    cout << "2. Show failed students\n";
    cout << "0. Return\n";
    int choice = readInteger("\nChoose: ", 0, 2);
    if (choice == 0) return;

    string wanted = (choice == 1) ? "PASS" : "FAIL";
    bool found = false;
    printTableHeading();
    for (int i = 0; i < (int)students.size(); i++) {
        if (calculateStatus(students[i]) == wanted) {
            printStudentRow(students[i]);
            found = true;
        }
    }
    if (!found) {
        cout << "No " << toLowerText(wanted) << "ed student records found.\n";
    }
    pauseScreen();
}

void showRankList() {
    printHeader("CLASS RANK LIST");
    if (students.empty()) {
        cout << "No student records are available.\n";
        pauseScreen();
        return;
    }

    vector<Student> rankedStudents = students;
    for (int i = 0; i < (int)rankedStudents.size() - 1; i++) {
        for (int j = 0; j < (int)rankedStudents.size() - i - 1; j++) {
            if (calculateAverage(rankedStudents[j])
                < calculateAverage(rankedStudents[j + 1])) {
                Student temporary = rankedStudents[j];
                rankedStudents[j] = rankedStudents[j + 1];
                rankedStudents[j + 1] = temporary;
            }
        }
    }

    cout << left
         << setw(8) << "Rank"
         << setw(10) << "Roll"
         << setw(25) << "Student"
         << setw(12) << "Average"
         << setw(10) << "Grade"
         << setw(10) << "Result" << "\n";
    cout << repeatCharacter('-', 75) << "\n";

    for (int i = 0; i < (int)rankedStudents.size(); i++) {
        cout << left << fixed << setprecision(2)
             << setw(8) << i + 1
             << setw(10) << rankedStudents[i].rollNumber
             << setw(25) << shortenText(rankedStudents[i].name, 23)
             << setw(12) << calculateAverage(rankedStudents[i])
             << setw(10) << calculateGrade(calculateAverage(rankedStudents[i]))
             << setw(10) << calculateStatus(rankedStudents[i]) << "\n";
    }
    pauseScreen();
}

void showReportCard() {
    printHeader("INDIVIDUAL REPORT CARD");
    int rollNumber = readInteger("Enter roll number: ", 1, 999999);
    int index = findStudentByRoll(rollNumber);

    if (index == -1) {
        cout << "Student not found.\n";
        pauseScreen();
        return;
    }

    Student student = students[index];
    cout << "\n+----------------------------------------------------------+\n";
    cout << "|              CLOUDEXIFY STUDENT REPORT CARD             |\n";
    cout << "+----------------------------------------------------------+\n";
    cout << left;
    cout << "| " << setw(20) << "Student Name" << ": "
         << setw(32) << student.name << " |\n";
    cout << "| " << setw(20) << "Roll Number" << ": "
         << setw(32) << student.rollNumber << " |\n";
    cout << "| " << setw(20) << "Math" << ": "
         << setw(32) << student.math << " |\n";
    cout << "| " << setw(20) << "Physics" << ": "
         << setw(32) << student.physics << " |\n";
    cout << "| " << setw(20) << "English" << ": "
         << setw(32) << student.english << " |\n";
    cout << "| " << setw(20) << "Attendance" << ": "
         << setw(31) << student.attendance << "% |\n";
    cout << "| " << setw(20) << "Average" << ": "
         << setw(31) << fixed << setprecision(2)
         << calculateAverage(student) << "% |\n";
    cout << "| " << setw(20) << "Letter Grade" << ": "
         << setw(32) << calculateGrade(calculateAverage(student)) << " |\n";
    cout << "| " << setw(20) << "Final Result" << ": "
         << setw(32) << calculateStatus(student) << " |\n";
    cout << "+----------------------------------------------------------+\n";
    printSmallHeader("PERSONALIZED ACADEMIC SIGNAL");
    double best = max(student.math, max(student.physics, student.english));
    double weakest = min(student.math, min(student.physics, student.english));
    string bestSubject = (best == student.math) ? "Math" : ((best == student.physics) ? "Physics" : "English");
    string weakSubject = (weakest == student.math) ? "Math" : ((weakest == student.physics) ? "Physics" : "English");
    cout << "  Strength : " << paint(bestSubject + " (" + to_string((int)best) + ")", GREEN) << "\n";
    cout << "  Focus    : " << paint(weakSubject + " (" + to_string((int)weakest) + ")", YELLOW) << "\n";
    if (student.attendance < 75) {
        cout << "  Action   : " << paint("Attendance recovery is required for a PASS result.", RED) << "\n";
    } else if (calculateAverage(student) < 60) {
        cout << "  Action   : " << paint("Create a weekly plan for the weakest subject.", YELLOW) << "\n";
    } else {
        cout << "  Action   : " << paint("Maintain consistency and target the next grade band.", GREEN) << "\n";
    }
    pauseScreen();
}

string riskReasons(Student student) {
    vector<string> reasons;
    if (student.math < 40) reasons.push_back("Math below 40");
    if (student.physics < 40) reasons.push_back("Physics below 40");
    if (student.english < 40) reasons.push_back("English below 40");
    if (student.attendance < 75) reasons.push_back("Attendance below 75%");
    else if (student.attendance < 80) reasons.push_back("Attendance watch");
    if (calculateAverage(student) < 50) reasons.push_back("Average below 50");
    else if (calculateAverage(student) < 60) reasons.push_back("Average support band");

    string result;
    for (int i = 0; i < (int)reasons.size(); i++) {
        if (i > 0) result += "; ";
        result += reasons[i];
    }
    return result;
}

bool isAtRisk(Student student) {
    return calculateStatus(student) == "FAIL"
           || calculateAverage(student) < 60
           || student.attendance < 80;
}

bool isScholarshipEligible(Student student) {
    return calculateAverage(student) >= 85
           && student.attendance >= 90
           && student.math >= 80
           && student.physics >= 80
           && student.english >= 80;
}

void showAcademicDashboard() {
    printHeader("MISSION CONTROL // LIVE CLASS DASHBOARD");
    if (students.empty()) {
        showNotice("EMPTY", "Add student records to activate analytics.", YELLOW);
        pauseScreen();
        return;
    }

    double totalAverage = 0;
    double totalAttendance = 0;
    int passed = 0;
    int riskCount = 0;
    int scholarshipCount = 0;
    int topper = 0;

    for (int i = 0; i < (int)students.size(); i++) {
        totalAverage += calculateAverage(students[i]);
        totalAttendance += students[i].attendance;
        if (calculateStatus(students[i]) == "PASS") passed++;
        if (isAtRisk(students[i])) riskCount++;
        if (isScholarshipEligible(students[i])) scholarshipCount++;
        if (calculateAverage(students[i]) > calculateAverage(students[topper])) topper = i;
    }

    double classAverage = totalAverage / students.size();
    double passRate = passed * 100.0 / students.size();
    double attendance = totalAttendance / students.size();

    cout << fixed << setprecision(1);
    cout << "\n  +--------------------+  +--------------------+  +--------------------+\n";
    cout << "  | STUDENTS " << setw(9) << left << students.size()
         << "|  | PASS RATE " << setw(8) << passRate
         << "|  | CLASS AVG " << setw(8) << classAverage << "|\n";
    cout << "  +--------------------+  +--------------------+  +--------------------+\n\n";
    cout << "  Pass health  " << paint(progressBar(passRate, 100, 34), passRate >= 70 ? GREEN : YELLOW)
         << " " << fixed << setprecision(1) << passRate << "%\n";
    cout << "  Attendance   " << paint(progressBar(attendance, 100, 34), attendance >= 80 ? CYAN : RED)
         << " " << attendance << "%\n";
    printSmallHeader("PRIORITY SIGNALS");
    cout << "  " << paint(to_string(riskCount), riskCount == 0 ? GREEN : RED)
         << " student(s) require intervention\n";
    cout << "  " << paint(to_string(scholarshipCount), PURPLE)
         << " student(s) meet scholarship criteria\n";
    cout << "  Top performer: " << paint(students[topper].name, GREEN)
         << " // " << calculateAverage(students[topper]) << "%\n";
    pauseScreen();
}

void showInterventionCenter() {
    printHeader("EARLY-WARNING CENTER // INTERVENTIONS");
    if (students.empty()) {
        showNotice("EMPTY", "No records available.", YELLOW);
        pauseScreen();
        return;
    }

    cout << left << setw(9) << "Roll" << setw(23) << "Student"
         << setw(10) << "Average" << setw(10) << "Attend" << "Risk signal\n";
    cout << paint(repeatCharacter('-', 88), BLUE) << "\n";
    int shown = 0;
    for (int i = 0; i < (int)students.size(); i++) {
        Student student = students[i];
        if (isAtRisk(student)) {
            string reasons = riskReasons(student);
            cout << left << fixed << setprecision(1)
                 << setw(9) << student.rollNumber
                 << setw(23) << shortenText(student.name, 21)
                 << setw(10) << calculateAverage(student)
                 << setw(10) << student.attendance
                 << paint(reasons, calculateStatus(student) == "FAIL" ? RED : YELLOW) << "\n";
            shown++;
        }
    }
    if (shown == 0) showNotice("CLEAR", "No active academic risk signals.", GREEN);
    else cout << "\n  Priority queue: " << shown << " student(s).\n";
    pauseScreen();
}

void showMeritBoard() {
    printHeader("MERIT & SCHOLARSHIP BOARD");
    if (students.empty()) {
        showNotice("EMPTY", "No records available.", YELLOW);
        pauseScreen();
        return;
    }

    vector<Student> candidates;
    for (int i = 0; i < (int)students.size(); i++) {
        if (calculateAverage(students[i]) >= 80
            && calculateStatus(students[i]) == "PASS") {
            candidates.push_back(students[i]);
        }
    }
    for (int i = 0; i < (int)candidates.size() - 1; i++) {
        for (int j = 0; j < (int)candidates.size() - i - 1; j++) {
            if (calculateAverage(candidates[j]) < calculateAverage(candidates[j + 1])) {
                Student temporary = candidates[j];
                candidates[j] = candidates[j + 1];
                candidates[j + 1] = temporary;
            }
        }
    }

    cout << left << setw(7) << "Rank" << setw(10) << "Roll"
         << setw(25) << "Student" << setw(12) << "Average"
         << setw(12) << "Attend" << "Recognition\n";
    cout << paint(repeatCharacter('-', 82), BLUE) << "\n";
    for (int i = 0; i < (int)candidates.size(); i++) {
        string badge = isScholarshipEligible(candidates[i]) ? "SCHOLARSHIP" : "HONOR ROLL";
        cout << left << fixed << setprecision(1)
             << setw(7) << i + 1 << setw(10) << candidates[i].rollNumber
             << setw(25) << shortenText(candidates[i].name, 23)
             << setw(12) << calculateAverage(candidates[i])
             << setw(12) << candidates[i].attendance
             << paint(badge, badge == "SCHOLARSHIP" ? PURPLE : GREEN) << "\n";
    }
    if (candidates.empty()) showNotice("PENDING", "No student currently meets the 80% honor threshold.", YELLOW);
    cout << "\n  Scholarship rule: 85% average, 90% attendance, and 80+ in every subject.\n";
    pauseScreen();
}

void runGoalPlanner() {
    printHeader("WHAT-IF LAB // TARGET GRADE PLANNER");
    int rollNumber = readInteger("Student roll number: ", 1, 999999);
    int index = findStudentByRoll(rollNumber);
    if (index == -1) {
        showNotice("NOT FOUND", "No record matches that roll number.", RED);
        pauseScreen();
        return;
    }

    Student student = students[index];
    cout << "\n  Student: " << paint(student.name, WHITE + BOLD)
         << "  |  Current average: " << calculateAverage(student) << "%\n\n";
    menuItem("1", "Math Scenario", "Keep Physics and English unchanged");
    menuItem("2", "Physics Scenario", "Keep Math and English unchanged");
    menuItem("3", "English Scenario", "Keep Math and Physics unchanged");
    int subject = readInteger("\nSubject to model: ", 1, 3);
    double target = readDecimal("Target overall average (0-100): ", 0, 100);
    double otherTotal = subject == 1 ? student.physics + student.english
                        : (subject == 2 ? student.math + student.english
                                        : student.math + student.physics);
    double required = target * 3 - otherTotal;
    string subjectName = subject == 1 ? "Math" : (subject == 2 ? "Physics" : "English");

    printSmallHeader("SCENARIO RESULT");
    if (required > 100) {
        showNotice("NOT POSSIBLE", "This target requires " + subjectName + " = "
                   + to_string((int)(required + 0.5)) + ", above the 100-mark limit.", RED);
        double bestAverage = (otherTotal + 100) / 3.0;
        cout << "  Maximum reachable average in this scenario: " << bestAverage << "%\n";
    } else if (required <= 0) {
        showNotice("ALREADY SECURE", "The target remains met even with 0 in " + subjectName + ".", GREEN);
    } else {
        showNotice("TARGET", "Required " + subjectName + " score: "
                   + to_string((int)(required + 0.999)) + "/100.", GREEN);
    }
    pauseScreen();
}

string escapeCsv(string text) {
    string escaped;
    for (int i = 0; i < (int)text.size(); i++) {
        if (text[i] == '"') escaped += "\"\"";
        else escaped += text[i];
    }
    return "\"" + escaped + "\"";
}

bool exportCsv() {
    ofstream file(CSV_FILE);
    if (!file.is_open()) {
        showNotice("ERROR", "Could not create CSV export.", RED);
        return false;
    }
    file << "ID,Roll Number,Name,Math,Physics,English,Average,Grade,Attendance,Result,Risk Signal\n";
    file << fixed << setprecision(2);
    for (int i = 0; i < (int)students.size(); i++) {
        Student student = students[i];
        file << student.id << "," << student.rollNumber << "," << escapeCsv(student.name) << ","
             << student.math << "," << student.physics << "," << student.english << ","
             << calculateAverage(student) << "," << calculateGrade(calculateAverage(student)) << ","
             << student.attendance << "," << calculateStatus(student) << ","
             << escapeCsv(riskReasons(student)) << "\n";
    }
    file.close();
    appendAudit("EXPORT CSV | " + to_string(students.size()) + " records");
    showNotice("EXPORTED", "Spreadsheet-ready CSV saved to " + CSV_FILE + ".", GREEN);
    return true;
}

void showAuditLog() {
    printHeader("DATA CENTER // AUDIT TRAIL");
    ifstream file(AUDIT_FILE);
    if (!file.is_open()) {
        showNotice("EMPTY", "No data-changing events have been recorded yet.", YELLOW);
        pauseScreen();
        return;
    }
    vector<string> events;
    string line;
    while (getline(file, line)) {
        if (!line.empty() && line[0] != '#') events.push_back(line);
    }
    file.close();
    int start = max(0, (int)events.size() - 15);
    for (int i = start; i < (int)events.size(); i++) {
        cout << "  " << paint("EVENT " + to_string(i + 1), CYAN) << "  " << events[i] << "\n";
    }
    cout << "\n  Showing latest " << events.size() - start << " of " << events.size() << " event(s).\n";
    pauseScreen();
}

// --------------------------- REPORT AND BACKUP ---------------------------

bool exportClassReport() {
    ofstream file(REPORT_FILE);
    if (!file.is_open()) {
        cout << "Could not create the class report.\n";
        return false;
    }

    file << repeatCharacter('=', 96) << "\n";
    file << "                    CLOUDEXIFY SCHOLAR COMMAND CENTER - CLASS REPORT\n";
    file << repeatCharacter('=', 96) << "\n\n";
    file << left << fixed << setprecision(1)
         << setw(5) << "ID"
         << setw(9) << "Roll"
         << setw(23) << "Name"
         << setw(8) << "Math"
         << setw(9) << "Physics"
         << setw(9) << "English"
         << setw(9) << "Average"
         << setw(8) << "Grade"
         << setw(9) << "Attend"
         << setw(8) << "Result" << "\n";
    file << repeatCharacter('-', 96) << "\n";

    double classTotal = 0;
    int passed = 0;
    int atRisk = 0;
    int scholarships = 0;
    int topperIndex = 0;

    for (int i = 0; i < (int)students.size(); i++) {
        Student student = students[i];
        double average = calculateAverage(student);
        classTotal += average;
        if (calculateStatus(student) == "PASS") passed++;
        if (isAtRisk(student)) atRisk++;
        if (isScholarshipEligible(student)) scholarships++;
        if (average > calculateAverage(students[topperIndex])) topperIndex = i;

        file << left
             << setw(5) << student.id
             << setw(9) << student.rollNumber
             << setw(23) << shortenText(student.name, 21)
             << setw(8) << student.math
             << setw(9) << student.physics
             << setw(9) << student.english
             << setw(9) << average
             << setw(8) << calculateGrade(average)
             << setw(9) << student.attendance
             << setw(8) << calculateStatus(student) << "\n";
    }

    file << repeatCharacter('-', 96) << "\n";
    file << "SUMMARY\n";
    file << "Total students : " << students.size() << "\n";
    if (!students.empty()) {
        file << "Class average  : " << classTotal / students.size() << "%\n";
        file << "Passed         : " << passed << "\n";
        file << "Failed         : " << students.size() - passed << "\n";
        file << "At-risk queue  : " << atRisk << "\n";
        file << "Scholarships   : " << scholarships << "\n";
        file << "Class topper   : " << students[topperIndex].name
             << " (" << calculateAverage(students[topperIndex]) << "%)\n";
    }
    file << repeatCharacter('=', 96) << "\n";
    file.close();

    appendAudit("EXPORT REPORT | " + to_string(students.size()) + " records");
    showNotice("EXPORTED", "Formatted class report saved to " + REPORT_FILE + ".", GREEN);
    return true;
}

void createBackup() {
    printHeader("CREATE DATA BACKUP");
    if (saveStudentsToFile(BACKUP_FILE, false)) {
        appendAudit("BACKUP | " + to_string(students.size()) + " records");
        showNotice("BACKUP READY", "Safety copy saved to " + BACKUP_FILE + ".", GREEN);
    }
    pauseScreen();
}

void restoreBackup() {
    printHeader("RESTORE DATA BACKUP");
    if (!askYesNo("Replace current records with the saved backup")) {
        cout << "Restore cancelled.\n";
        pauseScreen();
        return;
    }

    saveStudentsToFile(PRE_RESTORE_FILE, false);
    if (loadStudentsFromFile(BACKUP_FILE, false)) {
        saveStudentsToFile(STUDENTS_FILE, false);
        appendAudit("RESTORE | " + to_string(students.size()) + " records");
        showNotice("RESTORED", "Backup is active; pre-restore snapshot was preserved.", GREEN);
    } else {
        cout << "No readable backup file was found.\n";
    }
    pauseScreen();
}

// --------------------------- COMMAND WORKSPACES ---------------------------

void openRecordsWorkspace() {
    while (true) {
        printHeader("RECORDS WORKSPACE // CRUD OPERATIONS");
        cout << "  Active registry: " << paint(to_string(students.size()) + " students", CYAN) << "\n\n";
        menuItem("1", "Add Student", "Validated enrollment form");
        menuItem("2", "View Registry", "Complete academic table");
        menuItem("3", "Update Record", "Edit identity, marks or attendance");
        menuItem("4", "Delete Record", "Confirmation + automatic safety snapshot");
        menuItem("5", "Sort Registry", "Performance, name or roll number");
        menuItem("0", "Return", "Back to command center");
        int choice = readInteger("\nChoose: ", 0, 5);
        if (choice == 0) return;
        if (choice == 1) addStudent();
        else if (choice == 2) displayAllStudents();
        else if (choice == 3) updateStudent();
        else if (choice == 4) deleteStudent();
        else openSortMenu();
    }
}

void openDiscoveryWorkspace() {
    while (true) {
        printHeader("STUDENT DISCOVERY // SEARCH & VIEWS");
        menuItem("1", "Smart Search", "Roll lookup or partial-name discovery");
        menuItem("2", "Individual Report Card", "Marks, result and personalized signal");
        menuItem("3", "Result Filter", "Passed or failed cohorts");
        menuItem("4", "Class Rank List", "Non-destructive performance order");
        menuItem("5", "View Full Registry", "All current records");
        menuItem("0", "Return", "Back to command center");
        int choice = readInteger("\nChoose: ", 0, 5);
        if (choice == 0) return;
        if (choice == 1) openSearchMenu();
        else if (choice == 2) showReportCard();
        else if (choice == 3) filterByResult();
        else if (choice == 4) showRankList();
        else displayAllStudents();
    }
}

void openAnalyticsLab() {
    while (true) {
        printHeader("ANALYTICS LAB // DECISION SUPPORT");
        menuItem("1", "Live Class Dashboard", "Pass health, attendance and priority signals");
        menuItem("2", "Class Statistics", "Average, topper and success rate");
        menuItem("3", "Subject Intelligence", "Averages and subject toppers");
        menuItem("4", "Grade Distribution", "Visual grade-band chart");
        menuItem("5", "Early-Warning Center", "Risk reasons and intervention queue");
        menuItem("6", "Merit & Scholarship Board", "Recognition and eligibility screening");
        menuItem("7", "What-If Goal Planner", "Required-mark scenario calculator");
        menuItem("0", "Return", "Back to command center");
        int choice = readInteger("\nChoose: ", 0, 7);
        if (choice == 0) return;
        if (choice == 1) showAcademicDashboard();
        else if (choice == 2) showClassStatistics();
        else if (choice == 3) showSubjectAnalysis();
        else if (choice == 4) showGradeDistribution();
        else if (choice == 5) showInterventionCenter();
        else if (choice == 6) showMeritBoard();
        else runGoalPlanner();
    }
}

void openReportsWorkspace() {
    while (true) {
        printHeader("REPORT STUDIO // OUTPUTS & EXPORTS");
        menuItem("1", "Individual Report Card", "Student-level academic brief");
        menuItem("2", "Export Class Report", "Formatted teacher-friendly TXT");
        menuItem("3", "Export Spreadsheet CSV", "Excel/Google Sheets-ready data");
        menuItem("4", "Preview Class Rank", "Performance order without changing registry");
        menuItem("0", "Return", "Back to command center");
        int choice = readInteger("\nChoose: ", 0, 4);
        if (choice == 0) return;
        if (choice == 1) showReportCard();
        else if (choice == 2) {
            printHeader("REPORT STUDIO // CLASS REPORT");
            exportClassReport();
            pauseScreen();
        } else if (choice == 3) {
            printHeader("REPORT STUDIO // CSV EXPORT");
            exportCsv();
            pauseScreen();
        } else showRankList();
    }
}

void openDataCenter() {
    while (true) {
        printHeader("DATA CENTER // SAFETY & RECOVERY");
        menuItem("1", "Save Now", "Persist active registry");
        menuItem("2", "Reload Primary File", "Discard memory state after confirmation");
        menuItem("3", "Create Manual Backup", "Replace the recovery snapshot");
        menuItem("4", "Restore Backup", "Pre-restore state is preserved separately");
        menuItem("5", "View Audit Trail", "Latest 15 data-changing events");
        menuItem("0", "Return", "Back to command center");
        int choice = readInteger("\nChoose: ", 0, 5);
        if (choice == 0) return;
        if (choice == 1) {
            printHeader("DATA CENTER // MANUAL SAVE");
            saveStudents();
            appendAudit("MANUAL SAVE | " + to_string(students.size()) + " records");
            pauseScreen();
        } else if (choice == 2) {
            printHeader("DATA CENTER // RELOAD PRIMARY");
            if (askYesNo("Discard memory changes and reload the primary file")) {
                loadStudents();
                appendAudit("RELOAD PRIMARY | " + to_string(students.size()) + " records");
            } else {
                showNotice("CANCELLED", "Primary reload was cancelled.", YELLOW);
            }
            pauseScreen();
        } else if (choice == 3) createBackup();
        else if (choice == 4) restoreBackup();
        else showAuditLog();
    }
}

void showSplashScreen() {
    clearScreen();
    cout << "\n";
    cout << paint("    +================================================================================+", CYAN) << "\n";
    cout << paint("    |" + string(80, ' ') + "|", CYAN) << "\n";
    cout << paint("    |" + centerText("C L O U D E X I F Y", 80) + "|", CYAN) << "\n";
    cout << paint("    |" + string(80, ' ') + "|", CYAN) << "\n";
    cout << paint("    |", CYAN) << paint(centerText("S C H O L A R   C O M M A N D   C E N T E R", 80), PURPLE + BOLD) << paint("|", CYAN) << "\n";
    cout << paint("    |" + string(80, ' ') + "|", CYAN) << "\n";
    cout << paint("    |", CYAN) << paint(centerText("RECORDS // INSIGHTS // INTERVENTIONS // REPORTS", 80), WHITE) << paint("|", CYAN) << "\n";
    cout << paint("    |" + string(80, ' ') + "|", CYAN) << "\n";
    cout << paint("    +================================================================================+", CYAN) << "\n";
    cout << "\n" << paint("                 Academic operations and decision support - v2.0", GRAY) << "\n";
    pauseScreen();
}

int main() {
    initializeTerminal();
    loadStudentsFromFile(STUDENTS_FILE, false);
    showSplashScreen();

    while (true) {
        int passed = 0;
        int risk = 0;
        for (int i = 0; i < (int)students.size(); i++) {
            if (calculateStatus(students[i]) == "PASS") passed++;
            if (isAtRisk(students[i])) risk++;
        }

        printHeader("MISSION CONTROL // MAIN MENU");
        cout << "  Registry " << paint(to_string(students.size()), CYAN)
             << "  |  Passing " << paint(to_string(passed), GREEN)
             << "  |  Risk signals " << paint(to_string(risk), risk == 0 ? GREEN : RED) << "\n\n";
        menuItem("1", "Records Workspace", "Add, view, update, delete and sort");
        menuItem("2", "Student Discovery", "Search, report cards and cohort views");
        menuItem("3", "Analytics Lab", "Dashboard, interventions, merit and planning");
        menuItem("4", "Report Studio", "TXT and CSV deliverables");
        menuItem("5", "Data Center", "Save, backup, restore and audit trail");
        menuItem("6", "Quick Add Student", "Open enrollment form directly");
        menuItem("0", "Save & Exit", "Persist all records and close");
        int choice = readInteger("\nChoose: ", 0, 6);

        if (choice == 0) {
            saveStudentsToFile(STUDENTS_FILE, false);
            appendAudit("SESSION EXIT SAVE | " + to_string(students.size()) + " records");
            clearScreen();
            cout << "\n  " << paint("ACADEMIC DATA SAVED", GREEN + BOLD)
                 << " // Command Center session closed.\n\n";
            break;
        }
        if (choice == 1) openRecordsWorkspace();
        else if (choice == 2) openDiscoveryWorkspace();
        else if (choice == 3) openAnalyticsLab();
        else if (choice == 4) openReportsWorkspace();
        else if (choice == 5) openDataCenter();
        else addStudent();
    }

    return 0;
}
