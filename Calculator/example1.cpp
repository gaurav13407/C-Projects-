#include<iostream>
#include<bits/stdc++.h>
using namespace std;

vector<string> tokenize(const string &s){
    vector<string> tokens;
    int n=s.size();
    for(size_t i=0;i<n;){
        if(isspace(s[i])){
            ++i;
            continue;
        }
        if(isdigit(s[i])){
            int j=i;
            while(j<n && isdigit(s[j]))j++;
                string num=s.substr(i,j-i);
                tokens.push_back(num);
                i=j;
                continue;
            
        }
        if(s[i]=='+'|| s[i]=='-' || s[i]=='/' || s[i]=='*' || s[i]=='(' || s[i]==')'){
            tokens.push_back(string(1,s[i]));
            ++i;
            continue;
        }
        cout<< "Invalid character: " << s[i] << endl;
        i++;
    }
    return tokens;

}

vector<double> convert(const vector<string> &tokens){
    vector<double> numbers;
    for(const string &t: tokens){
        try{
            double num=stod(t);
            numbers.push_back(num);
        }catch(...){
            // not a number, skip
        }
    }
    return numbers;
}

int main(){
    string s;
    cout << "Enter the expression: ";
    getline(cin,s);
    vector<string> tokens=tokenize(s);
    vector<double> numbers=convert(tokens);
    cout << "Tokens: ";
    for(auto &t: numbers){
        cout << t << ",";
    }
    return 0;
}