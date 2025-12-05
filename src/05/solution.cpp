/*
 *      author: chitvs
 */

#include <bits/stdc++.h>
using namespace std;

#define pb push_back
#define ll long long

struct Range {
    ll start;
    ll end;
};

bool compareRanges(const Range& a, const Range& b) {
    return a.start < b.start;
}

vector<Range> read_ranges(istream& s) {
    vector<Range> ranges;
    string line;

    while (getline(s, line) && !line.empty()) {
        size_t p = line.find('-');

        ll start = stoll(line.substr(0, p));
        ll end = stoll(line.substr(p + 1));
        
        ranges.pb({start, end});
    }
    return ranges;
}

ll part1() {

    vector<Range> ranges = read_ranges(cin);
        
    ll cnt = 0;
    ll id;

    while (cin >> id) {
        bool fresh = false;
        
        for (const auto& range : ranges) {
            if (id >= range.start && id <= range.end) {
                fresh = true;
                break;
            }
        }
        
        if (fresh) cnt++;
    }

    return cnt;
}

ll part2() {
    vector<Range> ranges = read_ranges(cin);
        
    sort(ranges.begin(), ranges.end(), compareRanges);
    
    ll cnt = 0;
    
    ll curr_start = ranges[0].start;
    ll curr_end = ranges[0].end;

    for (size_t i = 1; i < ranges.size(); i++) {
        const auto& next = ranges[i];
        
        if (next.start <= curr_end + 1) {
            curr_end = max(curr_end, next.end);
        } else {
            cnt += (curr_end - curr_start + 1);
            
            curr_start = next.start;
            curr_end = next.end;
        }
    }
    
    cnt += (curr_end - curr_start + 1);
    
    return cnt;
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
