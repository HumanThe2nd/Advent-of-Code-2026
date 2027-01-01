/*
Advent of Code: Day 9 - Part 1
Author: Dan Shan
Created: Dec 9, 2026

Observation:
each piece needs 2 matching neighbors to determine itself 
(pointing both at or both away)
- Rebuild the board
    - push all missing elements into a queue
    - bfs for solvable elements 
- Calculate cost of each piece

F: below, right
7: below, left
L: above, right
J: above, left
*/
#include <bits/stdc++.h>
typedef long long ll;
using namespace std;
const int N = 140;
int main() {
    ios::sync_with_stdio(false);
    cin.tie(nullptr);
    vector<string> g(N);
    for(int i = 0; i < N; ++i) {
        cin >> g[i];
    }
    ll res = 0;
    queue<int> qx, qy;
    for(int i = 0; i < N; ++i) { // push missing cells
        for(int j = 0; j < N; ++j) {
            if(g[i][j] != '.') continue; // already known
            qx.emplace(i);
            qy.emplace(j);
        }
    }
    while(qx.size()) {
        int x = qx.front(), y = qy.front();
        qx.pop(); qy.pop();
        if(g[x][y] != '.') continue; // already solved
        int blocked = 0, connected = 0;
        int up = 0, lf = 0, dn = 0, rt = 0; // 1 = connected, -1 = blocked
        if(x) { // above
            if(g[x - 1][y] == '-' || g[x - 1][y] == 'L' || g[x - 1][y] == 'J' || g[x - 1][y] == '#') ++blocked, up = -1;
            else if(g[x - 1][y] != '.') ++connected, up = 1;
        }
        else ++blocked, up = -1;
        if(y) { // left
            if(g[x][y - 1] == '|' || g[x][y - 1] == '7' || g[x][y - 1] == 'J' || g[x][y - 1] == '#') ++blocked, lf = -1;
            else if(g[x][y - 1] != '.') ++connected, lf = 1;
        }
        else ++blocked, lf = -1;
        if(x < N - 1) { // below
            if(g[x + 1][y] == '-' || g[x + 1][y] == '7' || g[x + 1][y] == 'F' || g[x + 1][y] == '#') ++blocked, dn = -1;
            else if(g[x + 1][y] != '.') ++connected, dn = 1;
        }
        else ++blocked, dn = -1;
        if(y < N - 1) { // right
            if(g[x][y + 1] == '|' || g[x][y + 1] == 'L' || g[x][y + 1] == 'F' || g[x][y + 1] == '#') ++blocked, rt = -1;
            else if(g[x][y + 1] != '.') ++connected, rt = 1;
        }
        else ++blocked, rt = -1;
        if(blocked < 2 && connected < 2) continue; // not solvable yet

        auto in = [&](int s) { // does this cell use side s?
            if(connected > 1) { // find neighbors
                return s == 1;
            }
            else { // find unblocked
                return s != -1;
            }
        };
        if(in(lf) && in(up)) g[x][y] = 'J'; // left up
        else if(in(lf) && in(rt)) g[x][y] = '-'; // left right
        else if(in(lf) && in(dn)) g[x][y] = '7'; // left down
        else if(in(up) && in(rt)) g[x][y] = 'L'; // up right
        else if(in(up) && in(dn)) g[x][y] = '|'; // up down
        else g[x][y] = 'F'; // down right

        // solvable neighbors
        if(x && g[x - 1][y] == '.') qx.emplace(x - 1), qy.emplace(y);
        if(y && g[x][y - 1] == '.') qx.emplace(x), qy.emplace(y - 1);
        if(x < N - 1 && g[x + 1][y] == '.') qx.emplace(x + 1), qy.emplace(y);
        if(y < N - 1 && g[x][y + 1] == '.') qx.emplace(x), qy.emplace(y + 1);
    }
    for(int i = 0; i < N; ++i) { // Compute cost
        for(int j = 0; j < N; ++j) {
            ll base = 1 + i + 1000 * j;
            if(g[i][j] == '|') res += base << 1LL;
            else if(g[i][j] == '-') res += base * 3LL;
            else if(g[i][j] == 'F') res += base * 5LL;
            else if(g[i][j] == '7') res += base * 7LL;
            else if(g[i][j] == 'L') res += base * 11LL;
            else if(g[i][j] == 'J') res += base * 13LL;
        }
    }
    cout << res;
}
