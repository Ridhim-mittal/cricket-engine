//same as group by in sql

#pragma once

#include"filter.h"


template <typename K, typename V>

vector<int64_t> groupSum(const vector<K>& key, const vector<V>& value, const Rows& rows, size_t groups)
{
    vector<int64_t> totals(groups, 0);
    for (auto r : rows) {
        totals[key[r]] += value[r];
    }
    return totals;
}

template <typename K>

vector<int64_t> groupCount(const vector<K>& key, const Rows& rows, size_t groups)
{
    vector<int64_t> totals(groups,0);
    for(auto r : rows)
    {
        totals[key[r]]++;
    }

    return totals;

}