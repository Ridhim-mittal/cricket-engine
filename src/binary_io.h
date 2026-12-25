#pragma once

#include <bits/stdc++.h>

using namespace std;

template <typename T>
void writeColumn(ofstream& out, const vector<T>& col) {
    uint64_t n = col.size();
    out.write(reinterpret_cast<const char*>(&n), sizeof(n));
    out.write(reinterpret_cast<const char*>(col.data()), n * sizeof(T));
}

template <typename T>
void readColumn(ifstream& in, vector<T>& col) {
    uint64_t n = 0;
    in.read(reinterpret_cast<char*>(&n), sizeof(n));
    if (!in) throw runtime_error("File is damaged");
    col.resize(n);
    in.read(reinterpret_cast<char*>(col.data()), n * sizeof(T));
    if (!in) throw runtime_error("File is damaged");
}

inline void writeNames(ofstream& out, const vector<string>& names) {
    uint64_t n = names.size();
    out.write(reinterpret_cast<const char*>(&n), sizeof(n));
    for (const string& s : names) {
        uint32_t length = s.size();
        out.write(reinterpret_cast<const char*>(&length), sizeof(length));
        out.write(s.data(), length);
    }
}

inline void readNames(ifstream& in, vector<string>& names) {
    uint64_t n = 0;
    in.read(reinterpret_cast<char*>(&n), sizeof(n));
    if (!in) throw runtime_error("File is damaged");
    names.clear();
    for (uint64_t i = 0; i < n; i++) {
        uint32_t length = 0;
        in.read(reinterpret_cast<char*>(&length), sizeof(length));
        if (!in) throw runtime_error("File is damaged");
        string s(length, ' ');
        in.read(&s[0], length);
        if (!in) throw runtime_error("File is damaged");
        names.push_back(s);
    }
}
