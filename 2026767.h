#ifndef U_COMMON_H
#define U_COMMON_H
#include "common.h"

string cleanText(string input){
    for(int i = 0; i <(int)input.length(); i++){
        if (input[i] == SEP){
            input[i] = '/';
        }
    }
    return input;
}


string readLine(string prompt){
    cout << prompt;
    string line;
    getline(cin, line);
    while(line.empty() && cin.good()){
        getline(cin, line);
    }
    return cleanText(line);
}

int readInt(string prompt, int minVal, int maxVal){
    while(true){
        cout<< prompt;
        string raw;
        getline(cin, raw);
        if(raw.empty()){
            continue;
        }

        bool valid = true;
        int start = (raw[0] == '-' || raw[0] == '+') ? 1 : 0;
        if(start == (int)raw.length()){
            valid = false;
        }

        for(int i = start; i <(int)raw.length();i++){
            if(!isdigit((unsigned char)raw[i])){
                valid = false;
                break;
            }
        }
        if(!valid){
            cout<< "Please enter a valid whole number: " << endl;
            continue;
        }

        long long val = 0;
        try {val = stoll(raw);} catch(...)
         {cout << "Number too large! " << endl;
            continue;
        }

        if(val< minVal || val > maxVal){
            cout << "Enter a number between  " << minVal << " and "  << maxVal << endl;
            continue;
        }
        return (int)val;

    }
}

bool isFull(int currentCount, int maxCapacity){
    return currentCount >= maxCapacity;
}

void initFiles(){ //To make sure files exist at start
    string files[4] = { "user.txt", "items.txt", "claims.txt", "notifications.txt" }; //array of 4 files 
    for(int i = 0; i < 4; i++){
        ifstream check(files[i]); //opening file with ifstream  only for reading
        if(!check.good()){
            ofstream create(files[i]); //opening file with ofstream for writing
            create.close(); //closing file
        }
        check.close(); //closing file
    }
    //system runs an OS terminal command which eventually makes a folder as backup
    //and 2>dev/null hides error message on Mac if folder already exists
    system("mkdir backup 2>/dev/null"); 
}

string generateItemID(int count, string type){ //builds a unique id for items both lost or found
    string idStart = "FND-"; //fnd is the starting three letters for ids of items which are found
    if(type == "Lost"){ //lst are for ids of items which are lost
        idStart = "LST-";
    }
    return idStart + to_string(101 + count); //joins 2 strings; also used a function which converts integer value into string
}

bool isLeapYear(int year){ //cehcks if the year was leap and is used in the function below to check if date is valid
    return (year % 400 == 0) || (year % 4 == 0 && year % 100 != 0);
}

bool isValidDate(string date){ //checks if date is valid which is entered by user
    if( (int)date.length() != 10 || date[2] != '/' || date[5] != '/' ){ //checks if date entered is entered in correct form and reutrn false if wrong
        return false;
    }
    for(int i = 0; i < 10; i++){ //for skipping slash places
        if(i == 2 || i == 5){
            continue;
        }
        if(!isdigit((unsigned char)date[i])){
            return false;
        }
    }
    //substr(startindex, length) takes that part o string and seperates
    //stoi() converts text into integer
    int d = stoi(date.substr(0,2)); //day
    int m = stoi(date.substr(3,2)); //month
    int y = stoi(date.substr(6,4)); //yar

    if( y < 1900 || y > 2100 || m < 1 || m > 12){ //checking months and years range whether there is an abnormal value, return false if yes
        return false;
    }
    int daysinMonth[13] = {0, 31, 28, 31, 30, 31, 30, 31, 31, 30, 31, 30, 31}; //max days in each month
    int maxDays = daysinMonth[m];
    if (m==2 && isLeapYear(y) ){ //checks if the year was leap and month was febuary so max days would be 29
        maxDays = 29;
    }
    return d>=1  && d <= maxDays; //finak check whether days range lies between 1 and maximum days in that specific chosen month
}
    
// Uses reference parameters (&) so changes to name, description, and colour update the caller's variables
void inputItemDetails(string& name, string& description, string& colour) {
    name = readLine("Item name: ");
    description = readLine("Description: ");
    colour = readLine("Colour: ");
}

// Converts every letter in a string to lowercase so keyword matching is case-insensitive
string toLowerStr(string s) {
    for (int i = 0; i < (int)s.length(); i++) {
        // tolower() from <cctype> turns uppercase letters into lowercase; (unsigned char) avoids negative char bugs
        s[i] = (char)tolower((unsigned char)s[i]);
    }
    return s;
}

