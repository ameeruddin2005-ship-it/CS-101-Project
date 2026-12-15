#pragma once
#include "common.h"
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
    getLine(cin, Line);
    while(line.empty() && cin.good()){
        getline(cin, line);
    }
    return cleanText(line);
}

int readInt(strng prompt, int minVal, int maxVal){
    while(true){
        cout<< prompt;
        string raw;
        getLine(cin, raw);
        if(raw.empty()){
            continue;
        }

        bool valid = true;
        int start = (raw[0] == '-' || raw[0] == '+') ? 1 : 0;
        if(start == (int)raw.length()){
            valid = false;
        }

        for(int i = start; i <(int)raw.length();i++){
            if(!isdigit((unsigned char)rawi)){
                valid = false;
                break;
            }
        }
        if(!valid){
            cout<< "Please enter a valid whole number: " << endl;
            continue;
        }

        long long val = 0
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
        if(!check(.good()){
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
    return idStart + to_String(101 + count); //joins 2 strings; also used a function which converts integer value into string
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
        if(!isdigit(unsigned char)date[i])){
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
    int maxDays = dayinMonth[m];
    if (m==2 && isLeapYear(y) ){ //checks if the year was leap and month was febuary so max days would be 29
        maxDays = 29;
    }
    return d>=1  && d <= maxDays; //finak check whether days range lies between 1 and maximum days in that specific chosen month
}
    


