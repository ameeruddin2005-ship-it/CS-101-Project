//Member 1
#ifndef COMMON_H
#define COMMON_H

#include <string>
using namespace std;

const int MAX_USERS = 100; //Max Users that can be registered
const int MAX_ITEMS = 200; //Max items that can be registered
const int MAX_CLAIMS = 200; //Max claims that can be registered
const int MAX_NOTIFS = 300; //Max notifications users can get 
const char SEP = 'I';

struct User {
  string regNo;
  string name;
  long long passwordHash;
  string role; // "Student", "Security", "Admin"
}

// Member 2
struct Item{
  string id;
  string type; //Is item lost or found
  string name;
  string category;
  string description;
  string colour;
  string location;
  string date;  // DD/MM/YYYY
  string reporterRegNo;
  string status;    // open or claimd or returned or archivied
  string storageLoc;  // with founder or with security office or N/A
  string secretDetail;
}

// MEMBER 3 
// Match Search
bool isStopWord(string w) {
  string stops [13] = {"the" , "and" , "with" , "for" , "from" , "that" , "this" , "a" , "an" , "in" , "on" , "of" , "to" };
for (int i = 0; i<13 ; i++) {
  if (w == stops [i]) return true;
}
return false;
}
// MEMBER 4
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