// Counts keyword hits in the description and suggests the closest item category
string suggestCategory(string description) {
    string low = toLowerStr(description);
    string categories[5] = {
        "Electronics", "ID & Cards", "Bags & Wallets", "Books & Stationery", "Keys & Accessories"
    };

    // 2D string array: 5 rows (one per category), 4 columns (sample words for each category)
    string kwTable[5][4] = {
        {"phone", "laptop", "charger", "earbuds"},
        {"id", "card", "cnic", "student"},
        {"bag", "wallet", "purse", "backpack"},
        {"book", "notebook", "pen", "calculator"},
        {"key", "keys", "watch", "glasses"}
    };

    int bestIdx = 4; // Defaults to "Keys & Accessories" if no keywords match
    int bestHits = 0;

    for (int c = 0; c < 5; c++) {
        int hits = 0;
        for (int k = 0; k < 4; k++) {
            // string::npos means "not found"; if it is NOT npos, the word appeared in low
            if (low.find(kwTable[c][k]) != string::npos) {
                hits++;
            }
        }
        if (hits > bestHits) {
            bestHits = hits;
            bestIdx = c;
        }
    }
    return categories[bestIdx];
}

// Shows the suggested category and lets the user pick any of the 5 categories from a numbered menu
string chooseCategory(string description) {
    string suggestion = suggestCategory(description);
    cout << "Suggested category based on description: " << suggestion << "\n";
    cout << "1. Electronics\n2. ID & Cards\n3. Bags & Wallets\n4. Books & Stationery\n5. Keys & Accessories\n";
    int choice = readInt("Select category (1-5): ", 1, 5);
    string cats[5] = {
        "Electronics", "ID & Cards", "Bags & Wallets", "Books & Stationery", "Keys & Accessories"
    };
    // Subtract 1 because menu choices are 1..5 while array indices start at 0..4
    return cats[choice - 1];
}

// Writes all items to items.txt separated by SEP ('|')
void saveItems(Item items[], int itemCount) {
    ofstream out("items.txt");
    for (int i = 0; i < itemCount; i++) {
        out << items[i].id << SEP
            << items[i].type << SEP
            << items[i].name << SEP
            << items[i].category << SEP
            << items[i].description << SEP
            << items[i].colour << SEP
            << items[i].location << SEP
            << items[i].date << SEP
            << items[i].reporterRegNo << SEP
            << items[i].status << SEP
            << items[i].secretDetail << "\n";
    }
    out.close();
}

// Loads saved items from items.txt into the items[] array when the program starts
void loadItems(Item items[], int& itemCount) {
    itemCount = 0;
    ifstream in("items.txt");
    string line;

    // getline() reads one full record line at a time until end-of-file
    while (getline(in, line) && itemCount < MAX_ITEMS) {
        if (line.empty()) continue;

        // There are 11 fields in an Item struct, so there are 10 '|' separators
        string fields[11];
        size_t start = 0;
        int idx = 0;

        while (idx < 10) {
            size_t barPos = line.find(SEP, start);
            if (barPos == string::npos) break;
            fields[idx++] = line.substr(start, barPos - start);
            start = barPos + 1;
        }
        // Last field (secretDetail) runs from after the 10th '|' to the end of the line
        fields[10] = line.substr(start);
        if (idx < 10) continue;

        items[itemCount].id = fields[0];
        items[itemCount].type = fields[1];
        items[itemCount].name = fields[2];
        items[itemCount].category = fields[3];
        items[itemCount].description = fields[4];
        items[itemCount].colour = fields[5];
        items[itemCount].location = fields[6];
        items[itemCount].date = fields[7];
        items[itemCount].reporterRegNo = fields[8];
        items[itemCount].status = fields[9];
        items[itemCount].secretDetail = fields[10];
        itemCount++;
    }
    in.close();
}

// Collects details for a lost item, assigns an ID, saves it to items.txt
void reportLostItem(Item items[], int& itemCount, string reporterRegNo) {
    if (isFull(itemCount, MAX_ITEMS)) {
        cout << "Item storage is full.\n";
        return;
    }

    Item item;
    item.id = generateItemID(itemCount, "Lost");
    item.type = "Lost";

    // cleanText() strips/replaces '|' so user input cannot break pipe-delimited saving
    string name, desc, colour;
    inputItemDetails(name, desc, colour);
    item.name = cleanText(name);
    item.description = cleanText(desc);
    item.colour = cleanText(colour);
    item.category = chooseCategory(item.description);
    item.location = cleanText(readLine("Where was it lost? "));

    string date = readLine("Date lost (DD/MM/YYYY): ");
    while (!isValidDate(date)) {
        cout << "Invalid date format. Please use DD/MM/YYYY.\n";
        date = readLine("Date lost (DD/MM/YYYY): ");
    }
    item.date = date;
    item.reporterRegNo = reporterRegNo;
    item.status = "Open";
    item.secretDetail = cleanText(readLine("Secret ownership detail (for verification): "));

    // Post-increment itemCount++ stores at current index, then adds 1 to itemCount
    items[itemCount++] = item;
    saveItems(items, itemCount);
    cout << "Lost item reported! Assigned ID: " << item.id << "\n";
}

