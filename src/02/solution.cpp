/*
 *      author: chitvs
 */

#include <bits/stdc++.h>
using namespace std;

#define pb push_back
#define ll long long

// Check if the number is made of exactly two repeated halves
bool checkTwoRepeats(ll number) {
    string s = to_string(number);
    size_t len = s.size();

    if (len % 2 != 0) return false;

    size_t halfLen = len / 2;
    string firstHalf = s.substr(0, halfLen);
    string secondHalf = s.substr(halfLen, halfLen);

    return firstHalf == secondHalf;
}

// Check if the number is made of a repeating block of any length (at least twice)
bool checkAnyRepeats(ll number) {
    string s = to_string(number);
    size_t len = s.size();

    for (size_t blockLen = 1; blockLen < len; blockLen++) {
        
        if (len % blockLen != 0) continue;

        string block = s.substr(0, blockLen);
        string repeated = "";
        size_t repeats = len / blockLen;
        
        for (size_t i = 0; i < repeats; i++) repeated += block;

        if (repeated == s) return true;
    }

    return false;
}

// Split a string by a delimiter into a vector
void splitString(const string& input, char delimiter, vector<string>& tokens) {
    istringstream stream(input);
    string token;

    while (getline(stream, token, delimiter)) tokens.pb(token);
}

ll part1() {
    ll cnt = 0;
    string inputLine;
    cin >> inputLine;

    vector<string> ranges;
    splitString(inputLine, ',', ranges);

    for (const string& rangeStr : ranges) {
        vector<string> endpoints;
        splitString(rangeStr, '-', endpoints);

        ll rangeStart = stoll(endpoints[0]);
        ll rangeEnd = stoll(endpoints[1]);

        for (ll id = rangeStart; id <= rangeEnd; id++)
            if (checkTwoRepeats(id)) cnt += id;
    }

    return cnt;
}

ll part2() {
    ll cnt = 0;
    string inputLine;
    cin >> inputLine;

    vector<string> ranges;
    splitString(inputLine, ',', ranges);

    for (const string& rangeStr : ranges) {
        vector<string> endpoints;
        splitString(rangeStr, '-', endpoints);

        ll rangeStart = stoll(endpoints[0]);
        ll rangeEnd = stoll(endpoints[1]);

        for (ll id = rangeStart; id <= rangeEnd; id++)
            if (checkAnyRepeats(id)) cnt += id;
    }

    return cnt;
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
