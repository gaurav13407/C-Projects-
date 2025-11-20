#include<bits/stdc++.h>
using namespace std;
#include<iostream>
int main(){
    vector<int>v;
    string s;
    cout << "Enter the expression: ";
    cin >> s;
    int n=s.size();

        for(char c: s){
            cout<<"Character: "<<c<<endl;
            int temp=c-'0';
            v.push_back(temp);
    
    }
    for(int i=0;i<v.size();i++){
        cout << v[i] << ",";
    }
    return 0;
}