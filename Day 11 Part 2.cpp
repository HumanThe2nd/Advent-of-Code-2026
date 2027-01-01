/*
Advent of Code: Day 11 - Part 2
Author: Dan Shan
Created: Dec 11, 2026

- Coord comp diff array
- Interval storing 

Tried DFS -> timed out, had to redo :(
Note: 32 bit int overflow -> use long long
*/
#include <bits/stdc++.h>
#pragma GCC optimize("O3")
typedef long long ll;
const ll N = 200, MM = 2e18;
using namespace std;
vector<string> instr(N);
struct seg { // [l, r]
    ll l, r, c; 
};
map<ll, ll> diff; // coord co
void addRange(ll l, ll r, ll c) { // inc all [lo, hi] by c
    if(l > r) return; // empty
    diff[l] += c;
    diff[r + 1] -= c;
}
int main() {
    ios::sync_with_stdio(false);
    cin.tie(nullptr);
    ll target = 2026;
    for(int i = 0; i < N; ++i) {
        getline(cin, instr[i]);
    }
    vector<seg> segs = {{-MM, MM, 1}}; // valid segments
    for(int i = 0; i < N; ++i) {
        string op;
        istringstream iss(instr[i]);
        bool add = 1;
        ll x, y = 0;
        iss >> op >> op >> op; // skip "acc ="
        if(op[0] == 'a') { // add
            iss >> op >> op;
            x = stoll(op);
        }
        else { // subtract
            add = 0;
            x = stoll(op);
            iss >> op >> op; // skip "- acc"
        }
        bool cond = 0;
        char cmp = ' ';
        if(iss >> op) { // if statement
            string ni;
            iss >> op >> op >> ni;
            cond = 1;
            cmp = op[0];
            y = stoll(ni);
        }
        diff.clear(); // reset
        for(auto s: segs) {
            ll li = s.l, ri = s.r; 
            if(cond) { // if statement
                if(cmp == '<') {
                    ri = min(s.r, y - 1);
                    addRange(max(s.l, y), s.r, s.c); // valid segment
                }
                else {
                    li = max(s.l, y + 1);
                    addRange(s.l, min(s.r, y), s.c); // valid segment
                }
            }
            if(li <= ri) {
                if(add) addRange(li + x, ri + x, s.c); // shift
                else addRange(x - ri, x - li, s.c); // flip
            }
        }
        segs.clear(); // rebuild ranges from diff
        ll cur = 0;
        for(auto it = diff.begin(); next(it) != diff.end(); ++it) {
            cur += it->second;
            if(cur != 0) segs.push_back({it->first, next(it)->first - 1, cur});
        }
    }
    ll res = 0;
    for(auto s : segs) {
        if(s.l <= target && target <= s.r) res = s.c;
    }
    cout << res;
}