// Collects details for a found item, assigns an ID, saves it to items.txt
void reportFoundItem(Item items[], int& itemCount, string reporterRegNo) {
    if (isFull(itemCount, MAX_ITEMS)) {
        cout << "Item storage is full.\n";
        return;
    }

    Item item;
    item.id = generateItemID(itemCount, "Found");
    item.type = "Found";

    string name, desc, colour;
    inputItemDetails(name, desc, colour);
    item.name = cleanText(name);
    item.description = cleanText(desc);
    item.colour = cleanText(colour);
    item.category = chooseCategory(item.description);
    item.location = cleanText(readLine("Where was it found? "));

    string date = readLine("Date found (DD/MM/YYYY): ");
    while (!isValidDate(date)) {
        cout << "Invalid date format. Please use DD/MM/YYYY.\n";
        date = readLine("Date found (DD/MM/YYYY): ");
    }
    item.date = date;
    item.reporterRegNo = reporterRegNo;
    item.status = "Open";
    item.secretDetail = cleanText(readLine("Secret detail kept hidden from public listings: "));

    items[itemCount++] = item;
    saveItems(items, itemCount);
    cout << "Found item reported! Assigned ID: " << item.id << "\n";
}

// Displays all reported items (note: secretDetail is intentionally NOT printed publicly)
void viewAllItems(Item items[], int itemCount) {
    cout << "\n--- All Reported Items (" << itemCount << ") ---\n";
    if (itemCount == 0) {
        cout << "No items reported yet.\n";
        return;
    }

    for (int i = 0; i < itemCount; i++) {
        cout << (i + 1) << ". [" << items[i].id << "] (" << items[i].type << ") "
             << items[i].name << " | Cat: " << items[i].category
             << " | Colour: " << items[i].colour
             << " | Loc: " << items[i].location
             << " | Date: " << items[i].date
             << " | Status: " << items[i].status << "\n";
    }
}

// Allows changing an item's status (e.g., Open, Claimed, Returned, Closed) and saving to disk
void updateItemStatus(Item items[], int itemCount) {
    string targetId = readLine("Enter Item ID to update status: ");

    for (int i = 0; i < itemCount; i++) {
        if (items[i].id == targetId) {
            cout << "Current status of " << items[i].id << ": " << items[i].status << "\n";
            cout << "1. Open\n2. Claimed\n3. Returned\n4. Closed\n";
            int choice = readInt("Select new status (1-4): ", 1, 4);

            string statuses[4] = {"Open", "Claimed", "Returned", "Closed"};
            items[i].status = statuses[choice - 1];
            saveItems(items, itemCount);
            cout << "Status updated to " << items[i].status << ".\n";
            return;
        }
    }

    cout << "Item ID not found.\n";
}

// Centralizes item printing; showSecret is true only for staff reviewing a claim
void printItemDetails(const Item& item, bool showSecret) {
    cout << "[" << item.id << "] (" << item.type << ") " << item.name
         << " | Cat: " << item.category
         << " | Colour: " << item.colour
         << " | Loc: " << item.location
         << " | Date: " << item.date
         << " | Status: " << item.status << "\n";
    if (showSecret) {
        cout << "    Secret Verification Detail: " << item.secretDetail << "\n";
    }
}

// Filters items by status (Open, Claimed, Returned, Closed)
void searchByStatus(Item items[], int itemCount) {
    cout << "1. Open\n2. Claimed\n3. Returned\n4. Closed\n";
    int choice = readInt("Choose status (1-4): ", 1, 4);
    string statuses[4] = {"Open", "Claimed", "Returned", "Closed"};
    string target = statuses[choice - 1];
    bool any = false;

    cout << "\n--- Items with Status: " << target << " ---\n";
    for (int i = 0; i < itemCount; i++) {
        if (items[i].status == target) {
            any = true;
            printItemDetails(items[i], false);
        }
    }
    if (!any) {
        cout << "No items found with status " << target << ".\n";
    }
}

