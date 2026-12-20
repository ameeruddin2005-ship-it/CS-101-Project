#ifndef A_COMMON_H
#define A_COMMON_H
#include "common.h"

using namespace std;

long long simpleHash (string text) {
    long long hash = 7;
    for (int i = 0; i <(int) text.length(); i++) {
        hash = hash * 31 + text[i];
        if (hash < 0) {
            hash = -hash;
        }
    }
    return (hash % 9000000000) + + 100000000;
}

bool isRegNoTaken(User users[], int userCount, string regNo) {
    for (int i = 0; i < userCount; i++) {
        if (users[i].regNo == regNo) {
            return true;
        }
    }
    return false;
}

bool isPasswordValid(string pass, string confirm) {
    return (int)pass.length() >= 6 && pass == confirm;
}

void saveUsers(User users[], int userCount) {
    ofstream out("users.txt");
    for (int i = 0; i < userCount; i++) {
        std::cout << users[i].regNo << SEP
            << users[i].name << SEP
            << users[i].passwordHash << SEP
            << users[i].role << "\n";
    }
    out.close();
}

void loadUsers(User users[], int& userCount) {
    userCount = 0;
    ifstream in("users.txt");
    string line;

    while (getline(in, line) && userCount < MAX_USERS) {
        if (line.empty()) continue;

        size_t p1 = line.find(SEP);
        size_t p2 = (p1 == string::npos) ? string::npos : line.find(SEP, p1 + 1);
        size_t p3 = (p2 == string::npos) ? string::npos : line.find(SEP, p2 + 1);
        if (p1 == string::npos || p2 == string::npos || p3 == string::npos) continue;

        users[userCount].regNo = line.substr(0, p1);
        users[userCount].name = line.substr(p1 + 1, p2 - p1 - 1);
        users[userCount].passwordHash = stoll(line.substr(p2 + 1, p3 - p2 - 1));
        users[userCount].role = line.substr(p3 + 1);
        userCount++;
    }
    in.close();
}

// Registers a new Student account, checks duplicate IDs and password rules, and saves to users.txt
void registerUser(User users[], int& userCount) {
    // Prevent writing past the fixed-size users array
    if (isFull(userCount, MAX_USERS)) {
        std::cout << "User limit reached.\n";
        return;
    }

    string name = readLine("Enter full name: ");
    string regNo = readLine("Enter registration number: ");

    // Make sure no two accounts share the same registration number
    if (isRegNoTaken(users, userCount, regNo)) {
        std::cout << "Registration number is already taken.\n";
        return;
    }

    string pass = readLine("Enter password (min 6 chars): ");
    string confirm = readLine("Confirm password: ");

    // Check minimum length (6) and matching passwords before hashing
    if (!isPasswordValid(pass, confirm)) {
        std::cout << "Password must be at least 6 characters and match confirmation.\n";
        return;
    }

    User u;
    u.regNo = regNo;
    u.name = name;
    // Store only the hashed number, never the plain-text password
    u.passwordHash = simpleHash(pass);
    u.role = "Student";

    // Place the new user at index userCount, then increase userCount by 1
    users[userCount] = u;
    userCount++;
    saveUsers(users, userCount);
    std::cout << "Registration successful! Role assigned: Student.\n";
}

// Checks login credentials up to 3 tries; returns matching index in users[], or -1 if login fails
int loginUser(User users[], int userCount) {
    int attempts = 0;

    while (attempts < 3) {
        string regNo = readLine("Registration No: ");
        string pass = readLine("Password: ");
        // Hash the typed password using the same function used during registration
        long long h = simpleHash(pass);

        // Linear search through all loaded users
        for (int i = 0; i < userCount; i++) {
            if (users[i].regNo == regNo && users[i].passwordHash == h) {
                std::cout << "Welcome, " << users[i].name << " (" << users[i].role << ")!\n";
                return i;
            }
        }

        attempts++;
        std::cout << "Invalid login. Attempts left: " << (3 - attempts) << "\n";
    }

    std::cout << "Too many failed login attempts.\n";
    // -1 is a standard sentinel value meaning "not found / login failed" (since array indices start at 0)
    return -1;
}

