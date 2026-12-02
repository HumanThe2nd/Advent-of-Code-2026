/*
Advent of Code: Day 2 - Part 1
Author: Dan Shan
Created: Dec 2, 2026

- Order: r,o,y,g,b,v -> [0, 5]
- Add distance from each waypoint to the next using modulus
*/
#include <bits/stdc++.h>
typedef unsigned long long ll;
using namespace std;
int main() {
    ios::sync_with_stdio(false);
    cin.tie(nullptr);
    string s;
    cin >> s;
    int l = 0, res = 0;
    for(int i = 0; i < s.size(); ++i) {
        int ai = 0;
        if(s[i] == 'o') ai = 1;
        else if(s[i] == 'y') ai = 2;
        else if(s[i] == 'g') ai = 3;
        else if(s[i] == 'b') ai = 4;
        else if(s[i] == 'v') ai = 5;
        int di = (ai - l + 6) % 6;
        if(!di) di = 6;
        l = ai;
        cout << di << " ";
        res += di;
    }
    cout << res;
}
