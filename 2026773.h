#ifndef I_COMMON_H
#define I_COMMON_H
#include "common.h"

void saveClaims(Claim claims[], int claimCount) {
    ofstream out("claims.txt");
    for (int i = 0; i < claimCount; i++) {
        out << claims[i].claimId << SEP
            << claims[i].itemId << SEP
            << claims[i].claimantRegNo << SEP
            << claims[i].proof << SEP
            << claims[i].status << SEP
            << claims[i].staffRegNo << SEP
            << claims[i].date << "\n";
    }
    out.close();
}

void loadClaims(Claim claims[], int& claimCount) {
    claimCount = 0;
    ifstream in("claims.txt");
    string line;
    while (getline(in, line) && claimCount < MAX_CLAIMS) {
        if (line.empty()) continue;
        string p[7];
        size_t pos = 0;
        int idx = 0;
        while (idx < 6) {
            size_t next = line.find(SEP, pos);
            if (next == string::npos) break;
            p[idx++] = line.substr(pos, next - pos);
            pos = next + 1;
        }
        p[6] = line.substr(pos);
        if (idx < 6) continue;

        claims[claimCount].claimId = p[0];
        claims[claimCount].itemId = p[1];
        claims[claimCount].claimantRegNo = p[2];
        claims[claimCount].proof = p[3];
        claims[claimCount].status = p[4];
        claims[claimCount].staffRegNo = p[5];
        claims[claimCount].date = p[6];
        claimCount++;
    }
    in.close();
}

string inputClaimProof() {
    return readLine("Describe the item and state what makes it uniquely yours: ");
}

void submitClaim(Claim claims[], int& claimCount, Item items[], int itemCount, string claimantRegNo) {
    if (isFull(claimCount, MAX_CLAIMS)) {
        cout << "Claims storage full.\n";
        return;
    }
    string itemId = readLine("Enter Found Item ID to claim: ");
    bool foundOpen = false;
    for (int i = 0; i < itemCount; i++) {
        if (items[i].id == itemId && items[i].type == "Found" && items[i].status == "Open") {
            foundOpen = true;
            break;
        }
    }
    if (!foundOpen) {
        cout << "Open found item with that ID not found.\n";
        return;
    }

    string proof = inputClaimProof();
    string date = readLine("Today's date (DD/MM/YYYY): ");
    if (!isValidDate(date)) date = "07/12/2026";

    Claim c;
    c.claimId = "CLM-" + to_string(1001 + claimCount);
    c.itemId = itemId;
    c.claimantRegNo = claimantRegNo;
    c.proof = proof;
    c.status = "Pending";
    c.staffRegNo = "N/A";
    c.date = date;

    claims[claimCount++] = c;
    saveClaims(claims, claimCount);
    cout << "Claim submitted (" << c.claimId << "). Awaiting staff verification.\n";
}

void viewPendingClaims(Claim claims[], int claimCount) {
    cout << "\n--- Pending Claims ---\n";
    bool any = false;
    for (int i = 0; i < claimCount; i++) {
        if (claims[i].status == "Pending") {
            any = true;
            cout << claims[i].claimId << " | Item: " << claims[i].itemId
                 << " | By: " << claims[i].claimantRegNo
                 << " | Proof: " << claims[i].proof << "\n";
        }
    }
    if (!any) cout << "No pending claims.\n";
}

void markAsReturned(Item items[], int itemCount, string itemId,
                    Notification notifs[], int& notifCount, string receiverRegNo,
                    string returnDate) {
    for (int i = 0; i < itemCount; i++) {
        if (items[i].id == itemId) {
            items[i].status = "Returned";
            saveItems(items, itemCount);
            createNotification(notifs, notifCount, receiverRegNo,
                               "Your claim for item " + itemId + " was APPROVED and marked Returned on " + returnDate + ".",
                              returnDate);
            return;
        }
    }
}

