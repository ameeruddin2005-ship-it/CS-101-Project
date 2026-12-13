string cleanText(string input){
    for(int i = 0; i <(int)input.length(); i++){
        if (nput[i] == SEP){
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

