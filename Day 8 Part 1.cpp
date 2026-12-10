/*
Advent of Code: Day 8 - Part 1
Author: Dan Shan
Created: Dec 8, 2026

- Build the resulting string and return the relevant substring
*/
#include <bits/stdc++.h>
using namespace std;

int main() {
    ios::sync_with_stdio(false);
    cin.tie(nullptr);
    string s, _g; // _g: garbage
    int start, len;
    cin >> s >> s; // input s
    cin >> _g >> _g >> start; // input start
    cin >> _g >> _g >> len; // input length
    int n = 1;
    while(s.size() < start + len) {
        string si = s.substr(n - 1, n);
        reverse(si.begin(), si.end());
        s += si;
        n++;
    }
    cout << s.substr(start - 1, len);
}
