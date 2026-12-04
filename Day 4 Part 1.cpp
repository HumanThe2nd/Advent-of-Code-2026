/*
Advent of Code: Day 4 - Part 1
Author: Dan Shan
Created: Dec 4, 2026

- Treat each line independently
- Try each length of the pattern
  - Count the number of distinct values at each index with the current pattern 
  - If any index of the pattern has more than 1 distinct value (ignoring ?) -> pattern invalid
  - If all indexes are distinct, pattern is valid

- TC: O(N^2)
*/
#include <bits/stdc++.h>
typedef unsigned long long ll;
using namespace std;
const int N = 4022;
int main() {
    ios::sync_with_stdio(false);
    cin.tie(nullptr);
    int res = 0;
    for(int i = 0; i < N; ++i) {
        string si;
        cin >> si;
        int n = si.size();
        for(int l = 1; l <= n; ++l) { // try each length
            int val = 1;
            vector<set<int>> v(l);
            for(int j = 0; j < n; ++j) {
                int li = j % l;
                if(si[j] != '?') v[li].insert(si[j]);
            }
            for(int j = 0; j < l; ++j) { // check for duplicates -> invalid
                if(v[j].size() > 1) val = 0;
            }
            if(val) { // found and added minimum length
                res += l;
                break;
            }
        }
    }
    cout << res;
}
