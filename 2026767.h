#pragma once
#include "common.h"
#include <iostream>
#include <fstream>
#include <string>
#include <cctype>
#include <iomanip>
#include <algorithm>
#include <cstdlib>


string cleanText(string input){
    for(int i = 0; i <(int)input.length(); i++){
        if (input[i] == SEP){
            input[i] == '/';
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