void reviewClaim(Claim claims[], int claimCount, Item items[], int itemCount,
                 Notification notifs[], int& notifCount, string staffRegNo) {
    string claimId = readLine("Enter Claim ID to review: ");
    for (int i = 0; i < claimCount; i++) {
        if (claims[i].claimId == claimId && claims[i].status == "Pending") {
            for (int j = 0; j < itemCount; j++) {
                if (items[j].id == claims[i].itemId) {
                    cout << "Item: " << items[j].name << " | Secret Detail: " << items[j].secretDetail << "\n";
                    cout << "Claimant Proof: " << claims[i].proof << "\n";
                }
            }
            int decision = readInt("1. Approve\n2. Reject\nChoice: ", 1, 2);
            claims[i].staffRegNo = staffRegNo;
            if (decision == 1) {
                claims[i].status = "Approved";
                string retDate = readLine("Return date (DD/MM/YYYY): ");
                if (!isValidDate(retDate)) retDate = claims[i].date;
                markAsReturned(items, itemCount, claims[i].itemId, notifs, notifCount,
                               claims[i].claimantRegNo, retDate);
                cout << "Claim approved and item marked Returned.\n";
            } else {
                claims[i].status = "Rejected";
                createNotification(notifs, notifCount, claims[i].claimantRegNo,
                                   "Your claim for item " + claims[i].itemId + " was REJECTED.",
                                   claims[i].date);
                cout << "Claim rejected.\n";
            }
            saveClaims(claims, claimCount);
            return;
        }
    }
    cout << "Pending claim not found.\n";
}

void viewAllUsers(User users[], int userCount) {
    cout << "\n--- Registered Users ---\n";
    for (int i = 0; i < userCount; i++) {
        cout << (i + 1) << ". " << users[i].regNo << " | " << users[i].name << " | Role: " << users[i].role << "\n";
    }
}

void addStaff(User users[], int& userCount) {
    if (isFull(userCount, MAX_USERS)) { cout << "User limit reached.\n"; return; }
    string name = readLine("Security Officer name: ");
    string regNo = readLine("Security Officer Reg No: ");
    if (isRegNoTaken(users, userCount, regNo)) { cout << "Registration number already exists.\n"; return; }
    string pass = readLine("Set temporary password (min 6 chars): ");
    if (!isPasswordValid(pass, pass)) { cout << "Password must be at least 6 characters.\n"; return; }
    users[userCount++] = {regNo, name, simpleHash(pass), "Security"};
    saveUsers(users, userCount);
    cout << "Security Officer account created.\n";
}

void deleteUser(User users[], int& userCount) {
    string regNo = readLine("Enter Registration No to delete: ");
    for (int i = 0; i < userCount; i++) {
        if (users[i].regNo == regNo) {
            for (int j = i; j < userCount - 1; j++) users[j] = users[j + 1];
            userCount--;
            saveUsers(users, userCount);
            cout << "User deleted.\n";
            return;
        }
    }
    cout << "User not found.\n";
}

void archiveItem(Item items[], int itemCount) {
    string id = readLine("Enter Item ID to archive: ");
    for (int i = 0; i < itemCount; i++) {
        if (items[i].id == id) { items[i].status = "Archived"; saveItems(items, itemCount); cout << "Item archived.\n"; return; }
    }
    cout << "Item not found.\n";
}

void archiveOldItems(Item items[], int itemCount, string currentDate) {
    long long todaySerial = dateToSerialDays(currentDate);
    int archived = 0;
    for (int i = 0; i < itemCount; i++) {
        if (items[i].status == "Open" && (todaySerial - dateToSerialDays(items[i].date)) > 90) {
            items[i].status = "Archived";
            archived++;
        }
    }
    if (archived > 0) saveItems(items, itemCount);
    cout << archived << " item(s) older than 90 days archived.\n";
}

void backupData(User users[], int userCount, Item items[], int itemCount,
                Claim claims[], int claimCount, Notification notifs[], int notifCount) {
    saveUsers(users, userCount); saveItems(items, itemCount); saveClaims(claims, claimCount); saveNotifications(notifs, notifCount);
    system("cp users.txt items.txt claims.txt notifications.txt backup/ 2>/dev/null || copy *.txt backup\\ >nul 2>&1");
    cout << "Backup completed in 'backup' folder.\n";
}

void countByStatus(Item items[], int itemCount, int& lostCnt, int& foundCnt, int& returnedCnt, int& openCnt) {
    lostCnt = foundCnt = returnedCnt = openCnt = 0;
    for (int i = 0; i < itemCount; i++) {
        if (items[i].type == "Lost") lostCnt++;
        if (items[i].type == "Found") foundCnt++;
        if (items[i].status == "Returned") returnedCnt++;
        if (items[i].status == "Open") openCnt++;
    }
}

double calculateRecoveryRate(int returnedCnt, int lostCnt) {
    return (lostCnt <= 0) ? 0.0 : ((double)returnedCnt / (double)lostCnt) * 100.0;
}

string mostCommonCategory(Item items[], int itemCount) {
    string cats[5] = {"Electronics", "ID & Cards", "Bags & Wallets", "Books & Stationery", "Keys & Accessories"};
    int counts[5] = {0};
    for (int i = 0; i < itemCount; i++) {
        for (int c = 0; c < 5; c++) if (items[i].category == cats[c]) counts[c]++;
    }
    int best = 0;
    for (int c = 1; c < 5; c++) if (counts[c] > counts[best]) best = c;
    return cats[best];
}

