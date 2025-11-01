#include <bits/stdc++.h>
using namespace std;

map<string, char> segToDigit = {
    {" _ | ||_|", '0'},
    {"     |  |", '1'},
    {" _  _||_ ", '2'},
    {" _  _| _|", '3'},
    {"   |_|  |", '4'},
    {" _ |_  _|", '5'},
    {" _ |_ |_|", '6'},
    {" _   |  |", '7'},
    {" _ |_||_|", '8'},
    {" _ |_| _|", '9'}
};

map<char, vector<int>> segBits = {
    {'0',{1,1,1,0,1,1,1}},
    {'1',{0,0,1,0,0,1,0}},
    {'2',{1,0,1,1,1,0,1}},
    {'3',{1,0,1,1,0,1,1}},
    {'4',{0,1,1,1,0,1,0}},
    {'5',{1,1,0,1,0,1,1}},
    {'6',{1,1,0,1,1,1,1}},
    {'7',{1,0,1,0,0,1,0}},
    {'8',{1,1,1,1,1,1,1}},
    {'9',{1,1,1,1,0,1,1}}
};

string parseInput(vector<string> &lines) {
    int maxLen = max({(int)lines[0].size(), (int)lines[1].size(), (int)lines[2].size()});
    for (auto &line : lines){
        while ((int)line.size() < maxLen){
            line += " ";
        }
    }
    
    string num = "";
    for (int i = 0; i < maxLen; i += 3) {
        string seg = "";
        for (int j = 0; j < 3; j++){
            seg += lines[j].substr(i, 3);
        }
        if (segToDigit.count(seg)){
            num += segToDigit[seg];
        }
    }
    return num;
}

int diffSeg(char a, char b) {
    int c = 0;
    for (int i = 0; i < 7; i++){
        if (segBits[a][i] != segBits[b][i]){
            c++;
        }
    }
    return c;
}

string modify(string s, int k) {
    int n = s.size();
    for (int i = 0; i < n && k > 0; i++) {
        for (char d = '0'; d <= '9'; d++) {
            int cost = diffSeg(s[i], d);
            if (cost <= k && d < s[i]) {
                s[i] = d;
                k -= cost;
                break;
            }
        }
    }
    return s;
}

int main() {
    vector<string> lines(3);
    for (int i = 0; i < 3; i++){
        getline(cin, lines[i]);
    }
    int k;
    cin >> k;

    string original = parseInput(lines);
    string modified = modify(original, k);

    string nextAnagram = modified;
    next_permutation(nextAnagram.begin(), nextAnagram.end());

    long long origNum = stoll(original);
    long long nextNum = stoll(nextAnagram);
    
    cout << abs(nextNum - origNum);
    return 0;
}
