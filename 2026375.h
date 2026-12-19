#ifndef M_COMMON_H
#define M_COMMON_H
#include "common.h"

// Match Search
bool isStopWord(string w) {
  string stops [13] = {"the" , "and" , "with" , "for" , "from" , "that" , "this" , "a" , "an" , "in" , "on" , "of" , "to" };
for (int i = 0; i<13 ; i++) {
  if (w == stops [i]) return true;
}
return false;
}
// DAY 2
int extractKeywords(Item item, string keywords[], int maxKw);
int countCommonKeywords(string kw1[], int n1, string kw2[], int n2);
static string lowerText(string s) {
  for (int i=0; i< (int)s.length(); i++){
    s[i] = (char)tolower((unsigned char)s[i]);
  }
  return s;
}
int extractKeywords(Item item, string keywords[], int maxKw) {
  string combined = lowerText(item.name + " " + item.description);
  int count = 0;
  string current = "";
  for (int i =0; i<= (int)combined.length(); i++) {
    char ch = (i < (int)combined.length()) ? combined [i] : ' ';
     if (isalnum((unsigned char)ch)) {
            current += ch;
        } else {
        if (!current.empty() && !isStopWord(current) && count < maxKw) {
          bool duplicate = false;
          for (int j = 0; j < count; j++) {
            if (keywords[j] == current){
              duplicate = true;
              break;
            }
          }
          if (!duplicate) {
              keywords[count ++] = current;
          }
        }
        current = "";
      }
    }
    return count ;
}

int countCommonKeywords(string kw1[], int n1, string kw2[], int n2) {
  int common = 0;
  for (int i=0; i< n1; i++){
    for (int j = 0; j< n2; j++){
      if (kw1[i] == kw2[j]) {
        common++;
        break;
      }
    }
  }
  return common;
}
// Writes all notifications to notifications.txt using SEP ('|') to separate fields
void saveNotifications(Notification notifs[], int notifCount) {
    ofstream out("notifications.txt");
    for (int i = 0; i < notifCount; i++) {
        // Convert bool isRead to "1" or "0" when saving to plain text
        out << notifs[i].notifId << SEP
            << notifs[i].receiverRegNo << SEP
            << notifs[i].message << SEP
            << (notifs[i].isRead ? "1" : "0") << SEP
            << notifs[i].date << "\n";
    }
    out.close();
}

// Reads notifications.txt back into the notifs[] array at program startup
void loadNotifications(Notification notifs[], int& notifCount) {
    notifCount = 0;
    ifstream in("notifications.txt");
    string line;

    while (getline(in, line) && notifCount < MAX_NOTIFS) {
        if (line.empty()) continue;

        string p[5];
        size_t pos = 0;
        int idx = 0;

        // Find the first 4 '|' separators to split into 5 fields (notifId, receiver, message, isRead, date)
        while (idx < 4) {
            size_t next = line.find(SEP, pos);
            if (next == string::npos) break;
            p[idx++] = line.substr(pos, next - pos);
            pos = next + 1;
        }
        // Everything after the 4th '|' is the last field (date)
        p[4] = line.substr(pos);
        if (idx < 4) continue;

        notifs[notifCount].notifId = p[0];
        notifs[notifCount].receiverRegNo = p[1];
        notifs[notifCount].message = p[2];
        notifs[notifCount].isRead = (p[3] == "1");
        notifs[notifCount].date = p[4];
        notifCount++;
    }
    in.close();
}

// Creates a new notification, appends it to notifs[], and saves to disk
void createNotification(Notification notifs[], int& notifCount, string receiverRegNo,
                        string message, string date) {
    if (isFull(notifCount, MAX_NOTIFS)) return;

    Notification n;
    n.notifId = "NTF-" + to_string(1001 + notifCount);
    n.receiverRegNo = receiverRegNo;
    // cleanText() replaces any '|' in the message so it does not break the text-file format
    n.message = cleanText(message);
    n.isRead = false;
    n.date = date;

    notifs[notifCount++] = n;
    saveNotifications(notifs, notifCount);
}
// Searches item ID, name, description, and colour for a case-insensitive keyword match
void searchByKeyword(Item items[], int itemCount) {
    // Convert search word to lowercase once before looping over all items
    string key = toLowerStr(readLine("Enter keyword to search: "));
    bool foundAny = false;

    cout << "\n--- Keyword Search Results ---\n";
    for (int i = 0; i < itemCount; i++) {
        string lowId = toLowerStr(items[i].id);
        string lowName = toLowerStr(items[i].name);
        string lowDesc = toLowerStr(items[i].description);
        string lowCol = toLowerStr(items[i].colour);

        // .find(key) != string::npos checks if key appears anywhere inside that field
        if (lowId.find(key) != string::npos ||
            lowName.find(key) != string::npos ||
            lowDesc.find(key) != string::npos ||
            lowCol.find(key) != string::npos) {
            foundAny = true;
            cout << items[i].id << " [" << items[i].type << "] - " << items[i].name
                 << " | Cat: " << items[i].category
                 << " | Loc: " << items[i].location
                 << " | Status: " << items[i].status << "\n";
        }
    }

    if (!foundAny) {
        cout << "No matching items found.\n";
    }
}

