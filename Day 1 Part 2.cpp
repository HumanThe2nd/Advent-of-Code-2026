/*
Advent of Code: Day 1 - Part 2
Author: Dan Shan
Created: Nov 30, 2026
*/
#include <bits/stdc++.h>
#include <queue>
typedef unsigned long long ll;
using namespace std;
const int N = 1963; // num of input lines
int main() {
    ios::sync_with_stdio(false);
    cin.tie(nullptr);
    map<int, int> mp;
    priority_queue<pair<int, int>> pq;
    for(int i = 0; i < N; ++i) {
        int ai;
        cin >> ai;
        ++mp[ai];
    }
    int res = 1;
    for(auto x: mp) pq.emplace(x.second, x.first);
    for(int i = 0; i < 3; ++i) {
        res *= pq.top().second;
        pq.pop();
    }
    cout << res << "\n";
}
#include <bits/stdc++.h>
#include <queue>
typedef unsigned long long ll;
using namespace std;
const int N = 1963; // num of input lines
int main() {
    ios::sync_with_stdio(false);
    cin.tie(nullptr);
    map<int, int> mp;
    priority_queue<pair<int, int>, vector<pair<int, int>>, greater<>> pq;
    for(int i = 0; i < N; ++i) {
        int ai;
        cin >> ai;
        ++mp[ai];
    }
    int res = 1;
    for(auto x: mp) pq.emplace(x.second, x.first);
    for(int i = 0; i < 3; ++i) {
        res *= pq.top().second;
        pq.pop();
    }
    cout << res << "\n";
}
