/*
Advent of Code: Day 8 - Part 2
Author: Dan Shan
Created: Dec 8, 2026

Observation: length = N*(N+1)/2 (triangular numbers)

- For each character:
- Recurively binary search N until the original location is found
*/
#include <bits/stdc++.h>
typedef long long ll;
using namespace std;
string s, _g, res = ""; // _g: garbage
ll start, len;
char dfs(ll ind) {
    ll l = 1, r = 2e7;
    if(ind <= s.size()) return s[ind - 1];
    while(l < r) { // binary search the previous step
        ll mid = (l + r) >> 1, n = s.size() + mid * (mid + 1) / 2;
        if(n >= ind) r = mid;
        else l = mid + 1;
    }
    return dfs(2 * l - ind + s.size() + (l - 1) * l / 2); // search previous
}
int main() {
    ios::sync_with_stdio(false);
    cin.tie(nullptr);
    cin >> s >> s; // input s
    cin >> _g >> _g >> start; // input start
    cin >> _g >> _g >> len; // input length
    start += 100000000000000LL;
    for(ll i = start; i < start + len; ++i) {
        res.push_back(dfs(i));
    }
    cout << res;
}
