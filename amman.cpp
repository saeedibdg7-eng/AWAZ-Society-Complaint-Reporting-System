#include <iostream>
#include <fstream>
#include <sstream>
#include <string>
#include <vector>
#include <algorithm>
#include <limits>
using namespace std;

// --- Shared Constants & Globals ---
const string FILE_NAME = "complaints.txt";
const string ADMIN_PASS = "awaz123";
const string CATEGORIES[] = {
    "Road", "Water", "Electricity", "Garbage", "Street Light", "Security", "Other"
};
const int NUM_CATS = 7;

// ======================================================
// AMMAN SAEED (01-135262-079) - Data Model & File I/O
// ======================================================
struct Complaint {
    int id = 0;
    string name;
    string category;
    string location;
    string description;
    string status = "Pending";
};

vector<Complaint> complaints;

// [Amman Saeed] Sanitizes user text so '|' and line breaks don't break complaints.txt
string cleanField(string s) {
    replace(s.begin(), s.end(), '|', '/');
    replace(s.begin(), s.end(), '\n', ' ');
    replace(s.begin(), s.end(), '\r', ' ');
    return s;
}

// [Amman Saeed] Generates the next sequential complaint ID starting above 1000
int nextId() {
    int maxId = 1000;
    for (int i = 0; i < (int)complaints.size(); i++) {
        if (complaints[i].id > maxId) maxId = complaints[i].id;
    }
    return maxId + 1;
}

// [Amman Saeed] Saves all complaints to complaints.txt
void saveToFile() {
    ofstream out(FILE_NAME);
    if (!out) {
        cout << "Could not save to " << FILE_NAME << "\n";
        return;
    }
    for (int i = 0; i < (int)complaints.size(); i++) {
        out << complaints[i].id << "|"
            << complaints[i].name << "|"
            << complaints[i].category << "|"
            << complaints[i].location << "|"
            << complaints[i].description << "|"
            << complaints[i].status << "\n";
    }
}

// [Amman Saeed] Loads saved complaints from complaints.txt on startup
void loadFromFile() {
    ifstream in(FILE_NAME);
    if (!in) return;

    complaints.clear();
    string line;
    while (getline(in, line)) {
        if (line.empty()) continue;
        stringstream ss(line);
        string idStr;
        Complaint c;
        try {
            if (!getline(ss, idStr, '|')) continue;
            c.id = stoi(idStr);
            if (getline(ss, c.name, '|') &&
                getline(ss, c.category, '|') &&
                getline(ss, c.location, '|') &&
                getline(ss, c.description, '|') &&
                getline(ss, c.status, '|')) {
                complaints.push_back(c);
            }
        }
        catch (...) {}
    }
}

// --- Shared UI & Lookup Helpers ---
int readInt(const string& prompt) {
    int value;
    while (true) {
        cout << prompt;
        if (cin >> value) {
            cin.ignore(numeric_limits<streamsize>::max(), '\n');
            return value;
        }
        cout << "Please enter a valid number!\n";
        cin.clear();
        cin.ignore(numeric_limits<streamsize>::max(), '\n');
    }
}

void printComplaint(const Complaint& c) {
    cout << "----------------------------------------\n";
    cout << "ID          : " << c.id << "\n";
    cout << "Name        : " << c.name << "\n";
    cout << "Category    : " << c.category << "\n";
    cout << "Location    : " << c.location << "\n";
    cout << "Description : " << c.description << "\n";
    cout << "Status      : " << c.status << "\n";
}

string chooseCategory() {
    for (int i = 0; i < NUM_CATS; i++) {
        cout << (i + 1) << ". " << CATEGORIES[i] << "\n";
    }
    int choice = readInt("Choose category (1-" + to_string(NUM_CATS) + "): ");
    if (choice >= 1 && choice <= NUM_CATS) return CATEGORIES[choice - 1];
    return "Other";
}

int findIndexById(int id) {
    for (int i = 0; i < (int)complaints.size(); i++) {
        if (complaints[i].id == id) return i;
    }
    return -1;
}

// ======================================================
// AMMAN SAEED (01-135262-079) - Registration & Viewing
// ======================================================
void registerComplaint() {
    Complaint c;
    c.id = nextId();
    c.status = "Pending";

    cout << "Your Name: ";
    getline(cin, c.name);
    c.name = cleanField(c.name);

    c.category = chooseCategory();

    cout << "Street / Location: ";
    getline(cin, c.location);
    c.location = cleanField(c.location);

    cout << "Description: ";
    getline(cin, c.description);
    c.description = cleanField(c.description);

    if (c.name.empty() || c.location.empty() || c.description.empty()) {
        cout << "All fields are required!\n";
        return;
    }

    complaints.push_back(c);
    saveToFile();
    cout << "Complaint registered! Your ID is: " << c.id << "\n";
}

void viewComplaints() {
    if (complaints.empty()) {
        cout << "No complaints found.\n";
        return;
    }
    for (int i = 0; i < (int)complaints.size(); i++) {
        printComplaint(complaints[i]);
    }
}

// ======================================================
// HASSAM HAIDER (01-135262-034) - Search, Tracking, Admin & Reporting
// ======================================================

