#include <iostream>
#include <fstream>
#include <string>
#include <vector>
#include <map>
#include <iomanip>
#include <sstream>
#include <ctime>
#include <algorithm>
#include <limits>

using namespace std;

const string STUDENT_FILE = "students.txt";
const string ATTEND_FILE = "attendance.txt";
const char DELIM = '|';

// Utility: get today's date YYYY-MM-DD
string todayDate() {
    time_t t = time(nullptr);
    tm *lt = localtime(&t);
    char buf[11];
    snprintf(buf, sizeof(buf), "%04d-%02d-%02d",
             lt->tm_year + 1900, lt->tm_mon + 1, lt->tm_mday);
    return string(buf);
}

struct StudentProfile {
    int id;
    string name;
    string dob;
    string address;
    string year;
    double cgpa;
};

struct AttendanceRecord {
    int id;
    string subject;
    string date;
    string status;
};

// Trim helpers
static inline void trim(string &s) {
    while (!s.empty() && isspace(s.front())) s.erase(s.begin());
    while (!s.empty() && isspace(s.back())) s.pop_back();
}

// Load student profiles
vector<StudentProfile> loadProfiles() {
    vector<StudentProfile> v;
    ifstream ifs(STUDENT_FILE);
    if (!ifs.is_open()) return v;

    string line;
    while (getline(ifs, line)) {
        if (line.empty()) continue;

        stringstream ss(line);
        StudentProfile p;
        string field;

        if (!getline(ss, field, DELIM)) continue;
        trim(field);
        try { p.id = stoi(field); } catch (...) { continue; }

        getline(ss, p.name, DELIM); trim(p.name);
        getline(ss, p.dob, DELIM); trim(p.dob);
        getline(ss, p.address, DELIM); trim(p.address);
        getline(ss, p.year, DELIM); trim(p.year);

        if (!getline(ss, field, DELIM)) field = "0";
        trim(field);
        try { p.cgpa = stod(field); } catch (...) { p.cgpa = 0; }

        v.push_back(p);
    }
    return v;
}

bool appendProfile(const StudentProfile &p) {
    ofstream ofs(STUDENT_FILE, ios::app);
    if (!ofs.is_open()) return false;

    ofs << p.id << DELIM
        << p.name << DELIM
        << p.dob << DELIM
        << p.address << DELIM
        << p.year << DELIM
        << fixed << setprecision(2) << p.cgpa << DELIM << "\n";

    return true;
}

// Attendance load/save
vector<AttendanceRecord> loadAttendance() {
    vector<AttendanceRecord> v;
    ifstream ifs(ATTEND_FILE);
    if (!ifs.is_open()) return v;

    string line;
    while (getline(ifs, line)) {
        if (line.empty()) continue;

        stringstream ss(line);
        AttendanceRecord r;
        string field;

        if (!getline(ss, field, DELIM)) continue;
        trim(field);
        try { r.id = stoi(field); } catch (...) { continue; }

        getline(ss, r.subject, DELIM); trim(r.subject);
        getline(ss, r.date, DELIM); trim(r.date);
        getline(ss, r.status, DELIM); trim(r.status);

        v.push_back(r);
    }
    return v;
}

bool appendAttendance(const AttendanceRecord &r) {
    ofstream ofs(ATTEND_FILE, ios::app);
    if (!ofs.is_open()) return false;

    ofs << r.id << DELIM
        << r.subject << DELIM
        << r.date << DELIM
        << r.status << DELIM << "\n";

    return true;
}

bool rewriteAttendance(const vector<AttendanceRecord> &v) {
    ofstream ofs(ATTEND_FILE, ios::trunc);
    if (!ofs.is_open()) return false;

    for (const auto &r : v) {
        ofs << r.id << DELIM
            << r.subject << DELIM
            << r.date << DELIM
            << r.status << DELIM << "\n";
    }
    return true;
}

int findProfileIndex(const vector<StudentProfile> &v, int id) {
    for (int i = 0; i < (int)v.size(); i++)
        if (v[i].id == id) return i;
    return -1;
}

// Add student
void addStudentProfile() {
    StudentProfile p;
    cout << "Enter Admission ID: ";
    cin >> p.id;
    cin.ignore(numeric_limits<streamsize>::max(), '\n');

    cout << "Full Name: ";
    getline(cin, p.name);

    cout << "DOB (YYYY-MM-DD): ";
    getline(cin, p.dob);

    cout << "Address: ";
    getline(cin, p.address);

    cout << "Year of Study: ";
    getline(cin, p.year);

    cout << "CGPA: ";
    cin >> p.cgpa;

    auto profiles = loadProfiles();
    if (findProfileIndex(profiles, p.id) != -1) {
        cout << "Student ID already exists.\n";
        return;
    }

    appendProfile(p);
    cout << "Student added.\n";
}

