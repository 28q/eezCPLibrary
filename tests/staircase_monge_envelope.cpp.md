---
data:
  _extendedDependsOn:
  - icon: ':warning:'
    path: daily/dp/staircase_monge_envelope.hpp
    title: "\u968E\u6BB5\u578B Monge \u4E0B\u5074\u5305\u7D61"
  _extendedRequiredBy: []
  _extendedVerifiedWith: []
  _isVerificationFailed: false
  _pathExtension: cpp
  _verificationStatusIcon: ':warning:'
  attributes:
    links: []
  bundledCode: "#line 2 \"daily/dp/staircase_monge_envelope.hpp\"\n// https://28q.github.io/eezCPLibrary/daily/dp/staircase_monge_envelope.hpp.html\n\
    #include <algorithm>\n#include <cstddef>\n#include <optional>\n#include <stdexcept>\n\
    #include <type_traits>\n#include <utility>\n#include <vector>\n\nnamespace eez::daily\
    \ {\n// cost(row, column): rows are numbered by insertion from zero. Each row\
    \ is\n// valid on [first, columns); first must be nondecreasing across insertions.\n\
    // Wherever both rows are valid, if a newer row ties or beats an older one,\n\
    // it must also tie or beat it at every greater column. Ties favor newer rows.\n\
    // Existing valid costs and their order must remain unchanged.\ntemplate<class\
    \ Cost>\nclass StaircaseMongeEnvelope {\n    using Id = std::size_t;\n    using\
    \ Value = std::decay_t<std::invoke_result_t<const Cost&, Id, int>>;\n    struct\
    \ Segment { int first; Id row; };\n    int columns_, last_ = 0;\n    Id rows_\
    \ = 0;\n    Cost cost_;\n    std::vector<Segment> segments_;\n\npublic:\n    StaircaseMongeEnvelope(int\
    \ columns, Cost cost)\n        : columns_(columns), cost_(std::move(cost)) {\n\
    \        if (columns < 0) throw std::invalid_argument(\"negative column count\"\
    );\n    }\n\n    // Return the inserted row ID. Amortized O(log(columns + 1))\
    \ comparisons.\n    Id add(int first) {\n        if (first < last_ || first >\
    \ columns_) throw std::out_of_range(\"invalid activation column\");\n        const\
    \ Id row = rows_;\n        auto accept_id = [&] { last_ = first; return rows_++;\
    \ };\n        if (first == columns_) return accept_id();\n        auto wins =\
    \ [&](Id old, int x) { return !(cost_(old, x) < cost_(row, x)); };\n        if\
    \ (!segments_.empty() && !wins(segments_.back().row, columns_ - 1)) return accept_id();\n\
    \n        auto keep = segments_.size();\n        while (keep && first <= segments_[keep\
    \ - 1].first &&\n               wins(segments_[keep - 1].row, segments_[keep -\
    \ 1].first))\n            --keep;\n\n        int lo = first;\n        if (keep)\
    \ {\n            const auto [start, old] = segments_[keep - 1];\n            lo\
    \ = std::max(first, start);\n            // The new row wins at the horizon; any\
    \ removed suffix could only\n            // have been better than this surviving\
    \ old row on its segments.\n            int hi = columns_ - 1;\n            while\
    \ (lo < hi) {\n                const int mid = lo + (hi - lo) / 2;\n         \
    \       if (wins(old, mid)) hi = mid;\n                else lo = mid + 1;\n  \
    \          }\n        }\n        segments_.resize(keep);\n        segments_.push_back({lo,\
    \ row});\n        return accept_id();\n    }\n\n    // Return (minimum cost, newest\
    \ argmin), or nullopt if no active row.\n    // O(log(rows + 1)) comparisons plus\
    \ one cost evaluation.\n    std::optional<std::pair<Value, Id>> query(int column)\
    \ const {\n        if (column < 0 || column >= columns_) throw std::out_of_range(\"\
    column index\");\n        auto it = std::upper_bound(segments_.begin(), segments_.end(),\
    \ column,\n                                   [](int x, Segment s) { return x\
    \ < s.first; });\n        if (it == segments_.begin()) return std::nullopt;\n\
    \        const Id row = (--it)->row;\n        return std::pair<Value, Id>{cost_(row,\
    \ column), row};\n    }\n};\n} // namespace eez::daily\n#line 2 \"tests/staircase_monge_envelope.cpp\"\
    \n#include <cassert>\n#include <limits>\n#include <random>\n\nusing eez::daily::StaircaseMongeEnvelope;\n\
    using LL = long long;\n\ntemplate<class Cost>\nvoid compare(int n, const std::vector<int>&\
    \ start, Cost cost) {\n    StaircaseMongeEnvelope envelope(n, cost);\n    for\
    \ (int j = 0; j < n; ++j) assert(!envelope.query(j));\n    for (std::size_t i\
    \ = 0; i < start.size(); ++i) {\n        assert(envelope.add(start[i]) == i);\n\
    \        for (int j = n; j-- > 0;) {\n            std::optional<std::pair<LL,\
    \ std::size_t>> expected;\n            for (std::size_t k = 0; k <= i; ++k) if\
    \ (start[k] <= j) {\n                const LL x = cost(k, j);\n              \
    \  if (!expected || x <= expected->first) expected = {x, k};\n            }\n\
    \            assert(envelope.query(j) == expected);\n        }\n    }\n}\n\nint\
    \ main() {\n    std::mt19937 rng(9123);\n    for (int t = 0; t < 1000; ++t) {\n\
    \        const int n = 1 + rng() % 30, m = 1 + rng() % 30;\n        std::vector<int>\
    \ starts(m);\n        for (int& x : starts) x = rng() % (n + 1);\n        std::sort(starts.begin(),\
    \ starts.end());\n\n        std::vector<int> shift(m), off(m);\n        for (int\
    \ i = 0; i < m; ++i) {\n            shift[i] = (i ? shift[i-1] : -40) + rng()\
    \ % 4;\n            off[i] = int(rng() % 100) - 50;\n        }\n        compare(n,\
    \ starts, [&](std::size_t i, int j) -> LL {\n            assert(starts[i] <= j);\n\
    \            const LL x = j - shift[i];\n            return off[i] + x*x + 17\
    \ * std::max(0LL, x - 5);\n        });\n\n        // Sample general Monge matrices\
    \ by subtracting arbitrary nonnegative\n        // adjacent-row, adjacent-column\
    \ cross differences.\n        std::vector<std::vector<LL>> a(m, std::vector<LL>(n));\n\
    \        for (int j = 0; j < n; ++j) a[0][j] = int(rng() % 20) - 10;\n       \
    \ for (int i = 1; i < m; ++i) {\n            int delta = int(rng() % 160) - 10;\n\
    \            for (int j = 0; j < n; ++j) {\n                delta -= rng() % 6;\n\
    \                a[i][j] = a[i-1][j] + delta;\n            }\n        }\n    \
    \    compare(n, starts, [&](std::size_t i, int j) -> LL {\n            assert(starts[i]\
    \ <= j);\n            return a[i][j];\n        });\n    }\n    compare(8, {1,\
    \ 1, 3, 3, 4, 6, 8, 8}, [](std::size_t, int) { return 0LL; });\n    compare(4,\
    \ {0, 0, 0, 0, 0}, [](std::size_t i, int) { return -LL(i); });\n    compare(8,\
    \ {0, 0, 1, 8}, [](std::size_t i, int) { return LL(i); });\n    compare(0, {0,\
    \ 0}, [](std::size_t, int) -> LL { assert(false); return 0; });\n\n    for (int\
    \ t = 0; t < 600; ++t) {\n        const int n = 1 + rng() % 70;\n        const\
    \ LL c = rng() % 100;\n        std::vector<LL> h(n), dp(n), slow(n);\n       \
    \ for (int i = 0; i < n; ++i) h[i] = (i ? h[i-1] : 0) + rng() % 6;\n        auto\
    \ edge = [&](int i, int j) {\n            assert(i < j);\n            const LL\
    \ gap = h[j] - h[i];\n            return gap * gap + c;\n        };\n        auto\
    \ cost = [&](std::size_t i, int j) { return dp[i] + edge(i, j); };\n        StaircaseMongeEnvelope\
    \ env(n, cost);\n        env.add(1);\n        for (int j = 1; j < n; ++j) {\n\
    \            auto best = env.query(j);\n            assert(best);\n          \
    \  dp[j] = best->first;\n            slow[j] = std::numeric_limits<LL>::max();\n\
    \            for (int i = 0; i < j; ++i) slow[j] = std::min(slow[j], slow[i] +\
    \ edge(i, j));\n            assert(dp[j] == slow[j]);\n            env.add(j +\
    \ 1);\n            for (int x = 1; x <= j; ++x) assert(env.query(x)->first ==\
    \ slow[x]);\n        }\n    }\n\n    // Official AtCoder Frog 3 samples (local\
    \ specialization of the envelope).\n    auto frog = [](const std::vector<LL>&\
    \ h, LL c) {\n        const int n = static_cast<int>(h.size());\n        std::vector<LL>\
    \ dp(n);\n        StaircaseMongeEnvelope env(n, [&](std::size_t i, int j) {\n\
    \            const LL d = h[j] - h[i];\n            return dp[i] + d*d + c;\n\
    \        });\n        env.add(1);\n        for (int j = 1; j < n; ++j) {\n   \
    \         dp[j] = env.query(j)->first;\n            env.add(j + 1);\n        }\n\
    \        return dp.back();\n    };\n    assert(frog({1, 2, 3, 4, 5}, 6) == 20);\n\
    \    assert(frog({500000, 1000000}, 1000000000000LL) == 1250000000000LL);\n  \
    \  assert(frog({1, 3, 4, 5, 10, 11, 12, 13}, 5) == 62);\n\n    auto rejects =\
    \ [](auto fn) {\n        try { fn(); } catch (const std::out_of_range&) { return;\
    \ }\n        assert(false);\n    };\n    StaircaseMongeEnvelope env(3, [](std::size_t,\
    \ int) { return 0; });\n    env.add(2);\n    rejects([&] { env.add(1); });\n \
    \   rejects([&] { env.add(4); });\n    rejects([&] { env.query(-1); });\n    rejects([&]\
    \ { env.query(3); });\n}\n"
  code: "#include \"../daily/dp/staircase_monge_envelope.hpp\"\n#include <cassert>\n\
    #include <limits>\n#include <random>\n\nusing eez::daily::StaircaseMongeEnvelope;\n\
    using LL = long long;\n\ntemplate<class Cost>\nvoid compare(int n, const std::vector<int>&\
    \ start, Cost cost) {\n    StaircaseMongeEnvelope envelope(n, cost);\n    for\
    \ (int j = 0; j < n; ++j) assert(!envelope.query(j));\n    for (std::size_t i\
    \ = 0; i < start.size(); ++i) {\n        assert(envelope.add(start[i]) == i);\n\
    \        for (int j = n; j-- > 0;) {\n            std::optional<std::pair<LL,\
    \ std::size_t>> expected;\n            for (std::size_t k = 0; k <= i; ++k) if\
    \ (start[k] <= j) {\n                const LL x = cost(k, j);\n              \
    \  if (!expected || x <= expected->first) expected = {x, k};\n            }\n\
    \            assert(envelope.query(j) == expected);\n        }\n    }\n}\n\nint\
    \ main() {\n    std::mt19937 rng(9123);\n    for (int t = 0; t < 1000; ++t) {\n\
    \        const int n = 1 + rng() % 30, m = 1 + rng() % 30;\n        std::vector<int>\
    \ starts(m);\n        for (int& x : starts) x = rng() % (n + 1);\n        std::sort(starts.begin(),\
    \ starts.end());\n\n        std::vector<int> shift(m), off(m);\n        for (int\
    \ i = 0; i < m; ++i) {\n            shift[i] = (i ? shift[i-1] : -40) + rng()\
    \ % 4;\n            off[i] = int(rng() % 100) - 50;\n        }\n        compare(n,\
    \ starts, [&](std::size_t i, int j) -> LL {\n            assert(starts[i] <= j);\n\
    \            const LL x = j - shift[i];\n            return off[i] + x*x + 17\
    \ * std::max(0LL, x - 5);\n        });\n\n        // Sample general Monge matrices\
    \ by subtracting arbitrary nonnegative\n        // adjacent-row, adjacent-column\
    \ cross differences.\n        std::vector<std::vector<LL>> a(m, std::vector<LL>(n));\n\
    \        for (int j = 0; j < n; ++j) a[0][j] = int(rng() % 20) - 10;\n       \
    \ for (int i = 1; i < m; ++i) {\n            int delta = int(rng() % 160) - 10;\n\
    \            for (int j = 0; j < n; ++j) {\n                delta -= rng() % 6;\n\
    \                a[i][j] = a[i-1][j] + delta;\n            }\n        }\n    \
    \    compare(n, starts, [&](std::size_t i, int j) -> LL {\n            assert(starts[i]\
    \ <= j);\n            return a[i][j];\n        });\n    }\n    compare(8, {1,\
    \ 1, 3, 3, 4, 6, 8, 8}, [](std::size_t, int) { return 0LL; });\n    compare(4,\
    \ {0, 0, 0, 0, 0}, [](std::size_t i, int) { return -LL(i); });\n    compare(8,\
    \ {0, 0, 1, 8}, [](std::size_t i, int) { return LL(i); });\n    compare(0, {0,\
    \ 0}, [](std::size_t, int) -> LL { assert(false); return 0; });\n\n    for (int\
    \ t = 0; t < 600; ++t) {\n        const int n = 1 + rng() % 70;\n        const\
    \ LL c = rng() % 100;\n        std::vector<LL> h(n), dp(n), slow(n);\n       \
    \ for (int i = 0; i < n; ++i) h[i] = (i ? h[i-1] : 0) + rng() % 6;\n        auto\
    \ edge = [&](int i, int j) {\n            assert(i < j);\n            const LL\
    \ gap = h[j] - h[i];\n            return gap * gap + c;\n        };\n        auto\
    \ cost = [&](std::size_t i, int j) { return dp[i] + edge(i, j); };\n        StaircaseMongeEnvelope\
    \ env(n, cost);\n        env.add(1);\n        for (int j = 1; j < n; ++j) {\n\
    \            auto best = env.query(j);\n            assert(best);\n          \
    \  dp[j] = best->first;\n            slow[j] = std::numeric_limits<LL>::max();\n\
    \            for (int i = 0; i < j; ++i) slow[j] = std::min(slow[j], slow[i] +\
    \ edge(i, j));\n            assert(dp[j] == slow[j]);\n            env.add(j +\
    \ 1);\n            for (int x = 1; x <= j; ++x) assert(env.query(x)->first ==\
    \ slow[x]);\n        }\n    }\n\n    // Official AtCoder Frog 3 samples (local\
    \ specialization of the envelope).\n    auto frog = [](const std::vector<LL>&\
    \ h, LL c) {\n        const int n = static_cast<int>(h.size());\n        std::vector<LL>\
    \ dp(n);\n        StaircaseMongeEnvelope env(n, [&](std::size_t i, int j) {\n\
    \            const LL d = h[j] - h[i];\n            return dp[i] + d*d + c;\n\
    \        });\n        env.add(1);\n        for (int j = 1; j < n; ++j) {\n   \
    \         dp[j] = env.query(j)->first;\n            env.add(j + 1);\n        }\n\
    \        return dp.back();\n    };\n    assert(frog({1, 2, 3, 4, 5}, 6) == 20);\n\
    \    assert(frog({500000, 1000000}, 1000000000000LL) == 1250000000000LL);\n  \
    \  assert(frog({1, 3, 4, 5, 10, 11, 12, 13}, 5) == 62);\n\n    auto rejects =\
    \ [](auto fn) {\n        try { fn(); } catch (const std::out_of_range&) { return;\
    \ }\n        assert(false);\n    };\n    StaircaseMongeEnvelope env(3, [](std::size_t,\
    \ int) { return 0; });\n    env.add(2);\n    rejects([&] { env.add(1); });\n \
    \   rejects([&] { env.add(4); });\n    rejects([&] { env.query(-1); });\n    rejects([&]\
    \ { env.query(3); });\n}\n"
  dependsOn:
  - daily/dp/staircase_monge_envelope.hpp
  isVerificationFile: false
  path: tests/staircase_monge_envelope.cpp
  requiredBy: []
  timestamp: '2026-12-21 16:47:17+09:00'
  verificationStatus: LIBRARY_NO_TESTS
  verifiedWith: []
documentation_of: tests/staircase_monge_envelope.cpp
layout: document
redirect_from:
- /library/tests/staircase_monge_envelope.cpp
- /library/tests/staircase_monge_envelope.cpp.html
title: tests/staircase_monge_envelope.cpp
---
