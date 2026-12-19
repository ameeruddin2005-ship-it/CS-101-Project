#pragma once
#include <iostream>
#include <fstream>
#include <string>
#include <cctype>
#include <iomanip>
#include <algorithm>
#include <cstdlib>
#include "2026767.h"
#include "common.h"
#include "2026114.h"
#include "2026375.h"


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
// Restores all 4 data files from ./backup/ and reloads arrays into memory
void restoreBackup(User users[], int& userCount, Item items[], int& itemCount,
                   Claim claims[], int& claimCount, Notification notifs[], int& notifCount) {
    int status = system("cp backup/users.txt backup/items.txt backup/claims.txt backup/notifications.txt . 2>/dev/null");
    if (status != 0) {
        cout << "Restore failed. Make sure ./backup/ contains all 4 data files.\n";
        return;
    }

    // Reload from disk so in-memory arrays match the restored text files
    loadUsers(users, userCount);
    loadItems(items, itemCount);
    loadClaims(claims, claimCount);
    loadNotifications(notifs, notifCount);
    cout << "Backup restored and reloaded into memory.\n";
}
void exportReportToFile(User users[], int userCount, Item items[], int itemCount, Claim claims[], int claimCount) {
    ofstream out("report.txt");
    if (!out) {
        cout << "Could not create report.txt.\n";
        return;
    }

    int lostCount = 0, foundCount = 0, returnedCount = 0;
    for (int i = 0; i < itemCount; i++) {
        if (items[i].type == "Lost") lostCount++;
        else if (items[i].type == "Found") foundCount++;
        if (items[i].status == "Returned") returnedCount++;
    }

    int pendingClaims = 0, approvedClaims = 0, rejectedClaims = 0;
    for (int i = 0; i < claimCount; i++) {
        if (claims[i].status == "Pending") pendingClaims++;
        else if (claims[i].status == "Approved") approvedClaims++;
        else if (claims[i].status == "Rejected") rejectedClaims++;
    }

    out << "Smart Lost & Found System - Summary Report\n";
    out << "Users: " << userCount << "\n";
    out << "Items: " << itemCount << " (Lost: " << lostCount << ", Found: " << foundCount << ", Returned: " << returnedCount << ")\n";
    out << "Claims: " << claimCount << " (Pending: " << pendingClaims << ", Approved: " << approvedClaims << ", Rejected: " << rejectedClaims << ")\n";
    out.close();

    cout << "Exported summary to report.txt\n";
}
