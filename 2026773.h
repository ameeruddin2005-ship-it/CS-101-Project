#pragma once
#include "common.h"
#include <iostream>
#include <fstream>
#include <string>
#include "2026767.h"
#include "2026114.h"
#include "2026375.h"

void saveClaims(Claim claims[], int claimCount) {
    ofstream out("claims.txt");
    for (int i = 0; i < claimCount; i++) {
        out << claims[i].claimId << SEP
  << claims[i].itemId << SEP
  << claims[i].claimReg << SEP
  << claims[i].proof << SEP
  << claims[i].status << SEP
  << claims[i].staffReg << SEP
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
  claims[claimCount].claimReg = p[2];
  claims[claimCount].proof = p[3];
  claims[claimCount].status = p[4];
  claims[claimCount].staffReg = p[5];
  claims[claimCount].date = p[6];
  claimCount++;
    }
    in.close();
}
void createDefaultAdmin(User users[],int& userCount){
 if (userCount == 0 && !isFull(userCount, MAX_USERS)) {
  users[0].regNo = "ADMIN-01";
  users[0].name = "System Admin";
  users[0].passwordHash = simpleHash("admin123");
  users[0].role = "Admin";
  userCount=1;
        saveUsers(users, userCount);
        cout << "[Info] Default Admin created -> Reg No: ADMIN-01 | Pass: admin123\n";
    }
}
    string inputClaimProof() {
    return readLine("Describe the item and state what makes it uniquely yours: ");
}
void submitClaim(Claim claims[],int& claimCount,Item items[],int itemCount,string claimantRegNo){
    if(isFull(claimCount,MAX_CLAIMS)){
cout<<"Claims storage full "<<endl;
return;
    }
string itemld=readLine("Enter Found Item ID to claim:");
boolfoundOpen=false;
for(int i= 0; i < itemCount; i++) {
     if (items[i].id == itemId && items[i].type == "Found" && items[i].status == "Open")
      {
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
    if (!isValidDate(date)) {
      date = "14/12/2026";
    }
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

