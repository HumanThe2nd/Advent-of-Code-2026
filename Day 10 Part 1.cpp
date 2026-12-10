/*
Advent of Code: Day 10 - Part 1
Author: Dan Shan
Created: Dec 10, 2026

- BFS from each starting cell
- add cheapest cost per robot in a grid
- multiple total cost per grid 
*/
#include <bits/stdc++.h>
typedef long long ll;
using namespace std;
const int N = 5; // number of grids
const int dx[4] = {-1, 0, 1, 0}, dy[4] = {0, -1, 0, 1};
int main() {
    ios::sync_with_stdio(false);
    cin.tie(nullptr);
    ll res = 1;
    for(int _ = 0; _ < N; ++_) {
        int n = 0, m;
        ll c = 0;
        vector<string> s;
        queue<int> qx, qy, qt;
        do { // input grid
            string si;
            cin >> si;
            m = si.size();
            s.emplace_back(si);
            for(int i = 0; i < m; ++i) { 
                if(si[i] == 'S') {
                    qx.emplace(n);
                    qy.emplace(i);
                    qt.emplace(0);
                } 
            }
            ++n;
        } while(n == 1 || s.back() != string(m, '#'));
        vector<vector<int>> v(n, vector<int>(m, 0));
        cout << qx.size() << "\n";
        while(qx.size()) { // BFS 
            int xi = qx.front(), yi = qy.front(), ti = qt.front();
            qx.pop(); qy.pop(); qt.pop();
            if(v[xi][yi]) continue;
            v[xi][yi] = 1;
            if(s[xi][yi] == '@') c += ti;
            for(int i = 0; i < 4; ++i) {
                int xf = xi + dx[i], yf = yi + dy[i];
                if(!xf || !yf || xf >= n - 1 || yf >= m - 1
                || v[xf][yf] || s[xf][yf] == '#') continue; // invalid move
                qx.emplace(xf);
                qy.emplace(yf);
                qt.emplace(ti + 1);
            }
        }
        res *= c;
    }
    cout << res;
}
