#pragma once

#include <bits/stdc++.h>

using namespace std;

using Rows = vector<uint32_t>;

inline Rows allRows(size_t n) {
    Rows rows(n);
    for (size_t i = 0; i < n; i++) {
        rows[i] = i;
    }
    return rows;
}

template <typename T>
Rows filterBetween(const vector<T>& col, const Rows& rows, int64_t lo, int64_t hi) {
    Rows result;
    for (uint32_t r : rows) {
        if (col[r] >= lo && col[r] <= hi) {
            result.push_back(r);
        }
    }
    return result;
}

template <typename T>
Rows filterIn(const vector<T>& col, const Rows& rows, const vector<bool>& allowed) {
    Rows result;
    for (uint32_t r : rows) {
        if (allowed[col[r]]) {
            result.push_back(r);
        }
    }
    return result;
}