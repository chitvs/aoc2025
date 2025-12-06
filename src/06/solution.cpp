/*
 *      author: chitvs
 */

#include <bits/stdc++.h>
using namespace std;

#define pb push_back
#define ll long long

// Split a string by white spaces into a vector
void splitStringByWhitespace(const string& input, vector<string>& tokens) {
    istringstream stream(input);
    string token;

    while (stream >> token) {
        tokens.push_back(token);
    }
}

ll part1() {

    string line;
    vector<vector<string>> lines; 
    ll cnt = 0;

    while (getline(cin, line)) {
        vector<string> tokens;
        splitStringByWhitespace(line, tokens);
        lines.pb(tokens);
    }

    ll k = lines.size() - 1;

    for (int i=0; i<lines[0].size(); i++) {

        if (lines[k][i] == "*") {

            ll n = stoll(lines[0][i]);

            for (ll j=1; j<k; j++) 
                n *= stoll(lines[j][i]);
            
            cnt += n;
        }

        else for (ll j=0; j<k; j++) 
            cnt += stoll(lines[j][i]);
    }

    return cnt;
}

ll part2() {
    
    vector<string> strNums;
    string ops;
    string line;

    while (getline(cin, line)) {
        if (line.size() && (line[0] == '+' || line[0] == '*'))
            ops = line;
        else
            strNums.push_back(line);
    }

    ll ans = 0;

    int maxSize = 0;
    for (auto &s : strNums)
        maxSize = max(maxSize, (int)s.size());

    vector<ll> positions(maxSize, 0);

    for (int r = 0; r < (int)strNums.size(); r++) {
        for (int c = 0; c < (int)strNums[r].size(); c++) {
            if (strNums[r][c] >= '0' && strNums[r][c] <= '9') {
                int v = strNums[r][c] - '0';
                positions[c] = positions[c] * 10 + v;
            }
        }
    }

    ll currAns = 0;
    int opType = -1;

    while ((int)ops.size() < maxSize)
        ops += ' ';

    for (int i = 0; i < (int)ops.size(); i++) {
        char op = ops[i];
        if (op == '+' || op == '*') {
            opType = (op == '+') ? 1 : 0;
            currAns = positions[i];
        }
        else if (positions[i] == 0) {
            ans += currAns;
        }
        else {
            if (opType == 1)
                currAns += positions[i];
            else
                currAns *= positions[i];
        }
    }

    ans += currAns;

    return ans;
}

int main() {
    ios::sync_with_stdio(false);
    cin.tie(nullptr);

    vector<string> all;
    string s;
    
    while (getline(cin, s)) {
        all.pb(s);
    }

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