// Filters items by one of the 5 fixed categories
void searchByCategory(Item items[], int itemCount) {
    cout << "1. Electronics\n2. ID & Cards\n3. Bags & Wallets\n4. Books & Stationery\n5. Keys & Accessories\n";
    int choice = readInt("Choose category (1-5): ", 1, 5);
    string cats[5] = {
        "Electronics", "ID & Cards", "Bags & Wallets", "Books & Stationery", "Keys & Accessories"
    };
    string selected = cats[choice - 1];
    bool foundAny = false;

    cout << "\n--- Items in " << selected << " ---\n";
    for (int i = 0; i < itemCount; i++) {
        if (items[i].category == selected) {
            foundAny = true;
            cout << items[i].id << " [" << items[i].type << "] - " << items[i].name
                 << " | Colour: " << items[i].colour
                 << " | Loc: " << items[i].location
                 << " | Status: " << items[i].status << "\n";
        }
    }

    if (!foundAny) {
        cout << "No items in this category.\n";
    }
}
// Compares a lost item against open found items using category, colour, and shared keywords
void matchLostItem(Item items[], int itemCount) {
    string lostId = readLine("Enter your Lost Item ID (e.g., LST-1001): ");
    int lostIdx = -1;

    for (int i = 0; i < itemCount; i++) {
        if (items[i].id == lostId && items[i].type == "Lost") {
            lostIdx = i;
            break;
        }
    }

    if (lostIdx == -1) {
        cout << "Lost item with that ID not found.\n";
        return;
    }

    const int MAX_KW = 20;
    string lostKw[MAX_KW];
    int nLost = extractKeywords(items[lostIdx], lostKw, MAX_KW);
    string lostColour = toLowerStr(items[lostIdx].colour);

    cout << "\n--- Potential Found Matches for " << items[lostIdx].id << " ---\n";
    bool anyMatch = false;

    for (int j = 0; j < itemCount; j++) {
        if (items[j].type != "Found" || items[j].status != "Open") continue;

        string foundKw[MAX_KW];
        int nFound = extractKeywords(items[j], foundKw, MAX_KW);
        int common = countCommonKeywords(lostKw, nLost, foundKw, nFound);

        // Simple rule-based score: +3 for matching category, +2 for matching colour, +2 per shared keyword
        int score = 0;
        if (items[j].category == items[lostIdx].category) score += 3;
        if (!lostColour.empty() && toLowerStr(items[j].colour) == lostColour) score += 2;
        score += common * 2;

        if (score >= 2) {
            anyMatch = true;
            cout << items[j].id << " - " << items[j].name
                 << " | Score: " << score
                 << " | Common words: " << common
                 << " | Loc: " << items[j].location << "\n";
        }
    }

    if (!anyMatch) {
        cout << "No close matches found yet.\n";
    }
}

// Displays notifications addressed to a specific user (identified by userRegNo)
void viewNotifications(Notification notifs[], int notifCount, string userRegNo) {
    cout << "\n--- Notifications for " << userRegNo << " ---\n";
    bool any = false;

    for (int i = 0; i < notifCount; i++) {
        if (notifs[i].receiverRegNo == userRegNo) {
            any = true;
            // Show [NEW] for unread notifications and [READ] for already-read ones
            string tag = notifs[i].isRead ? "[READ]" : "[NEW] ";
            cout << tag << " (" << notifs[i].date << ") " << notifs[i].message << "\n";
        }
    }

    if (!any) {
        cout << "No notifications.\n";
    }
}

// Counts unread notifications for a user so menus can show a badge like "[2 new]"
int unreadCount(Notification notifs[], int notifCount, string userRegNo) {
    int count = 0;
    for (int i = 0; i < notifCount; i++) {
        if (notifs[i].receiverRegNo == userRegNo && !notifs[i].isRead) {
            count++;
        }
    }
    return count;
}

// Prints a clean divider before match results
void printMatchBanner(string lostId) {
    cout << "\n=============================================\n";
    cout << " Potential Matches for Lost ID: " << lostId << "\n";
    cout << "=============================================\n";
}// Prints a consistent header for keyword, category, and status search outputs
void printSearchHeader(string title) {
    cout << "\n--- " << title << " ---\n";
}
#endif