/*
 *      author: chitvs
 */

#include <bits/stdc++.h>
using namespace std;

int part1() {
    int cnt = 0;
    int start = 50;
    string command;
    
    while(cin >> command) {
        char where = command[0];
        int number = stoi(command.substr(1)); 
        int sign = (where == 'L') ? -1 : 1;

        int r = number % 100;

        start = (start + sign * r + 100) % 100;
        if (start == 0) cnt++;
    }
    
    return cnt;
}

int part2() {
    int cnt = 0;
    int start = 50;
    string command;
    
    while(cin >> command) {
        char where = command[0];
        int number = stoi(command.substr(1)); 
        int sign = (where == 'L') ? -1 : 1;
        
        int k = number / 100;
        cnt += k;
        
        int r = number % 100;
        
        if (r > 0) {
            int new_start = start + sign * r;

            if ((sign == 1 && new_start >= 100) || (sign == -1 && new_start < 1 && start > 0)) cnt++;

            start = (new_start % 100 + 100) % 100;
        }
    }
    
    return cnt;
}

int main() {
    ios::sync_with_stdio(false);
    cin.tie(nullptr);

    vector<string> all;
    string s;

    while (cin >> s)
        all.push_back(s);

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
