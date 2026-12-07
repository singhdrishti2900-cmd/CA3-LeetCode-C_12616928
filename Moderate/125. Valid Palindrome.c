#include <ctype.h>
#include <string.h>
#include <stdbool.h>

bool isAlpha(char c) {
    return ('A' <= c && c <= 'Z' || 'a' <= c && c <= 'z' || '0' <= c && c <= '9');
}

bool isPalindrome(char* s) {
    int size = strlen(s);
    if (size <= 1) return true;
    int p1 = 0;
    int p2 = size-1;

    while(p1 < p2) {
        while(p1 < p2 && !isAlpha(s[p1])) p1++;
        while(p2 > p1 && !isAlpha(s[p2])) p2--;
        if (tolower(s[p1++]) != tolower(s[p2--])) return false;
    }

    return true;
}
