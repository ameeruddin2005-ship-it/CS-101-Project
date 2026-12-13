// In common.h
#ifndef COMMON_H
#define COMMON_H

#include <string>
using namespace std;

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
}