// View student + attendance
void viewStudentDetails() {
    cout << "Enter Admission ID: ";
    int id;
    cin >> id;

    auto profiles = loadProfiles();
    int idx = findProfileIndex(profiles, id);
    if (idx == -1) {
        cout << "Not found.\n";
        return;
    }

    StudentProfile &p = profiles[idx];
    cout << "\n--- PROFILE ---\n";
    cout << "ID: " << p.id << "\nName: " << p.name
         << "\nDOB: " << p.dob << "\nAddress: " << p.address
         << "\nYear: " << p.year << "\nCGPA: " << p.cgpa << "\n";

    auto recs = loadAttendance();
    int total = 0, present = 0;

    for (auto &r : recs) {
        if (r.id == id) {
            total++;
            string s = r.status;
            transform(s.begin(), s.end(), s.begin(), ::tolower);
            if (s == "present") present++;
        }
    }

    cout << "\n--- ATTENDANCE ---\n";
    if (total == 0)
        cout << "No records.\n";
    else
        cout << "Total: " << total << "  Present: " << present
             << "  (" << (present * 100.0 / total) << "%)\n";
}

// Take today's attendance
void takeAttendanceToday() {
    auto profiles = loadProfiles();
    if (profiles.empty()) { cout << "No students.\n"; return; }

    cin.ignore(numeric_limits<streamsize>::max(), '\n');
    string subject;
    cout << "Subject: ";
    getline(cin, subject);

    string date = todayDate();

    for (auto &p : profiles) {
        char c;
        cout << "Is " << p.name << " present? (y/n): ";
        cin >> c;

        AttendanceRecord r;
        r.id = p.id;
        r.subject = subject;
        r.date = date;
        r.status = (c == 'y' || c == 'Y') ? "Present" : "Absent";

        appendAttendance(r);
    }

    cout << "Attendance saved.\n";
}

// Past attendance
void addPastAttendanceForAll() {
    auto profiles = loadProfiles();
    if (profiles.empty()) { cout << "No students.\n"; return; }

    cin.ignore(numeric_limits<streamsize>::max(), '\n');

    string subject, date;
    cout << "Subject: ";
    getline(cin, subject);

    cout << "Date (YYYY-MM-DD): ";
    getline(cin, date);

    for (auto &p : profiles) {
        char c;
        cout << "Was " << p.name << " present? (y/n): ";
        cin >> c;

        AttendanceRecord r;
        r.id = p.id;
        r.subject = subject;
        r.date = date;
        r.status = (c == 'y' || c == 'Y') ? "Present" : "Absent";

        appendAttendance(r);
    }

    cout << "Past attendance saved.\n";
}

// List all
void listAllStudents() {
    auto p = loadProfiles();
    if (p.empty()) { cout << "No students.\n"; return; }

    cout << left << setw(8) << "ID"
         << setw(25) << "Name"
         << setw(12) << "Year"
         << setw(8) << "CGPA" << "\n";

    for (auto &s : p) {
        cout << left << setw(8) << s.id
             << setw(25) << s.name
             << setw(12) << s.year
             << setw(8) << s.cgpa << "\n";
    }
}

// Delete
void deleteStudentByID() {
    cout << "Enter ID: ";
    int id; cin >> id;

    auto profiles = loadProfiles();
    int idx = findProfileIndex(profiles, id);

    if (idx == -1) { cout << "Not found.\n"; return; }

    profiles.erase(profiles.begin() + idx);

    ofstream ofs(STUDENT_FILE, ios::trunc);
    for (auto &p : profiles)
        appendProfile(p);

    auto recs = loadAttendance();
    vector<AttendanceRecord> keep;
    for (auto &r : recs)
        if (r.id != id) keep.push_back(r);

    rewriteAttendance(keep);

    cout << "Deleted.\n";
}

// View all attendance
void viewAttendanceReportAll() {
    auto prof = loadProfiles();
    auto recs = loadAttendance();

    map<int, pair<int, int>> mp;

    for (auto &r : recs) {
        mp[r.id].first++;
        string s = r.status;
        transform(s.begin(), s.end(), s.begin(), ::tolower);
        if (s == "present") mp[r.id].second++;
    }

    cout << left << setw(8) << "ID"
         << setw(25) << "Name"
         << setw(12) << "Total"
         << setw(12) << "Present"
         << setw(12) << "Percent" << "\n";

    for (auto &p : prof) {
        int t = mp[p.id].first;
        int pr = mp[p.id].second;
        double per = (t == 0 ? 0 : pr * 100.0 / t);

        cout << left << setw(8) << p.id
             << setw(25) << p.name
             << setw(12) << t
             << setw(12) << pr
             << setw(12) << per << "\n";
    }
}

// Menu
void showMenu() {
    cout << "\n=== STUDENT MANAGEMENT SYSTEM ===\n"
         << "1. Add Student\n"
         << "2. Take Today's Attendance\n"
         << "3. Add Past Attendance\n"
         << "4. View Student Details\n"
         << "5. List All Students\n"
         << "6. Attendance Report (All)\n"
         << "7. Delete Student\n"
         << "8. Exit\n"
         << "Choice: ";
}

int main() {
    int ch;

    do {
        showMenu();
        cin >> ch;

        switch (ch) {
            case 1: addStudentProfile(); break;
            case 2: takeAttendanceToday(); break;
            case 3: addPastAttendanceForAll(); break;
            case 4: viewStudentDetails(); break;
            case 5: listAllStudents(); break;
            case 6: viewAttendanceReportAll(); break;
            case 7: deleteStudentByID(); break;
            case 8: cout << "Exit.\n"; break;
            default: cout << "Invalid.\n"; break;
        }
    } while (ch != 8);

    return 0;
}