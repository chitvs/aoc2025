/*
 *      author: chitvs
 */

#include <bits/stdc++.h>
using namespace std;

#define pb push_back
#define ll long long

ll solve1(ll target, vector<ll>& nums) {
    int n = nums.size();
    int n1 = n/2, n2 = n - n1;

    unordered_map<ll,int> mp;
    mp.reserve(1<<n1);

    for (int m = 0; m < (1<<n1); m++) {
        ll x = 0; int c = 0;
        for (int i = 0; i < n1; i++)
            if (m & (1<<i)) { x ^= nums[i]; c++; }
        auto it = mp.find(x);
        if (it == mp.end() || c < it->second) mp[x] = c;
    }

    int ans = INT_MAX;
    for (int m = 0; m < (1<<n2); m++) {
        ll x = 0; int c = 0;
        for (int i = 0; i < n2; i++)
            if (m & (1<<i)) { x ^= nums[n1+i]; c++; }
        ll need = target ^ x;
        auto it = mp.find(need);
        if (it != mp.end()) ans = min(ans, c + it->second);
    }

    return ans == INT_MAX ? 0 : ans;
}

ll part1() {
    ll cnt = 0;
    string s;
    while (getline(cin, s)) {

        int p1 = s.find('['), p2 = s.find(']');

        string t = s.substr(p1+1, p2-p1-1);
        ll target = 0;
        for (int i = 0; i < t.size(); i++)
            if (t[i] == '#') target |= (1LL<<i);

        vector<ll> buttons;
        int cur = p2+1;

        while (1) {
            int o = s.find('(', cur), c = s.find(')', cur);
            if (o < 0 || (s.find('{') != -1 && o > s.find('{'))) break;

            string b = s.substr(o+1, c-o-1);
            replace(b.begin(), b.end(), ',', ' ');
            stringstream ss(b);

            ll x, mask = 0;
            while (ss >> x) mask |= (1LL<<x);
            buttons.pb(mask);

            cur = c+1;
        }

        cnt += solve1(target, buttons);
    }
    return cnt;
}

ll solve2(vector<ll>& b, vector<vector<int>>& btn) {
    int R = b.size(), C = btn.size();
    vector<vector<double>> a(R, vector<double>(C+1, 0));

    for (int j = 0; j < C; j++)
        for (int r : btn[j])
            if (r < R) a[r][j] = 1;

    for (int i = 0; i < R; i++) a[i][C] = b[i];

    int r = 0;
    vector<int> piv(C, -1);

    for (int j = 0; j < C && r < R; j++) {
        int sel = -1;
        for (int i = r; i < R; i++)
            if (fabs(a[i][j]) > 1e-9) { sel = i; break; }

        if (sel < 0) continue;

        swap(a[r], a[sel]);
        double div = a[r][j];
        for (int k = j; k <= C; k++) a[r][k] /= div;

        for (int i = 0; i < R; i++)
            if (i != r && fabs(a[i][j]) > 1e-9) {
                double f = a[i][j];
                for (int k = j; k <= C; k++) a[i][k] -= f*a[r][k];
            }

        piv[j] = r;
        r++;
    }

    vector<int> freev;
    for (int j = 0; j < C; j++)
        if (piv[j] == -1) freev.pb(j);

    vector<int> bound(freev.size());
    for (int i = 0; i < freev.size(); i++) {
        int j = freev[i], mn = INT_MAX;
        for (int r : btn[j]) mn = min(mn, (int)b[r]);
        bound[i] = (mn == INT_MAX ? 0 : mn);
    }

    ll best = -1;
    vector<double> fv(freev.size());

    function<void(int)> dfs = [&](int idx) {
        if (idx == fv.size()) {
            vector<double> x(C, 0);
            ll cur = 0;

            for (int i = 0; i < fv.size(); i++)
                x[freev[i]] = fv[i], cur += (ll)fv[i];

            for (int j = 0; j < C; j++) {
                if (piv[j] == -1) continue;

                int row = piv[j];
                double val = a[row][C];

                for (int k = j+1; k < C; k++)
                    val -= a[row][k] * x[k];

                if (val < -1e-6) return;
                double rv = round(val);
                if (fabs(rv - val) > 1e-6) return;

                x[j] = rv;
                cur += (ll)rv;
            }

            if (best == -1 || cur < best) best = cur;
            return;
        }

        for (int v = 0; v <= bound[idx]; v++) {
            fv[idx] = v;
            dfs(idx+1);
        }
    };

    dfs(0);
    return best < 0 ? 0 : best;
}

ll part2() {
    ll cnt = 0;
    string s;
    while (getline(cin, s)) {
        if (s.empty()) continue;

        int b1 = s.find('{'), b2 = s.find('}');
        if (b1 < 0) continue;

        string tmp = s.substr(b1+1, b2-b1-1);
        replace(tmp.begin(), tmp.end(), ',', ' ');
        stringstream ss(tmp);

        vector<ll> target;
        ll x;
        while (ss >> x) target.pb(x);

        vector<vector<int>> btn;
        int cur = s.find(']') + 1;

        while (1) {
            int o = s.find('(', cur), c = s.find(')', cur);
            if (o < 0 || o > b1) break;

            string b = s.substr(o+1, c-o-1);
            replace(b.begin(), b.end(), ',', ' ');
            stringstream sb(b);

            vector<int> v;
            while (sb >> x) v.pb(x);

            btn.pb(v);
            cur = c+1;
        }

        cnt += solve2(target, btn);
    }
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
