#pragma once

//Member 1 [Ameeruddin]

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
  string role;   // Student or Security or Admin
}

// Member 2 [Ubaidullah]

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
};

//Member 3 [Momina]
struct notification{
  string notifId;
  string recieverRegNo;
  string message;
  bool isRead;
  string date;
};

struct MatchResult{
  Item foundItem;
  double score;
};

//Member 4 [Uneeba]
struct Claim{
  string claimId;
  string itemId;
  string claimReg;
  string proof;
  string status;  // Pending or Approved or Rejected
  string staffReg;
  string date;
};


