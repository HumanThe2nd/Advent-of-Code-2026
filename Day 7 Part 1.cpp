/*
Advent of Code: Day 7 - Part 1
Author: Dan Shan
Created: Dec 7, 2026

- Each line gives a linear equation:
-   "A at x,y": A = (x, y)
-   "A is dx,dy from B" -> A - B = (dx, dy)
-   "A between B and C" -> 2A = B + C
- Gauss-Jordan elimination to solve all possible variables
- Retrieve index of "SHOVEL"
*/
#include <bits/stdc++.h>
using namespace std;

int N = 788;
int M = 3 * N; // max names
int RHS_X = M; // column holding the x right-hand side
int RHS_Y = M + 1; // column holding the y right-hand side

unordered_map<string, int> col; // name -> matrix column

int getCol(const string& name) { // col index
    if(!col.count(name)) {
        int next = col.size();
        col[name] = next;
    }
    return col[name];
}

// Parses "x,y" into the right-hand side of the given row
void setRhs(vector<double>& row, const string& pair) {
    int split = pair.find(',');
    row[RHS_X] = stoi(pair.substr(0, split));
    row[RHS_Y] = stoi(pair.substr(split + 1));
}

int main() {
    ios::sync_with_stdio(false);
    cin.tie(nullptr);

    vector<vector<double>> A(N, vector<double>(M + 2, 0));

    // Build one equation per line
    for(int r = 0; r < N; ++r) {
        string name, word;
        cin >> name >> word >> word; // skip "is"
        int a = getCol(name);

        if(word[0] == 'a') { // at: A = (x, y)
            string coords;
            cin >> coords;
            A[r][a] = 1;
            setRhs(A[r], coords);
        }
        else if(word[0] == 'b') { // between: 2A - B - C = 0
            string b, c;
            cin >> b >> c >> c; // skip "and"
            A[r][a] += 2;
            A[r][getCol(b)] -= 1;
            A[r][getCol(c)] -= 1;
        }
        else { // word is the offset: A - B = (dx, dy)
            string b;
            cin >> b >> b; // skip "from"
            A[r][a] += 1;
            A[r][getCol(b)] -= 1;
            setRhs(A[r], word);
        }
    }

    // Gauss-Jordan elimination
    vector<int> pivotRow(M, -1); // pivotRow[c] = pivot: col[c]
    int row = 0;
    for(int c = 0; c < M && row < N; ++c) { 
        int best = row;
        for(int r = row; r < N; ++r) { // find pivot row
            if(fabs(A[r][c]) > fabs(A[best][c])) best = r;
        }
        if(fabs(A[best][c]) < 1e-9) continue; // no pivot: undetermined
        swap(A[best], A[row]);
        double pivot = A[row][c];
        for(int k = 0; k < M + 2; ++k) // Scale to pivot row
            A[row][k] /= pivot;
        for(int r = 0; r < N; ++r) { // remove name from other rows
            if(r == row || fabs(A[r][c]) < 1e-12) continue;
            double factor = A[r][c];
            for(int k = 0; k < M + 2; ++k) A[r][k] -= factor * A[row][k];
        }
        pivotRow[c] = row;
        ++row;
    }

    // X's row now reads: X = (rhs x, rhs y)
    int r = pivotRow[col["SHOVEL"]];
    cout << A[r][RHS_X] << ',' << A[r][RHS_Y] << '\n';
}
