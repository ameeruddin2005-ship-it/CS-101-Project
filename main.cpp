#include <iostream>
#include <string>
#include "common.h"
#include "2026767.h"
#include "2026375.h"
#include "2026114.h"
#include "2026773.h"

using namespace std;

int main() {
    initFiles();

    User users[MAX_USERS];
    Item items[MAX_ITEMS];
    Claim claims[MAX_CLAIMS];
    Notification notifs[MAX_NOTIFS];

    int userCount = 0, itemCount = 0, claimCount = 0, notifCount = 0;

    loadUsers(users, userCount);
    createDefaultAdmin(users, userCount);
    loadItems(items, itemCount);
    loadClaims(claims, claimCount);
    loadNotifications(notifs, notifCount);

    while (true) {
        cout << "\n============================================\n";
        cout << " Smart Lost & Found Management System (CS-101)\n";
        cout << "============================================\n";
        cout << "1. Register (Student)\n2. Login\n3. Exit\n";
        int choice = readInt("Choose an option: ", 1, 3);

        if (choice == 1) {
            registerUser(users, userCount);
        } else if (choice == 2) {
            int idx = loginUser(users, userCount);
            if (idx != -1) {
                showMenuByRole(idx, users, userCount, items, itemCount, claims, claimCount, notifs, notifCount);
            }
        } else {
            saveAll(users, userCount, items, itemCount, claims, claimCount, notifs, notifCount);
            cout << "All data saved. Goodbye!\n";
            break;
        }
    }
    return 0;
}
  
