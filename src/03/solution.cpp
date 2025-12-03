/*
 *      author: chitvs
 */

#include <bits/stdc++.h>
using namespace std;

#define pb push_back
#define ll long long

ll part1() {
    ll total = 0;
    string s;

    while (cin >> s) {
        vector<int> v;
        for (char c : s) v.pb(c - '0');

        int max1 = -1, idx1 = -1;
        for (int i = 0; i < v.size(); i++) {
            if (v[i] > max1) {
                max1 = v[i];
                idx1 = i;
            }
        }

        int max2 = -1;
        for (int i = idx1 + 1; i < v.size(); i++) {
            max2 = max(max2, v[i]);
        }

        total += (max1 * 10 + max2);
    }

    return total;
}

ll part2() {
    ll total = 0;
    string s;

    while (cin >> s) {
        int n = s.size();
        int remove = n - 12;

        vector<char> st;
        st.reserve(n);

        for (char c : s) {
            while (!st.empty() && remove > 0 && st.back() < c) {
                st.pop_back();
                remove--;
            }
            st.pb(c);
        }

        while (remove > 0) {
            st.pop_back();
            remove--;
        }

        ll val = 0;
        for (int i = 0; i < 12; i++) {
            val = val * 10 + (st[i] - '0');
        }

        total += val;
    }

    return total;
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
