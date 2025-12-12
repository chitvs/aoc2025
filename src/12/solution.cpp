/*
 *      author: chitvs
 */

#include <bits/stdc++.h>
using namespace std;

#define pb push_back
#define ll long long

using pii = pair<int,int>;
using Shape = vector<pii>;

static Shape normalize(Shape s) {
    int minr = INT_MAX, minc = INT_MAX;

    for (auto &p : s) {
        minr = min(minr, p.first);
        minc = min(minc, p.second);
    }

    for (auto &p : s) {
        p.first  -= minr;
        p.second -= minc;
    }

    sort(s.begin(), s.end());
    return s;
}

static vector<Shape> generateVariations(const vector<string> &raw) {
    Shape base;

    for (int r = 0; r < (int)raw.size(); r++)
        for (int c = 0; c < (int)raw[r].size(); c++)
            if (raw[r][c] == '#') base.pb({r, c});

    vector<Shape> vars;

    auto add = [&](const Shape &s) {
        vars.pb(normalize(s));
    };

    Shape cur = base;
    for (int k = 0; k < 4; k++) {
        add(cur);
        Shape next;
        for (auto &p : cur) next.pb({p.second, -p.first});
        cur = next;
    }

    cur.clear();
    for (auto &p : base) cur.pb({p.first, -p.second});

    for (int k = 0; k < 4; k++) {
        add(cur);
        Shape next;
        for (auto &p : cur) next.pb({p.second, -p.first});
        cur = next;
    }

    sort(vars.begin(), vars.end());
    vars.erase(unique(vars.begin(), vars.end()), vars.end());

    return vars;
}

ll part1() {

    vector<string> lines;
    string line;
    while (getline(cin, line)) lines.pb(line);

    vector<vector<Shape>> shapes;
    int idx = 0;

    while (idx < (int)lines.size()) {
        string &s = lines[idx];

        bool isHeader = (s.find(':') != string::npos && s.find('x') == string::npos);
        if (!isHeader) break;

        idx++; 

        vector<string> block;
        while (idx < (int)lines.size() && lines[idx].find(':') == string::npos) block.pb(lines[idx++]);

        shapes.pb(generateVariations(block));
    }

    ll validRegions = 0;

    for (; idx < lines.size(); idx++) {
        string &s = lines[idx];

        int colon = s.find(':');
        int xpos  = s.find('x');

        int W = stoi(s.substr(0, xpos));
        int H = stoi(s.substr(xpos + 1, colon - xpos - 1));

        vector<int> counts; 
        stringstream ss(s.substr(colon + 1));
        int x;
        while (ss >> x) counts.pb(x);

        vector<int> presents;
        for (int id = 0; id < (int)counts.size(); id++)
            for (int k = 0; k < counts[id]; k++)
                presents.pb(id);

        sort(presents.begin(), presents.end(), [&](int a, int b) {
                return shapes[a][0].size() > shapes[b][0].size();
        });

        int requiredArea = 0;
        for (int id : presents) requiredArea += shapes[id][0].size();
        if (requiredArea > W * H) continue;

        vector<vector<char>> grid(H, vector<char>(W, 0));

        function<bool(int,int)> solve = [&](int posIndex, int lastPos) -> bool {

            if (posIndex == presents.size()) return true;

            int shapeId = presents[posIndex];
            int startPos = (posIndex > 0 && presents[posIndex] == presents[posIndex - 1]) ? lastPos : 0;

            for (const Shape &variant : shapes[shapeId]) {

                int maxr = 0, maxc = 0;
                for (auto &p : variant) {
                    maxr = max(maxr, p.first);
                    maxc = max(maxc, p.second);
                }

                for (int flat = startPos; flat < W * H; flat++) {
                    int r = flat / W;
                    int c = flat % W;

                    bool fits = true;

                    for (auto &p : variant)
                        grid[r + p.first][c + p.second] = 1;

                    if (solve(posIndex + 1, flat))
                        return true;

                    for (auto &p : variant)
                        grid[r + p.first][c + p.second] = 0;
                }
            }

            return false;
        };

        if (solve(0, 0)) validRegions++;
    }

    return validRegions;
}

int main() {
    ios::sync_with_stdio(false);
    cin.tie(nullptr);

    vector<string> all;
    string s;

    while (getline(cin, s)) {
        all.pb(s);
    }

    {
        stringstream ss;
        for (auto &cmd : all) ss << cmd << "\n";
        cin.rdbuf(ss.rdbuf());
        cout << part1() << "\n";
    }

    return 0;
}