// Returns the index of itemId in items[], or -1 if not found
int findItemIndex(Item items[], int itemCount, string itemId) {
    for (int i = 0; i < itemCount; i++) {
        if (items[i].id == itemId) {
            return i;
        }
    }
    return -1;
}

string chooseLocation() {
    cout << "1. Central Library\n2. CS / AI Block\n3. Cafeteria\n4. Main Auditorium\n5. Sports Ground\n";
    int choice = readInt("Select campus location (1-5): ", 1, 5);
    string locs[5] = {"Central Library", "CS / AI Block", "Cafeteria", "Main Auditorium", "Sports Ground"};
    return locs[choice - 1];
}

string inputStorageLocation() {
    cout << "Where is the found item kept now?\n1. With Finder\n2. Handed to Security Office\n";
    int c = readInt("Choose (1-2): ", 1, 2);
    return (c == 1) ? "With Finder" : "Security Office";
}

string inputSecretDetail() {
    return readLine("Enter a secret verification detail (sticker, lockscreen, mark, inside item): ");
}

long long dateToSerialDays(string date) {
    if (!isValidDate(date)) return 0;
    int d = stoi(date.substr(0, 2));
    int m = stoi(date.substr(3, 2));
    int y = stoi(date.substr(6, 4));
    long long total = 0;
    for (int yr = 1900; yr < y; yr++) total += isLeapYear(yr) ? 366 : 365;
    int daysInMonth[13] = {0, 31, 28, 31, 30, 31, 30, 31, 31, 30, 31, 30, 31};
    for (int mo = 1; mo < m; mo++) {
        total += daysInMonth[mo];
        if (mo == 2 && isLeapYear(y)) total += 1;
    }
    return total + d;
}

void mergeByDateDesc(Item arr[], int left, int mid, int right) {
    int n1 = mid - left + 1, n2 = right - mid;
    Item* L = new Item[n1];
    Item* R = new Item[n2];
    for (int i = 0; i < n1; i++) L[i] = arr[left + i];
    for (int j = 0; j < n2; j++) R[j] = arr[mid + 1 + j];
    int i = 0, j = 0, k = left;
    while (i < n1 && j < n2) {
        if (dateToSerialDays(L[i].date) >= dateToSerialDays(R[j].date)) arr[k++] = L[i++];
        else arr[k++] = R[j++];
    }
    while (i < n1) arr[k++] = L[i++];
    while (j < n2) arr[k++] = R[j++];
    delete[] L;
    delete[] R;
}

void sortItemsByDate(Item arr[], int left, int right) {
    if (left >= right) return;
    int mid = left + (right - left) / 2;
    sortItemsByDate(arr, left, mid);
    sortItemsByDate(arr, mid + 1, right);
    mergeByDateDesc(arr, left, mid, right);
}

int binarySearchById(Item sortedById[], int low, int high, string targetId) {
    if (low > high) return -1;
    int mid = low + (high - low) / 2;
    if (sortedById[mid].id == targetId) return mid;
    if (targetId < sortedById[mid].id) return binarySearchById(sortedById, low, mid - 1, targetId);
    return binarySearchById(sortedById, mid + 1, high, targetId);
}

void editOwnItem(Item items[], int itemCount, string userRegNo, string role) {
    string id = readLine("Enter Item ID to edit: ");
    for (int i = 0; i < itemCount; i++) {
        if (items[i].id == id) {
            bool allowed = (role == "Admin") || (items[i].reporterRegNo == userRegNo && items[i].status == "Open");
            if (!allowed) { cout << "You can only edit your own Open report.\n"; return; }
            inputItemDetails(items[i].name, items[i].description, items[i].colour);
            items[i].category = chooseCategory(items[i].description);
            items[i].location = chooseLocation();
            saveItems(items, itemCount);
            cout << "Item updated.\n";
            return;
        }
    }
    cout << "Item not found.\n";
}

void deleteItem(Item items[], int& itemCount, string id, string userRegNo, string role) {
    for (int i = 0; i < itemCount; i++) {
        if (items[i].id == id) {
            bool allowed = (role == "Admin") || (items[i].reporterRegNo == userRegNo && items[i].status == "Open");
            if (!allowed) { cout << "Cannot delete this item (either not yours or not Open).\n"; return; }
            for (int j = i; j < itemCount - 1; j++) items[j] = items[j + 1];
            itemCount--;
            saveItems(items, itemCount);
            cout << "Item deleted.\n";
            return;
        }
    }
    cout << "Item ID not found.\n";
}
#endif