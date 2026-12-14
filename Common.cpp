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
  string status;    // open or claimed or returned or archivied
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
// Member 4 
struct notification{
string notifId;
string recieverRegNo;
string message;
bool isRead;
string date;
};
structMatchResult{
  Item foundItem;
double score;
};

