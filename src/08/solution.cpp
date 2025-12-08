/*
 *      author: chitvs
 */

#include <bits/stdc++.h>
using namespace std;

#define pb push_back
#define ll long long

ll part1() {

    struct P { ll x, y, z; };
    vector<P> points;
    string s;

    while (getline(cin, s)) {
        for (char &c : s) if (c == ',') c = ' ';
        stringstream ss(s);
        ll x, y, z;
        if (ss >> x >> y >> z) points.pb({x, y, z});
    }

    int n = points.size();

    struct E { int u, v; ll w; };
    vector<E> edges;
    
    for (int i = 0; i < n; i++) {
        for (int j = i + 1; j < n; j++) {
            ll dx = points[i].x - points[j].x;
            ll dy = points[i].y - points[j].y;
            ll dz = points[i].z - points[j].z;
            edges.pb({i, j, dx*dx + dy*dy + dz*dz});
        }
    }

    sort(edges.begin(), edges.end(), [](const E& a, const E& b) {
        return a.w < b.w;
    });

    vector<int> p(n), sz(n, 1);
    iota(p.begin(), p.end(), 0);

    function<int(int)> find = [&](int i) {
        return p[i] == i ? i : p[i] = find(p[i]);
    };

    for (int i = 0; i < 1000; i++) {
        int u = find(edges[i].u), v = find(edges[i].v);
        if (u != v) {
            if (sz[u] < sz[v]) swap(u, v);
            p[v] = u;
            sz[u] += sz[v];
        }
    }

    vector<ll> cs;
    for (int i = 0; i < n; ++i) 
        if (p[i] == i) cs.pb(sz[i]);

    sort(cs.rbegin(), cs.rend());

    ll cnt = 1;
    for (int i = 0; i < 3; i++) cnt *= cs[i];

    return cnt;
}

ll part2() {
    
    struct P { ll x, y, z; };
    vector<P> points;
    string s;

    while (getline(cin, s)) {
        for (char &c : s) if (c == ',') c = ' ';
        stringstream ss(s);
        ll x, y, z;
        if (ss >> x >> y >> z) points.pb({x, y, z});
    }

    int n = points.size();

    struct E { int u, v; ll w; };
    vector<E> edges;
    
    for (int i = 0; i < n; i++) {
        for (int j = i + 1; j < n; j++) {
            ll dx = points[i].x - points[j].x;
            ll dy = points[i].y - points[j].y;
            ll dz = points[i].z - points[j].z;
            edges.pb({i, j, dx*dx + dy*dy + dz*dz});
        }
    }

    sort(edges.begin(), edges.end(), [](const E& a, const E& b) {
        return a.w < b.w;
    });

    vector<int> p(n), sz(n, 1);
    iota(p.begin(), p.end(), 0);

    function<int(int)> find = [&](int i) {
        return p[i] == i ? i : p[i] = find(p[i]);
    };

    for (const auto& e : edges) {
        int u = find(e.u), v = find(e.v);
        if (u != v) {
            p[u] = v;
            if (--n == 1) return points[e.u].x * points[e.v].x;
        }
    }

    return 0;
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