void printBarChart(string label, int value, int maxValue) {
    int bars = (maxValue > 0) ? ((value * 25) / maxValue) : 0;
    cout << left << setw(15) << label << " | " << string(bars, '*') << " (" << value << ")\n";
}

void exportReport(Item items[], int itemCount) {
    int lostCnt, foundCnt, returnedCnt, openCnt;
    countByStatus(items, itemCount, lostCnt, foundCnt, returnedCnt, openCnt);
    ofstream out("report.txt");
    out << "Lost: " << lostCnt << " | Found: " << foundCnt << " | Open: " << openCnt << " | Returned: " << returnedCnt
        << " | Recovery Rate: " << fixed << setprecision(1) << calculateRecoveryRate(returnedCnt, lostCnt) << "%\n";
    out.close();
    cout << "Statistics exported to report.txt.\n";
}

void showStatistics(Item items[], int itemCount) {
    int lostCnt, foundCnt, returnedCnt, openCnt;
    countByStatus(items, itemCount, lostCnt, foundCnt, returnedCnt, openCnt);
    int maxVal = max({lostCnt, foundCnt, openCnt, returnedCnt, 1});
    printBarChart("Lost", lostCnt, maxVal);
    printBarChart("Found", foundCnt, maxVal);
    printBarChart("Open", openCnt, maxVal);
    printBarChart("Returned", returnedCnt, maxVal);
}

void saveAll(User users[], int userCount, Item items[], int itemCount,
             Claim claims[], int claimCount, Notification notifs[], int notifCount) {
    saveUsers(users, userCount); saveItems(items, itemCount); saveClaims(claims, claimCount); saveNotifications(notifs, notifCount);
}

void addNewItem(Item items[], int& itemCount, string type, string reporterRegNo, Notification notifs[], int& notifCount) {
    if (isFull(itemCount, MAX_ITEMS)) { cout << "Item limit reached.\n"; return; }
    Item item;
    item.id = (type == "Lost" ? "LST-" : "FND-") + to_string(1001 + itemCount);
    item.type = type;
    inputItemDetails(item.name, item.description, item.colour);
    item.category = chooseCategory(item.description);
    item.location = chooseLocation();
    do { item.date = readLine("Enter date (DD/MM/YYYY): "); } while (!isValidDate(item.date));
    item.reporterRegNo = reporterRegNo;
    item.status = "Open";
    if (type == "Found") { item.storageLoc = inputStorageLocation(); item.secretDetail = inputSecretDetail(); }
    else { item.storageLoc = "N/A"; item.secretDetail = "N/A"; }
    items[itemCount++] = item;
    saveItems(items, itemCount);
    runMatchingForItem(item, items, itemCount, notifs, notifCount);
}

void showMenuByRole(int loggedIdx, User users[], int& userCount, Item items[], int& itemCount,
                  Claim claims[], int& claimCount, Notification notifs[], int& notifCount) {
    string role = users[loggedIdx].role, regNo = users[loggedIdx].regNo;
    while (true) {
        cout << "\n=== " << role << " Menu ===\n";
        if (role == "Student") {
            cout << "1. Report Lost  2. Report Found  3. Search  4. Claim  5. Notifications  0. Logout\n";
            int ch = readInt("Choice: ", 0, 5);
            if (ch == 0) break;
            if (ch == 1) addNewItem(items, itemCount, "Lost", regNo, notifs, notifCount);
            else if (ch == 2) addNewItem(items, itemCount, "Found", regNo, notifs, notifCount);
            else if (ch == 3) searchByKeyword(items, itemCount);
            else if (ch == 4) submitClaim(claims, claimCount, items, itemCount, regNo);
            else if (ch == 5) { showNotifications(notifs, notifCount, regNo); markAllRead(notifs, notifCount, regNo); }
        } else {
            cout << "1. Pending Claims  2. Review Claim  3. Stats  4. Export  5. Backup  0. Logout\n";
            int ch = readInt("Choice: ", 0, 5);
            if (ch == 0) break;
            if (ch == 1) viewPendingClaims(claims, claimCount);
            else if (ch == 2) reviewClaim(claims, claimCount, items, itemCount, notifs, notifCount, regNo);
            else if (ch == 3) showStatistics(items, itemCount);
            else if (ch == 4) exportReport(items, itemCount);
            else if (ch == 5) backupData(users, userCount, items, itemCount, claims, claimCount, notifs, notifCount);
        }
    }
}
#endif