// [Hassam Haider] Multi-mode search by ID, category, or location keyword
void searchComplaints() {
    cout << "1. Search by ID\n2. Search by Category\n3. Search by Location\n";
    int mode = readInt("Choice: ");

    if (mode == 1) {
        int id = readInt("Enter ID: ");
        int idx = findIndexById(id);
        if (idx == -1) cout << "Not found.\n";
        else printComplaint(complaints[idx]);
    }
    else if (mode == 2) {
        string cat = chooseCategory();
        bool found = false;
        for (int i = 0; i < (int)complaints.size(); i++) {
            if (complaints[i].category == cat) {
                printComplaint(complaints[i]);
                found = true;
            }
        }
        if (!found) cout << "No complaints in this category.\n";
    }
    else if (mode == 3) {
        string loc;
        cout << "Enter location keyword: ";
        getline(cin, loc);
        bool found = false;
        for (int i = 0; i < (int)complaints.size(); i++) {
            if (!loc.empty() && complaints[i].location.find(loc) != string::npos) {
                printComplaint(complaints[i]);
                found = true;
            }
        }
        if (!found) cout << "No matching location found.\n";
    }
    else {
        cout << "Invalid choice.\n";
    }
}

// [Hassam Haider] Tracks complaint status by ID
void trackStatus() {
    int id = readInt("Enter Complaint ID to track: ");
    int idx = findIndexById(id);
    if (idx == -1) cout << "Complaint ID not found.\n";
    else cout << "ID #" << complaints[idx].id << " (" << complaints[idx].category
        << ") -> Status: " << complaints[idx].status << "\n";
}

// [Hassam Haider] Generates status and category summary report
void showReport() {
    int pending = 0, progress = 0, solved = 0;
    for (int i = 0; i < (int)complaints.size(); i++) {
        if (complaints[i].status == "Pending") pending++;
        else if (complaints[i].status == "In Progress") progress++;
        else if (complaints[i].status == "Solved") solved++;
    }

    cout << "\n=== STATUS REPORT ===\n";
    cout << "Total       : " << complaints.size() << "\n";
    cout << "Pending     : " << pending << "\n";
    cout << "In Progress : " << progress << "\n";
    cout << "Solved      : " << solved << "\n";

    cout << "\n=== CATEGORY REPORT ===\n";
    for (int c = 0; c < NUM_CATS; c++) {
        int count = 0;
        for (int i = 0; i < (int)complaints.size(); i++) {
            if (complaints[i].category == CATEGORIES[c]) count++;
        }
        cout << CATEGORIES[c] << " : " << count << "\n";
    }
}

// [Hassam Haider] Password-protected admin panel for status updates, editing, deletion, and reports
void adminMenu() {
    string pass;
    cout << "Enter admin password: ";
    getline(cin, pass);
    if (pass != ADMIN_PASS) {
        cout << "Wrong password!\n";
        return;
    }

    int choice = 0;
    do {
        cout << "\n--- ADMIN MENU ---\n";
        cout << "1. Update Status\n";
        cout << "2. Edit Complaint\n";
        cout << "3. Delete Complaint\n";
        cout << "4. View Report\n";
        cout << "5. Back\n";
        choice = readInt("Choice: ");

        if (choice == 1) {
            int id = readInt("Complaint ID: ");
            int idx = findIndexById(id);
            if (idx == -1) { cout << "Not found.\n"; continue; }
            int st = readInt("1. Pending  2. In Progress  3. Solved : ");
            if (st == 1) complaints[idx].status = "Pending";
            else if (st == 2) complaints[idx].status = "In Progress";
            else if (st == 3) complaints[idx].status = "Solved";
            else { cout << "Invalid status.\n"; continue; }
            saveToFile();
            cout << "Status updated.\n";
        }
        else if (choice == 2) {
            int id = readInt("Complaint ID: ");
            int idx = findIndexById(id);
            if (idx == -1) { cout << "Not found.\n"; continue; }
            cout << "New Name: ";
            getline(cin, complaints[idx].name);
            complaints[idx].name = cleanField(complaints[idx].name);
            complaints[idx].category = chooseCategory();
            cout << "New Location: ";
            getline(cin, complaints[idx].location);
            complaints[idx].location = cleanField(complaints[idx].location);
            cout << "New Description: ";
            getline(cin, complaints[idx].description);
            complaints[idx].description = cleanField(complaints[idx].description);
            saveToFile();
            cout << "Complaint updated.\n";
        }
        else if (choice == 3) {
            int id = readInt("Complaint ID to delete: ");
            int idx = findIndexById(id);
            if (idx == -1) { cout << "Not found.\n"; continue; }
            complaints.erase(complaints.begin() + idx);
            saveToFile();
            cout << "Complaint deleted.\n";
        }
        else if (choice == 4) {
            showReport();
        }
    } while (choice != 5);
}

// --- Program Entry Point ---
int main() {
    loadFromFile();

    int choice = 0;
    do {
        cout << "\n=== AWAZ COMPLAINT SYSTEM ===\n";
        cout << "1. Register Complaint\n";
        cout << "2. View All Complaints\n";
        cout << "3. Search Complaints\n";
        cout << "4. Track Status by ID\n";
        cout << "5. Admin Panel\n";
        cout << "6. Exit\n";
        choice = readInt("Enter choice: ");

        if (choice == 1) registerComplaint();
        else if (choice == 2) viewComplaints();
        else if (choice == 3) searchComplaints();
        else if (choice == 4) trackStatus();
        else if (choice == 5) adminMenu();
        else if (choice == 6) cout << "Goodbye!\n";
        else cout << "Invalid choice!\n";
    } while (choice != 6);

    return 0;
}