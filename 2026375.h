#pragma once
#include "common.h"
// Match Search
bool isStopWord(string w) {
  string stops [13] = {"the" , "and" , "with" , "for" , "from" , "that" , "this" , "a" , "an" , "in" , "on" , "of" , "to" };
for (int i = 0; i<13 ; i++) {
  if (w == stops [i]) return true;
}
return false;
}
// DAY 2
int extractKeywords(Item item, string keywords[], int maxKw);
int countCommonKeywords(string kw1[], int n1, string kw2[], int n2);
static string lowerText(string s) {
  for (int i=0; i< (int)s.length(); i++){
    s[i] = (char)tolower((unsigned char)s[i]);
  }
  return s;
}
int extractKeywords(Item item, string keywords[], int maxKw) {
  string combined = lowerText(item.name + " " + item.description);
  int count = 0;
  string current = "";
  for (int i =0; i<= (int)combined.length(); i++) {
    char ch = (i < (int)combined.length()) ? combined [i] : ' ';
     if (isalnum((unsigned char)ch)) {
            current += ch;
        } else {
        if (!current.empty() && !isStopWord(current) && count < maxKw) {
          bool duplicate = false;
          for (int j = 0; j < count; j++) {
            if (keywords[j] == current){
              duplicate = true;
              break;
            }
          }
          if (!duplicate) {
              keywords[count ++] = current;
          }
        }
        current = "";
      }
    }
    return count ;
}

int countCommonKeywords(string kw1[], int n1, string kw2[], int n2) {
  int common = 0;
  for (int i=0; i< n1; i++){
    for (int j = 0; j< n2; j++){
      if (kw1[i] == kw2[j]) {
        common++;
        break;
      }
    }
  }
  return common;
}0
