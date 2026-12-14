long long simpleHash (string text) {
    long long hash = 7;
    for (int i = 0; i <(int) text.length(); i++) {
        hash = hash * 31 + text[i];
        if (hash < 0) {
            hash = -hash;
        }
    }
    return (hash % 9000000000) + + 100000000
}
bool isRegNoTaken(User users[], int userCount, string regNo);
bool isPasswordValid(string pass, string confirm); 
void saveUsers(User users[],int user count);
void loadUsers (User users[], int& userCount);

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
        out << users[i].regNo << SEP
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
