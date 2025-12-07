/*
 *      author: chitvs
 */

#include <bits/stdc++.h>
using namespace std;

#define pb push_back
#define ll long long

ll part1() {
    
    vector<string> m;
    string s;

    while (getline(cin, s)) {
        m.push_back(s);
    }

    int w = m[0].size();
    int h = m.size();
    int sr = -1;
    int sc = -1;

    for (int r = 0; r < h; r++) {
        size_t s_pos = m[r].find('S');
        if (s_pos != 0) {
            sr = r;
            sc = s_pos;
            break;
        }
    }

    set<int> bc;
    bc.insert(sc);
    
    ll cnt = 0;

    for (int r = sr + 1; r < h; ++r) {
        
        const string& s_r = m[r];
        set<int> nbc;

        for (int c : bc) {

            if (s_r[c] == '^') {

                cnt += 1; 

                if (c > 0) nbc.insert(c - 1);
                if (c < w - 1) nbc.insert(c + 1);

            } 
            
            else nbc.insert(c);
        }

        bc = nbc;
        
        if (bc.empty()) break;
    }

    return cnt;
}

ll part2() {
    
    vector<string> m;
    string s;

    while (getline(cin, s)) {
        m.push_back(s);
    }

    int w = m[0].size();
    int h = m.size();
    int sr = -1;
    int sc = -1;

    for (int r = 0; r < h; r++) {
        size_t s_pos = m[r].find('S');
        if (s_pos != 0) {
            sr = r;
            sc = s_pos;
            break;
        }
    }

    vector<ll> tc(w, 0);
    tc[sc] = 1;
    
    for (int r = sr + 1; r < h; ++r) {
        
        const string& s_r = m[r];
        vector<ll> ntc(w, 0);

        for (int c = 0; c < w; ++c) {
            
            ll t = tc[c];

            if (s_r[c] == '^') {
                
                if (c > 0) ntc[c - 1] += t;
                if (c < w - 1) ntc[c + 1] += t;
                
            } 
            
            else ntc[c] += t;
        }

        tc = ntc; 
        ll tot = 0;
        for (ll t : tc) tot += t;
    }

    ll f = 0;

    for (ll t : tc) f += t;

    return f;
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