// Displays every registered user in the system (without showing password hashes)
void viewAllUsers(User users[], int userCount) {
    cout << "\n--- Registered Users (" << userCount << ") ---\n";
    for (int i = 0; i < userCount; i++) {
        cout << (i + 1) << ". Reg No: " << users[i].regNo
             << " | Name: " << users[i].name
             << " | Role: " << users[i].role << "\n";
    }
}

// Removes a non-admin user by registration number and shifts remaining elements left
void removeUser(User users[], int& userCount) {
    string targetRegNo = readLine("Enter Registration No to remove: ");

    for (int i = 0; i < userCount; i++) {
        if (users[i].regNo == targetRegNo) {
            // Prevent deleting the built-in Admin account
            if (users[i].role == "Admin") {
                cout << "Cannot remove an Admin account.\n";
                return;
            }

            // Shift elements after index i one slot to the left to close the gap in the array
            for (int j = i; j < userCount - 1; j++) {
                users[j] = users[j + 1];
            }
            // Decrease userCount because one record was removed
            userCount--;
            saveUsers(users, userCount);
            cout << "User removed successfully.\n";
            return;
        }
    } 
    cout << "User with Registration No " << targetRegNo << " not found.\n";
}

// Searches users[] for regNo and returns its array index, or -1 if not found
int findUserIndex(User users[], int userCount, string regNo) {
    for (int i = 0; i < userCount; i++) {
        if (users[i].regNo == regNo) {
            return i;
        }
    }
    return -1;
}

// Lets a logged-in user verify their old password and set a new hashed password
void changePassword(User users[], int userCount, int userIdx) {
    // Bounds check ensures userIdx points to a valid element in users[]
    if (userIdx < 0 || userIdx >= userCount) {
        cout << "Invalid user session.\n";
        return;
    }

    string currentPass = readLine("Enter current password: ");
    if (simpleHash(currentPass) != users[userIdx].passwordHash) {
        cout << "Current password is incorrect.\n";
        return;
    }

    string newPass = readLine("Enter new password (min 6 chars): ");
    string confirmPass = readLine("Confirm new password: ");

    if (!isPasswordValid(newPass, confirmPass)) {
        cout << "New password must be at least 6 characters and match confirmation.\n";
        return;
    }
}
// Lets an Admin upgrade a Student account to "Security" or "Admin" and persist to users.txt
void promoteToStaff(User users[], int userCount) {
    string targetRegNo = readLine("Enter Registration No to update role: ");
    int idx = findUserIndex(users, userCount, targetRegNo);

    if (idx == -1) {
        cout << "User not found.\n";
        return;
    }

    cout << "1. Student\n2. Security\n3. Admin\n";
    int choice = readInt("Select new role (1-3): ", 1, 3);
    string roles[3] = {"Student", "Security", "Admin"};
    users[idx].role = roles[choice - 1];
    saveUsers(users, userCount);
    cout << "Updated " << users[idx].regNo << " to role: " << users[idx].role << "\n";
}

// Prints the menu options available to a logged-in Student (const& avoids copying the struct)
void printStudentMenu(const User& currentUser) {
    cout << "\n=== Student Menu (" << currentUser.name << ") ===\n";
    cout << "1. Report Lost Item\n2. Report Found Item\n3. View All Items\n";
    cout << "4. Search by Keyword\n5. Search by Category\n6. Match Lost Item\n";
    cout << "7. Submit Claim\n8. View My Claims\n9. View Notifications\n";
    cout << "10. Mark Notifications Read\n11. Change Password\n0. Logout\n";
}
// Returns true if at least one Admin account remains (optionally ignoring excludeRegNo)
bool hasAdminAccount(User users[], int userCount, string excludeRegNo) {
    for (int i = 0; i < userCount; i++) {
        if (users[i].role == "Admin" && users[i].regNo != excludeRegNo) {
            return true;
        }
    }
    return false;
}

void createDefaultAdmin(User users[], int& userCount) {
    if (userCount == 0 && !isFull(userCount, MAX_USERS)) {
        users[0].regNo = "ADMIN-01";
        users[0].name = "System Admin";
        users[0].passwordHash = simpleHash("admin123");
        users[0].role = "Admin";
        userCount = 1;
        saveUsers(users, userCount);
        cout << "[Info] Default Admin created -> Reg No: ADMIN-01 | Pass: admin123\n";
    }
}

#endif