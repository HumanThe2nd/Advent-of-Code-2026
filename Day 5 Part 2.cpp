/*
Advent of Code: Day 5 - Part 2
Author: Dan Shan
Created: Dec 5, 2026

Observation: N <= 9 -> O(N^3) passes 
*/
#include <bits/stdc++.h>
typedef unsigned long long ll;
using namespace std;
const int N = 9;
int oct(int n){
    // Handle the special case of 0
    if (n == 0){
        return 0;
    }

    int octal[sizeof(n) * 8];
    int i = 0;

    // Store octal digits as remainders
    while (n > 0){
        octal[i] = n % 8;
        n /= 8;
        i++;
    }
    string res = "";
    // Print octal digits in reverse order
    for (int j = i - 1; j >= 0; j--) {
        res.push_back(octal[j] + '0');
    }
    return stoi(res);
}
int flip(int ai, char old, char nw) {
    string res = to_string(ai);
    for(int i = 0; i < res.size(); ++i) {
        if(res[i] == old) res[i] = nw;
    }
    return stoi(res);
}
int main() {
    ios::sync_with_stdio(false);
    cin.tie(nullptr);
    vector<string> s(N);
    for(int i = 0; i < N; ++i) {
        cin >> s[i];
        s[i] = s[i].substr(1, s[i].size() - 2); // remove brackets
    }
    set<int> v;
    queue<int> q;
    q.emplace(0);
    v.insert(0);
    int res = 0;
    while(q.size()) {
        int ai = q.front();
        q.pop();
        for(int i = 0; i < N; ++i) {
            int bi = ai;
            if(s[i][0] == 'o') bi = oct(bi);
            else if(s[i][0] == '*') bi *= stoi(s[i].substr(1));
            else if(s[i][0] == '/') bi /= stoi(s[i].substr(1));
            else if(s[i][0] == 'b') bi /= 10;
            else if(s[i].size() > 2) bi = flip(bi, s[i][0], s[i][3]);
            else bi = bi * 10 + (s[i][0] - '0');
            if(bi > 9999 || v.count(bi)) continue; // invalid
            v.insert(bi);
            q.emplace(bi);
            res += bi;
        }
    }
    cout << res;
}
