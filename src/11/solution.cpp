/*
 *      author: chitvs
 */

#include <bits/stdc++.h>
using namespace std;

#define pb push_back
#define ll long long

ll part1() {

    unordered_map<string, vector<string>> adj;
    string line;
    
    while(getline(cin, line)) {
        size_t colonPos = line.find(':');        
        string u = line.substr(0, colonPos);
        string remaining = line.substr(colonPos + 1);
        stringstream ss(remaining);
        string v;
        while(ss >> v) {
            adj[u].pb(v);
        }
    }
    
    unordered_map<string, ll> m;
    
    function<ll(string)> countPaths = [&](string u) -> ll {
        if (u == "out") return 1;
        
        if (m.count(u)) return m[u];
        
        ll totalPaths = 0;
        
        if (adj.find(u) != adj.end()) {
            for (const string& v : adj[u]) {
                totalPaths += countPaths(v);
            }
        }
        
        return m[u] = totalPaths;
    };
    
    return countPaths("you");
}

ll part2() {

    unordered_map<string, vector<string>> adj;
    string line;
    
    while(getline(cin, line)) {
        size_t colonPos = line.find(':');        
        string u = line.substr(0, colonPos);
        string remaining = line.substr(colonPos + 1);
        stringstream ss(remaining);
        string v;
        while(ss >> v) {
            adj[u].pb(v);
        }
    }

    auto getPathCount = [&](string src, string dst) -> ll {
        unordered_map<string, ll> m;
        
        function<ll(string)> dfs = [&](string u) -> ll {
            if (u == dst) return 1;
            if (m.count(u)) return m[u];
            
            ll cnt = 0;
            if (adj.count(u)) {
                for (const string& v : adj[u]) {
                    cnt += dfs(v);
                }
            }
            return m[u] = cnt;
        };
        
        return dfs(src);
    };

    string startNode = "svr"; 
    string endNode = "out";
    string mid1 = "dac";
    string mid2 = "fft";

    // svr -> dac -> fft -> out
    ll p1 = getPathCount(startNode, mid1) * getPathCount(mid1, mid2) * getPathCount(mid2, endNode);

    // svr -> fft -> dac -> out
    ll p2 = getPathCount(startNode, mid2) * getPathCount(mid2, mid1) * getPathCount(mid1, endNode);

    return p1 + p2;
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
