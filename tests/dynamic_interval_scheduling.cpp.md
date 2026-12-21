---
data:
  _extendedDependsOn:
  - icon: ':warning:'
    path: daily/data-structure/DynamicIntervalScheduling.hpp
    title: "\u52D5\u7684\u533A\u9593\u30B9\u30B1\u30B8\u30E5\u30FC\u30EA\u30F3\u30B0\
      \ (DynamicIntervalScheduling)"
  _extendedRequiredBy: []
  _extendedVerifiedWith: []
  _isVerificationFailed: false
  _pathExtension: cpp
  _verificationStatusIcon: ':warning:'
  attributes:
    links: []
  bundledCode: "#line 2 \"daily/data-structure/DynamicIntervalScheduling.hpp\"\n//\
    \ https://28q.github.io/eezCPLibrary/daily/data-structure/DynamicIntervalScheduling.hpp.html\n\
    \n#include <algorithm>\n#include <cassert>\n#include <cmath>\n#include <numeric>\n\
    #include <utility>\n#include <vector>\n\nnamespace eez::daily {\n\n// Maximum\
    \ number of disjoint active intervals contained in [l, r).\n// IDs are input positions.\
    \ Touching endpoints are compatible.\nclass DynamicIntervalScheduling {\n    using\
    \ Time = long long;\n    struct Entry {\n        Time start, end;\n        int\
    \ id, next, length;\n        Time finish;\n    };\n    std::vector<std::pair<Time,\
    \ Time>> jobs;\n    std::vector<int> order, block;\n    std::vector<char> active;\n\
    \    int width;\n    std::vector<std::vector<Entry>> blocks;\n\n    void rebuild(int\
    \ b) {\n        auto& a = blocks[b];\n        a.clear();\n        const int first\
    \ = b * width;\n        const int size = std::min(width, int(order.size()) - first);\n\
    \        for (int k = first; k < first + size; ++k) {\n            int id = order[k];\n\
    \            auto [s, e] = jobs[id];\n            // An earlier finish with a\
    \ later/equal start dominates this job.\n            if (active[id] && (a.empty()\
    \ || a.back().start < s))\n                a.push_back({s, e, id, 0, 1, e});\n\
    \        }\n        // Both starts and ends are monotone, and start < end ensures\
    \ next > i.\n        int n = int(a.size()), j = 0;\n        for (auto& x : a)\
    \ {\n            while (j < n && a[j].start < x.end) ++j;\n            x.next\
    \ = j;\n        }\n        for (int i = n - 1; i >= 0; --i) {\n            if\
    \ (a[i].next == n) continue;\n            const auto& y = a[a[i].next];\n    \
    \        a[i].length += y.length;\n            a[i].finish = y.finish;\n     \
    \   }\n    }\n\n    int query(Time l, Time r, std::vector<int>* ids) const {\n\
    \        int ans = 0;\n        for (const auto& a : blocks) {\n            if\
    \ (l >= r) break;\n            if (a.empty() || a.back().start < l) continue;\n\
    \            auto it = l <= a.front().start ? a.begin() : std::lower_bound(a.begin(),\
    \ a.end(), l,\n                [](const Entry& x, Time t) { return x.start < t;\
    \ });\n            if (!ids && it->finish <= r) {\n                ans += it->length;\n\
    \                l = it->finish;\n                continue;\n            }\n \
    \           // Only the final, truncated chain needs traversal for count().\n\
    \            for (; it != a.end(); it = a.begin() + it->next) {\n            \
    \    if (it->end > r) return ans;\n                if (ids) ids->push_back(it->id);\n\
    \                ++ans;\n                l = it->end;\n            }\n       \
    \ }\n        return ans;\n    }\n\npublic:\n    explicit DynamicIntervalScheduling(std::vector<std::pair<Time,\
    \ Time>> intervals,\n                                       bool initially_active\
    \ = true)\n        : jobs(std::move(intervals)), order(jobs.size()), block(jobs.size()),\n\
    \          active(jobs.size(), initially_active), width(1 + int(std::sqrt(jobs.size()))),\n\
    \          blocks((jobs.size() + width - 1) / width) {\n        std::iota(order.begin(),\
    \ order.end(), 0);\n        std::sort(order.begin(), order.end(), [&](int i, int\
    \ j) {\n            auto [s, e] = jobs[i];\n            auto [t, f] = jobs[j];\n\
    \            return e != f ? e < f : s != t ? s > t : i < j;\n        });\n  \
    \      for (int k = 0; k < int(order.size()); ++k) {\n            int id = order[k];\n\
    \            assert(jobs[id].first < jobs[id].second);\n            block[id]\
    \ = k / width;\n        }\n        for (int b = 0; b < int(blocks.size()); ++b)\
    \ rebuild(b);\n    }\n\n    void set(int id, bool enabled) {\n        assert(0\
    \ <= id && id < int(jobs.size()));\n        if (active[id] == enabled) return;\n\
    \        active[id] = enabled;\n        rebuild(block[id]);\n    }\n\n    int\
    \ count(Time l, Time r) const { return query(l, r, nullptr); }\n\n    std::vector<int>\
    \ select(Time l, Time r) const {\n        std::vector<int> ids;\n        query(l,\
    \ r, &ids);\n        return ids;\n    }\n};\n\n}  // namespace eez::daily\n#line\
    \ 2 \"tests/dynamic_interval_scheduling.cpp\"\n\n#line 4 \"tests/dynamic_interval_scheduling.cpp\"\
    \n#include <climits>\n#include <map>\n#include <random>\n\nusing eez::daily::DynamicIntervalScheduling;\n\
    using Jobs = std::vector<std::pair<long long, long long>>;\n\n// Independent DAG\
    \ DP: at each endpoint either wait or take a job ending here.\nstatic void check(const\
    \ DynamicIntervalScheduling& ds, const Jobs& jobs,\n                  const std::vector<bool>&\
    \ active, long long l, long long r) {\n    std::map<long long, int> dp;\n    for\
    \ (auto [s, e] : jobs) dp[s] = dp[e] = 0;\n    int best = 0;\n    for (auto& [t,\
    \ value] : dp) {\n        value = best;\n        for (int i = 0; i < int(jobs.size());\
    \ ++i) {\n            auto [s, e] = jobs[i];\n            if (active[i] && l <=\
    \ s && e == t && t <= r)\n                value = std::max(value, dp.at(s) + 1);\n\
    \        }\n        best = value;\n    }\n    assert(ds.count(l, r) == best);\n\
    \    auto ids = ds.select(l, r);\n    assert(int(ids.size()) == best);\n    for\
    \ (int i : ids) {\n        assert(0 <= i && i < int(jobs.size()) && active[i]);\n\
    \        auto [s, e] = jobs[i];\n        assert(l <= s && e <= r);\n        l\
    \ = e;\n    }\n}\n\nint main() {\n    Jobs edge{{0, 2}, {LLONG_MIN, 0}, {2, LLONG_MAX},\
    \ {0, 2}, {-1, 2}};\n    DynamicIntervalScheduling ds(edge);\n    check(ds, edge,\
    \ std::vector<bool>(5, true), LLONG_MIN, LLONG_MAX);\n    assert((ds.select(LLONG_MIN,\
    \ LLONG_MAX) == std::vector<int>{1, 0, 2}));\n    ds.set(0, false);\n    assert((ds.select(0,\
    \ 2) == std::vector<int>{3}));\n    ds.set(3, false);\n    assert(ds.count(0,\
    \ 2) == 0 && ds.count(-1, 2) == 1);\n\n    std::mt19937 rng(712367);\n    for\
    \ (int n : {0, 1, 2, 7, 16, 35, 100}) {\n        for (bool initial : {false, true})\
    \ {\n            Jobs jobs;\n            for (int i = 0; i < n; ++i) {\n     \
    \           int s = int(rng() % 40) - 20;\n                jobs.emplace_back(s,\
    \ s + 1 + int(rng() % 10));\n            }\n            DynamicIntervalScheduling\
    \ schedule(jobs, initial);\n            std::vector<bool> active(n, initial);\n\
    \            for (int q = 0; q < 500; ++q) {\n                if (n) {\n     \
    \               int i = int(rng() % n);\n                    active[i] = rng()\
    \ % 2;\n                    schedule.set(i, active[i]);\n                }\n \
    \               int l = int(rng() % 51) - 20, r = int(rng() % 51) - 20;\n    \
    \            if (q % 5 && l > r) std::swap(l, r);\n                check(schedule,\
    \ jobs, active, l, r);\n            }\n        }\n    }\n\n    Jobs chain;\n \
    \   for (int i = 0; i < 100000; ++i) chain.emplace_back(i, i + 1);\n    DynamicIntervalScheduling\
    \ large(std::move(chain));\n    assert(large.count(0, 100000) == 100000);\n  \
    \  large.set(50000, false);\n    assert(large.count(121, 99001) == 99001 - 121\
    \ - 1);\n}\n"
  code: "#include \"../daily/data-structure/DynamicIntervalScheduling.hpp\"\n\n#include\
    \ <cassert>\n#include <climits>\n#include <map>\n#include <random>\n\nusing eez::daily::DynamicIntervalScheduling;\n\
    using Jobs = std::vector<std::pair<long long, long long>>;\n\n// Independent DAG\
    \ DP: at each endpoint either wait or take a job ending here.\nstatic void check(const\
    \ DynamicIntervalScheduling& ds, const Jobs& jobs,\n                  const std::vector<bool>&\
    \ active, long long l, long long r) {\n    std::map<long long, int> dp;\n    for\
    \ (auto [s, e] : jobs) dp[s] = dp[e] = 0;\n    int best = 0;\n    for (auto& [t,\
    \ value] : dp) {\n        value = best;\n        for (int i = 0; i < int(jobs.size());\
    \ ++i) {\n            auto [s, e] = jobs[i];\n            if (active[i] && l <=\
    \ s && e == t && t <= r)\n                value = std::max(value, dp.at(s) + 1);\n\
    \        }\n        best = value;\n    }\n    assert(ds.count(l, r) == best);\n\
    \    auto ids = ds.select(l, r);\n    assert(int(ids.size()) == best);\n    for\
    \ (int i : ids) {\n        assert(0 <= i && i < int(jobs.size()) && active[i]);\n\
    \        auto [s, e] = jobs[i];\n        assert(l <= s && e <= r);\n        l\
    \ = e;\n    }\n}\n\nint main() {\n    Jobs edge{{0, 2}, {LLONG_MIN, 0}, {2, LLONG_MAX},\
    \ {0, 2}, {-1, 2}};\n    DynamicIntervalScheduling ds(edge);\n    check(ds, edge,\
    \ std::vector<bool>(5, true), LLONG_MIN, LLONG_MAX);\n    assert((ds.select(LLONG_MIN,\
    \ LLONG_MAX) == std::vector<int>{1, 0, 2}));\n    ds.set(0, false);\n    assert((ds.select(0,\
    \ 2) == std::vector<int>{3}));\n    ds.set(3, false);\n    assert(ds.count(0,\
    \ 2) == 0 && ds.count(-1, 2) == 1);\n\n    std::mt19937 rng(712367);\n    for\
    \ (int n : {0, 1, 2, 7, 16, 35, 100}) {\n        for (bool initial : {false, true})\
    \ {\n            Jobs jobs;\n            for (int i = 0; i < n; ++i) {\n     \
    \           int s = int(rng() % 40) - 20;\n                jobs.emplace_back(s,\
    \ s + 1 + int(rng() % 10));\n            }\n            DynamicIntervalScheduling\
    \ schedule(jobs, initial);\n            std::vector<bool> active(n, initial);\n\
    \            for (int q = 0; q < 500; ++q) {\n                if (n) {\n     \
    \               int i = int(rng() % n);\n                    active[i] = rng()\
    \ % 2;\n                    schedule.set(i, active[i]);\n                }\n \
    \               int l = int(rng() % 51) - 20, r = int(rng() % 51) - 20;\n    \
    \            if (q % 5 && l > r) std::swap(l, r);\n                check(schedule,\
    \ jobs, active, l, r);\n            }\n        }\n    }\n\n    Jobs chain;\n \
    \   for (int i = 0; i < 100000; ++i) chain.emplace_back(i, i + 1);\n    DynamicIntervalScheduling\
    \ large(std::move(chain));\n    assert(large.count(0, 100000) == 100000);\n  \
    \  large.set(50000, false);\n    assert(large.count(121, 99001) == 99001 - 121\
    \ - 1);\n}\n"
  dependsOn:
  - daily/data-structure/DynamicIntervalScheduling.hpp
  isVerificationFile: false
  path: tests/dynamic_interval_scheduling.cpp
  requiredBy: []
  timestamp: '2026-12-21 16:47:17+09:00'
  verificationStatus: LIBRARY_NO_TESTS
  verifiedWith: []
documentation_of: tests/dynamic_interval_scheduling.cpp
layout: document
redirect_from:
- /library/tests/dynamic_interval_scheduling.cpp
- /library/tests/dynamic_interval_scheduling.cpp.html
title: tests/dynamic_interval_scheduling.cpp
---
