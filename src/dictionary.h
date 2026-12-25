#pragma once 

#include<bits/stdc++.h>

using namespace std;


class Dictionary
{

    private:
        unordered_map<string,uint16_t> codes;
        vector<string> names;

    public:

        uint16_t encode(const string& name);
        int find(const string& name) const;
        const string& decode(uint16_t code) const;
        int size() const;
        void save(ofstream& out) const;
        void load(ifstream& in);

};