/*
 *      author: chitvs
 */

#include <bits/stdc++.h>
using namespace std;

#define pb push_back
#define ll long long

struct P { ll x, y; };

// Check if a point (x, y) is inside the polygon
bool isInside(double x, double y, const vector<P>& pts) {
    int intersections = 0;
    int n = pts.size();
    for (int i = 0; i < n; i++) {
        P p1 = pts[i];
        P p2 = pts[(i + 1) % n]; 
        
        if ((p1.y > y) != (p2.y > y)) {
            double intersectX = (p2.x - p1.x) * (y - p1.y) / (double)(p2.y - p1.y) + p1.x;
            if (x < intersectX) intersections++;
        }
    }
    return (intersections % 2 == 1);
}

// Check if rectangle is valid
bool isValid(P c1, P c2, const vector<P>& pts) {
    ll x1 = min(c1.x, c2.x);
    ll x2 = max(c1.x, c2.x);
    ll y1 = min(c1.y, c2.y);
    ll y2 = max(c1.y, c2.y);

    int n = pts.size();

    for (int i = 0; i < n; i++) {
        P p1 = pts[i];
        P p2 = pts[(i + 1) % n];

        if (p1.x == p2.x) { 
            if (p1.x > x1 && p1.x < x2) {
                if (max(min(p1.y, p2.y), y1) < min(max(p1.y, p2.y), y2)) return false;
            }
        } else if (p1.y == p2.y) { 
            if (p1.y > y1 && p1.y < y2) {
                if (max(min(p1.x, p2.x), x1) < min(max(p1.x, p2.x), x2)) return false;
            }
        }
    }

    return isInside((x1 + x2) / 2.0, (y1 + y2) / 2.0, pts);
}

ll part1() {
    vector<P> points;
    string s;
    ll area;

    while (getline(cin, s)) {
        for (char &c : s) if (c == ',') c = ' ';
        stringstream ss(s);
        ll x, y;
        if (ss >> x >> y) points.pb({x, y});
    }

    ll n = points.size();
    ll maxVal = 0;

    for (ll i=0; i<n; i++) {
        for (ll j=0; j<n; j++) {
            ll w = abs(points[j].x - points[i].x) + 1;
            ll h = abs(points[j].y - points[i].y) + 1;
            area = w * h;
            if (area > maxVal) maxVal = area;
        }
    }

    return maxVal;
}

ll part2() {
    vector<P> points;
    string s;

    while (getline(cin, s)) {
        for (char &c : s) if (c == ',') c = ' ';
        stringstream ss(s);
        ll x, y;
        if (ss >> x >> y) points.pb({x, y});
    }

    ll n = points.size();
    ll maxVal = 0;

    for (ll i=0; i<n; i++) {
        for (ll j=0; j<n; j++) {
            ll w = abs(points[j].x - points[i].x) + 1;
            ll h = abs(points[j].y - points[i].y) + 1;
            ll area = w * h;

            if (isValid(points[i], points[j], points)) {
                 if (area > maxVal) maxVal = area;
            }
        }
    }

    return maxVal;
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
