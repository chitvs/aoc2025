/*
 *      author: chitvs
 */

#include <bits/stdc++.h>
using namespace std;

#define pb push_back
#define ll long long

// Checks the 8 neighbors of a cell (i, j) to count the number of adjacent paper rolls ('@').
ll check(const vector<string>& v, int i, int j) {
    int t = 0;
    
    if (v.empty() || v[0].empty()) return 0;

    int rows = v.size();
    int cols = v[0].length();

    // Top-Center: (i-1, j)
    if (i > 0) { 
        if (v[i-1][j] == '@') t += 1;
    }

    // Top-Left: (i-1, j-1)
    if (i > 0 && j > 0) { 
        if (v[i-1][j-1] == '@') t += 1;
    }
    
    // Top-Right: (i-1, j+1)
    if (i > 0 && j < cols - 1) { 
        if (v[i-1][j+1] == '@') t += 1;
    }
    
    // Middle-Left: (i, j-1)
    if (j > 0) { 
        if (v[i][j-1] == '@') t += 1;
    }
    
    // Middle-Right: (i, j+1)
    if (j < cols - 1) { 
        if (v[i][j+1] == '@') t += 1;
    }
    
    // Bottom-Center: (i+1, j)
    if (i < rows - 1) { 
        if (v[i+1][j] == '@') t += 1;
    }
    
    // Bottom-Left: (i+1, j-1)
    if (i < rows - 1 && j > 0) { 
        if (v[i+1][j-1] == '@') t += 1;
    }
    
    // Bottom-Right: (i+1, j+1)
    if (i < rows - 1 && j < cols - 1) { 
        if (v[i+1][j+1] == '@') t += 1;
    }

    // Accessible if t < 4
    if (t < 4) return 1;
    else return 0;
}

ll part1() {
    ll total = 0;
    string ss;
    vector<string> v;

    while (cin >> ss) {
        v.pb(ss); 
    }

    if (v.empty() || v[0].empty()) return 0;

    int i = 0;
    for (const string& s : v) {
        int j = 0;
        for (char ch : s) {
            if (ch == '@') {
                total += check(v, i, j);
            }
            j++;
        }
        i++;
    }

    return total;
}

ll part2() {
    ll total_removed = 0;
    string ss;
    vector<string> v;

    while (cin >> ss) {
        v.pb(ss); 
    }

    if (v.empty() || v[0].empty()) return 0;

    int rows = v.size();
    int cols = v[0].length();
    bool removed;

    do {
        removed = false;
        
        vector<pair<int, int>> removable_v;

        for (int i = 0; i < rows; ++i) {
            for (int j = 0; j < cols; ++j) {
                if (v[i][j] == '@') {
                    if (check(v, i, j) == 1) {
                        removable_v.pb({i, j});
                    }
                }
            }
        }
        
        if (!removable_v.empty()) {
            removed = true;
            
            for (const auto& coord : removable_v) {
                int r = coord.first;
                int c = coord.second;
                
                v[r][c] = '.';
                total_removed++;
            }
        }

    } while (removed); 

    return total_removed;
}

int main() {
    ios::sync_with_stdio(false);
    cin.tie(nullptr);

    vector<string> all;
    string s;

    while (cin >> s)
        all.pb(s);

    // Run part 1
    {
        stringstream ss;
        for (auto &cmd : all) ss << cmd << "\n";
        cin.rdbuf(ss.rdbuf());
        cout << part1() << "\n";
    }

    // Run part 2
    {
        stringstream ss;
        for (auto &cmd : all) ss << cmd << "\n";
        cin.rdbuf(ss.rdbuf());
        cout << part2() << "\n";
    }

    return 0;
}
