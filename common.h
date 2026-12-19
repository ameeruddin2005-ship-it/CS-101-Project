#ifndef COMMON_H
#define COMMON_H
#include <iostream>
#include <fstream>
#include <string>
#include <cctype>
#include <iomanip>
#include <algorithm>
#include <cstdlib>

using namespace std;

// ============================================================================
// CONSTANTS & DATA STRUCTURES
// ============================================================================
const int MAX_USERS = 100;
const int MAX_ITEMS = 200;
const int MAX_CLAIMS = 200;
const int MAX_NOTIFS = 300;
const char SEP = '|';

struct User {
    string regNo;
    string name;
    long long passwordHash;
    string role; // "Student", "Security", "Admin"
};

struct Item {
    string id;
    string type;        // "Lost" or "Found"
    string name;
    string category;
    string description;
    string colour;
    string location;
    string date;        // DD/MM/YYYY
    string reporterRegNo;
    string status;      // "Open", "Claimed", "Returned", "Archived"
    string storageLoc;  // "With Finder", "Security Office", or "N/A"
    string secretDetail;
};

struct Claim {
    string claimId;
    string itemId;
    string claimantRegNo;
    string proof;
    string status;      // "Pending", "Approved", "Rejected"
    string staffRegNo;
    string date;
};

struct Notification {
    string notifId;
    string receiverRegNo;
    string message;
    bool isRead;
    string date;
};

struct MatchResult {
    Item foundItem;
    double score;
};

#include "2026767.h"
#include "2026114.h"
#include "2026375.h"
#include "2026773.h"
#endif