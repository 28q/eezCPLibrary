---
data:
  _extendedDependsOn:
  - icon: ':warning:'
    path: daily/graph/CardinalityPathMatching.hpp
    title: "\u30D1\u30B9\u30FB\u30B5\u30A4\u30AF\u30EB\u306E\u500B\u6570\u5225\u6700\
      \u9069\u30DE\u30C3\u30C1\u30F3\u30B0 (CardinalityPathMatching)"
  _extendedRequiredBy: []
  _extendedVerifiedWith: []
  _isVerificationFailed: false
  _pathExtension: cpp
  _verificationStatusIcon: ':warning:'
  attributes:
    links: []
  bundledCode: "#line 2 \"daily/graph/CardinalityPathMatching.hpp\"\n// https://28q.github.io/eezCPLibrary/daily/graph/CardinalityPathMatching.hpp.html\n\
    #include <algorithm>\n#include <cstddef>\n#include <functional>\n#include <limits>\n\
    #include <queue>\n#include <span>\n#include <stdexcept>\n#include <utility>\n\
    #include <vector>\n\nnamespace eez::daily {\n\nenum class MatchingTopology { path,\
    \ cycle };\nenum class MatchingObjective { maximum, minimum };\n\nnamespace cardinality_matching_detail\
    \ {\ninline std::vector<long long> path(std::span<const long long> w,\n      \
    \                             MatchingObjective objective) {\n    using W = long\
    \ long;\n    const int n = int(w.size());\n    std::vector<W> value(n);\n    std::vector<int>\
    \ prev(n), next(n);\n    std::vector<bool> live(n, true);\n    using Item = std::pair<W,int>;\n\
    \    std::vector<Item> items;\n    items.reserve(n);\n    for (int i = 0; i <\
    \ n; ++i) {\n        prev[i] = i - 1;\n        next[i] = i + 1 == n ? -1 : i +\
    \ 1;\n        value[i] = objective == MatchingObjective::maximum ? w[i] : -w[i];\n\
    \        items.emplace_back(value[i], i);\n    }\n    std::priority_queue<Item>\
    \ heap(std::less<Item>{}, std::move(items));\n    std::vector<W> result{0};\n\
    \    W sum = 0;\n    while (!heap.empty()) {\n        auto [cost, i] = heap.top();\n\
    \        heap.pop();\n        if (!live[i] || value[i] != cost) continue;\n  \
    \      sum += cost;\n        result.push_back(objective == MatchingObjective::maximum\
    \ ? sum : -sum);\n        int l = prev[i], r = next[i];\n        int a = l ==\
    \ -1 ? -1 : prev[l], b = r == -1 ? -1 : next[r];\n        if (l != -1) live[l]\
    \ = false;\n        if (r != -1) live[r] = false;\n        if (l == -1 || r ==\
    \ -1) {\n            live[i] = false;\n            if (a != -1) next[a] = b;\n\
    \            if (b != -1) prev[b] = a;\n        } else {\n            // Replace\
    \ consecutive (l,i,r) by one marginal representing\n            // the extra gain\
    \ of choosing l and r instead of i.\n            value[i] = value[l] + value[r]\
    \ - cost;\n            prev[i] = a;\n            next[i] = b;\n            if\
    \ (a != -1) next[a] = i;\n            if (b != -1) prev[b] = i;\n            heap.emplace(value[i],\
    \ i);\n        }\n    }\n    return result;\n}\n} // namespace cardinality_matching_detail\n\
    \n// result[k] is the optimum for choosing exactly k non-adjacent positions.\n\
    // A cycle also forbids choosing both endpoints when size >= 2.\n// The sum of\
    \ the absolute input weights must fit in long long.\ninline std::vector<long long>\
    \ cardinality_path_matching(\n    std::span<const long long> weights,\n    MatchingTopology\
    \ topology = MatchingTopology::path,\n    MatchingObjective objective = MatchingObjective::maximum)\
    \ {\n    using W = long long;\n    constexpr W max = std::numeric_limits<W>::max();\n\
    \    if (weights.size() > std::size_t(std::numeric_limits<int>::max()))\n    \
    \    throw std::length_error(\"too many matching positions\");\n    W bound =\
    \ 0;\n    for (W w : weights) {\n        if (w < -(max-bound) || w > max-bound)\n\
    \            throw std::overflow_error(\"matching weight bound\");\n        bound\
    \ += w < 0 ? -w : w;\n    }\n    using cardinality_matching_detail::path;\n  \
    \  const auto n = weights.size();\n    if (topology == MatchingTopology::path\
    \ || n < 2)\n        return path(weights, objective);\n    auto result = path(weights.subspan(1),\
    \ objective);\n    auto inner = path(weights.subspan(2, n > 2 ? n-3 : 0), objective);\n\
    \    for (std::size_t k = 0; k < inner.size(); ++k) {\n        W candidate = weights[0]\
    \ + inner[k];\n        if (k + 1 == result.size()) result.push_back(candidate);\n\
    \        else if (objective == MatchingObjective::maximum)\n            result[k+1]\
    \ = std::max(result[k+1], candidate);\n        else result[k+1] = std::min(result[k+1],\
    \ candidate);\n    }\n    return result;\n}\n} // namespace eez::daily\n#line\
    \ 2 \"tests/cardinality_path_matching.cpp\"\n\n#include <bit>\n#include <cassert>\n\
    #include <climits>\n#include <random>\n\nusing namespace eez::daily;\nstatic void\
    \ check(const std::vector<long long>& w) {\n    for (auto topo : {MatchingTopology::path,\
    \ MatchingTopology::cycle}) {\n        std::vector<long long> lo(1, 0), hi(1,\
    \ 0);\n        for (unsigned m = 1; m < (1u << w.size()); ++m) {\n           \
    \ if (m & (m >> 1)) continue;\n            if (topo == MatchingTopology::cycle\
    \ && w.size() >= 2 &&\n                (m & 1u) && (m & (1u << (w.size()-1))))\
    \ continue;\n            long long sum = 0;\n            for (unsigned i = 0;\
    \ i < w.size(); ++i)\n                if (m & (1u << i)) sum += w[i];\n      \
    \      auto k = std::popcount(m);\n            if (k >= int(lo.size())) {\n  \
    \              lo.resize(k+1, LLONG_MAX);\n                hi.resize(k+1, LLONG_MIN);\n\
    \            }\n            lo[k] = std::min(lo[k], sum);\n            hi[k] =\
    \ std::max(hi[k], sum);\n        }\n        assert(cardinality_path_matching(w,\
    \ topo) == hi);\n        assert(cardinality_path_matching(w, topo, MatchingObjective::minimum)\
    \ == lo);\n    }\n}\nint main() {\n    check({}); check({-2}); check({0, 0});\n\
    \    check({LLONG_MAX-3, -1, 2});\n    check({-LLONG_MAX, 0, 0});\n    for (auto\
    \ w : {std::vector<long long>{LLONG_MIN}, {LLONG_MAX,1}}) {\n        bool overflow\
    \ = false;\n        try { cardinality_path_matching(w); }\n        catch (const\
    \ std::overflow_error&) { overflow = true; }\n        assert(overflow);\n    }\n\
    \    for (int n = 0, lim = 1; n <= 7; ++n, lim *= 3)\n        for (int mask =\
    \ 0; mask < lim; ++mask) {\n            std::vector<long long> a(n);\n       \
    \     int x = mask;\n            for (auto& y : a) { y = x % 3 - 1; x /= 3; }\n\
    \            check(a);\n        }\n    std::mt19937 rng(338314);\n    for (int\
    \ i = 0; i < 500; ++i) {\n        std::vector<long long> w(rng()%17);\n      \
    \  for (auto& v : w) v = int(rng()%201)-100;\n        check(w);\n    }\n    std::vector<long\
    \ long> large(100001, 7);\n    auto p = cardinality_path_matching(large);\n  \
    \  auto c = cardinality_path_matching(large, MatchingTopology::cycle);\n    assert(p.size()\
    \ == 50002 && p.back() == 350007);\n    assert(c.size() == 50001 && c.back() ==\
    \ 350000);\n}\n"
  code: "#include \"../daily/graph/CardinalityPathMatching.hpp\"\n\n#include <bit>\n\
    #include <cassert>\n#include <climits>\n#include <random>\n\nusing namespace eez::daily;\n\
    static void check(const std::vector<long long>& w) {\n    for (auto topo : {MatchingTopology::path,\
    \ MatchingTopology::cycle}) {\n        std::vector<long long> lo(1, 0), hi(1,\
    \ 0);\n        for (unsigned m = 1; m < (1u << w.size()); ++m) {\n           \
    \ if (m & (m >> 1)) continue;\n            if (topo == MatchingTopology::cycle\
    \ && w.size() >= 2 &&\n                (m & 1u) && (m & (1u << (w.size()-1))))\
    \ continue;\n            long long sum = 0;\n            for (unsigned i = 0;\
    \ i < w.size(); ++i)\n                if (m & (1u << i)) sum += w[i];\n      \
    \      auto k = std::popcount(m);\n            if (k >= int(lo.size())) {\n  \
    \              lo.resize(k+1, LLONG_MAX);\n                hi.resize(k+1, LLONG_MIN);\n\
    \            }\n            lo[k] = std::min(lo[k], sum);\n            hi[k] =\
    \ std::max(hi[k], sum);\n        }\n        assert(cardinality_path_matching(w,\
    \ topo) == hi);\n        assert(cardinality_path_matching(w, topo, MatchingObjective::minimum)\
    \ == lo);\n    }\n}\nint main() {\n    check({}); check({-2}); check({0, 0});\n\
    \    check({LLONG_MAX-3, -1, 2});\n    check({-LLONG_MAX, 0, 0});\n    for (auto\
    \ w : {std::vector<long long>{LLONG_MIN}, {LLONG_MAX,1}}) {\n        bool overflow\
    \ = false;\n        try { cardinality_path_matching(w); }\n        catch (const\
    \ std::overflow_error&) { overflow = true; }\n        assert(overflow);\n    }\n\
    \    for (int n = 0, lim = 1; n <= 7; ++n, lim *= 3)\n        for (int mask =\
    \ 0; mask < lim; ++mask) {\n            std::vector<long long> a(n);\n       \
    \     int x = mask;\n            for (auto& y : a) { y = x % 3 - 1; x /= 3; }\n\
    \            check(a);\n        }\n    std::mt19937 rng(338314);\n    for (int\
    \ i = 0; i < 500; ++i) {\n        std::vector<long long> w(rng()%17);\n      \
    \  for (auto& v : w) v = int(rng()%201)-100;\n        check(w);\n    }\n    std::vector<long\
    \ long> large(100001, 7);\n    auto p = cardinality_path_matching(large);\n  \
    \  auto c = cardinality_path_matching(large, MatchingTopology::cycle);\n    assert(p.size()\
    \ == 50002 && p.back() == 350007);\n    assert(c.size() == 50001 && c.back() ==\
    \ 350000);\n}\n"
  dependsOn:
  - daily/graph/CardinalityPathMatching.hpp
  isVerificationFile: false
  path: tests/cardinality_path_matching.cpp
  requiredBy: []
  timestamp: '2026-12-21 16:47:17+09:00'
  verificationStatus: LIBRARY_NO_TESTS
  verifiedWith: []
documentation_of: tests/cardinality_path_matching.cpp
layout: document
redirect_from:
- /library/tests/cardinality_path_matching.cpp
- /library/tests/cardinality_path_matching.cpp.html
title: tests/cardinality_path_matching.cpp
---
