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
