#include<bits/stdc++.h>
using namespace std;

map<string,char> seg={
    {" _ | ||_|",'0'},
    {"     |  |",'1'},
    {" _  _||_ ",'2'},
    {" _  _| _|",'3'},
    {"   |_|  |",'4'},
    {" _ |_  _|",'5'},
    {" _ |_ |_|",'6'},
    {" _   |  |",'7'},
    {" _ |_||_|",'8'},
    {" _ |_| _|",'9'}
};

map<char,vector<int>> bits={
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

string parse(vector<string> &v){
    int m=max({(int)v[0].size(),(int)v[1].size(),(int)v[2].size()});
    for(int i=0;i<3;i++){
        while((int)v[i].size()<m){
            v[i]+=" ";
        }
    }
    string r="";
    for(int i=0;i<m;i+=3){
        string s="";
        for(int j=0;j<3;j++){
            s+=v[j].substr(i,3);
        }
        if(seg.count(s)){
            r+=seg[s];
        }
    }
    return r;
}

int cost(char a,char b){
    int c=0;
    for(int i=0;i<7;i++){
        if(bits[a][i]!=bits[b][i]){
            c++;
        }
    }
    return c;
}

string mod(string s,int k){
    for(int i=0;i<(int)s.size()&&k>0;i++){
        for(char d='0';d<='9';d++){
            int c=cost(s[i],d);
            if(c<=k&&d<s[i]){
                s[i]=d;
                k-=c;
                break;
            }
        }
    }
    return s;
}

int main(){
    vector<string> v(3);
    for(int i=0;i<3;i++){
        getline(cin,v[i]);
    }
    int k;
    cin>>k;
    string orig=parse(v);
    string m=mod(orig,k);
    string nxt=m;
    next_permutation(nxt.begin(),nxt.end());
    long long o=stoll(orig);
    long long n=stoll(nxt);
    cout<<abs(n-o);
    return 0;
}
