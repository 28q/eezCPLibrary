---
data:
  _extendedDependsOn:
  - icon: ':heavy_check_mark:'
    path: daily/graph/IndependentSetIndex.hpp
    title: "\u6700\u5927\u91CD\u307F\u72EC\u7ACB\u96C6\u5408\uFF08\u5FC5\u9808\u30FB\
      \u7981\u6B62\u9802\u70B9\u5236\u7D04\uFF09"
  _extendedRequiredBy: []
  _extendedVerifiedWith: []
  _isVerificationFailed: false
  _pathExtension: cpp
  _verificationStatusIcon: ':heavy_check_mark:'
  attributes:
    '*NOT_SPECIAL_COMMENTS*': ''
    PROBLEM: https://judge.yosupo.jp/problem/maximum_independent_set
    links:
    - https://judge.yosupo.jp/problem/maximum_independent_set
  bundledCode: "#line 1 \"verify/verify-yosupo-graph/yosupo-maximum-independent-set.test.cpp\"\
    \n#define PROBLEM \"https://judge.yosupo.jp/problem/maximum_independent_set\"\n\
    #line 2 \"daily/graph/IndependentSetIndex.hpp\"\n// https://28q.github.io/eezCPLibrary/daily/graph/IndependentSetIndex.hpp.html\n\
    #include <bit>\n#include <cstddef>\n#include <cstdint>\n#include <optional>\n\
    #include <span>\n#include <stdexcept>\n#include <utility>\n#include <vector>\n\
    \nnamespace eez::daily {\n\nclass IndependentSetIndex {\npublic:\n    using Mask\
    \ = std::uint64_t;\n    using Score = __int128_t;\n    struct Result { Score score;\
    \ Mask vertices; };\n\nprivate:\n    using R = std::uint32_t;\n    using Size\
    \ = std::size_t;\n    unsigned left_ = 0;\n    Mask full_ = 0, loops_ = 0, positive_\
    \ = 0;\n    std::vector<std::int64_t> weights_;\n    std::vector<Mask> neighbors_;\n\
    \    std::vector<Score> right_score_;\n    std::vector<R> right_mask_;\n\n   \
    \ static bool better(Result a, Result b) {\n        return a.score > b.score ||\
    \ (a.score == b.score && a.vertices < b.vertices);\n    }\n\npublic:\n    IndependentSetIndex(std::span<const\
    \ std::int64_t> weights,\n                        std::span<const std::pair<int,\
    \ int>> edges,\n                        Size max_table_entries = Size(1) << 23)\
    \ {\n        if (weights.size() > 46) throw std::length_error(\"independent set\
    \ supports at most 46 vertices\");\n        const auto n = static_cast<unsigned>(weights.size());\n\
    \        left_ = (n + 1) / 2;\n        const Size states = Size(1) << (n - left_);\n\
    \        if (states > max_table_entries) throw std::length_error(\"independent\
    \ set right table budget exceeded\");\n        full_ = (Mask(1) << n) - 1;\n \
    \       weights_.assign(weights.begin(), weights.end());\n        neighbors_.resize(n);\n\
    \        for (unsigned i = 0; i < n; ++i) if (weights_[i] > 0) positive_ |= Mask(1)\
    \ << i;\n        for (const auto& [u, v] : edges) {\n            if (u < 0 ||\
    \ v < 0 || static_cast<unsigned>(u) >= n || static_cast<unsigned>(v) >= n)\n \
    \               throw std::out_of_range(\"independent set edge endpoint outside\
    \ graph\");\n            if (u == v) loops_ |= Mask(1) << u;\n            else\
    \ {\n                neighbors_[u] |= Mask(1) << v;\n                neighbors_[v]\
    \ |= Mask(1) << u;\n            }\n        }\n        right_score_.resize(states);\n\
    \        right_mask_.resize(states);\n        for (Size s = 1; s < states; ++s)\
    \ {\n            const auto i = std::countr_zero(s);\n            const unsigned\
    \ v = left_ + i;\n            const Size rest = s & (s - 1);\n            Result\
    \ best{right_score_[rest], right_mask_[rest]};\n            if (((positive_ &\
    \ ~loops_) >> v) & 1) {\n                const Size next = rest & ~(neighbors_[v]\
    \ >> left_);\n                const Result include{right_score_[next] + weights_[v],\
    \ right_mask_[next] | (R(1) << i)};\n                if (better(include, best))\
    \ best = include;\n            }\n            right_score_[s] = best.score;\n\
    \            right_mask_[s] = static_cast<R>(best.vertices);\n        }\n    }\n\
    \n    Mask full_mask() const { return full_; }\n\n    std::optional<Result> best(Mask\
    \ allowed, Mask required = 0) const {\n        if ((allowed | required) & ~full_)\n\
    \            throw std::out_of_range(\"independent set query mask outside graph\"\
    );\n        if ((required & ~allowed) || (required & loops_)) return std::nullopt;\n\
    \        Score fixed = 0;\n        Mask free = allowed & positive_ & ~loops_ &\
    \ ~required;\n        for (Mask r = required; r; r &= r - 1) {\n            const\
    \ auto i = std::countr_zero(r);\n            if (neighbors_[i] & required) return\
    \ std::nullopt;\n            fixed += weights_[i];\n            free &= ~neighbors_[i];\n\
    \        }\n        Result answer{fixed, required};\n        const Mask left =\
    \ free & ((Mask(1) << left_) - 1);\n        const auto visit = [&](const auto&\
    \ self, Mask todo, Mask right, Result current) -> void {\n            if (!todo)\
    \ {\n                current.score += right_score_[right];\n                current.vertices\
    \ |= Mask(right_mask_[right]) << left_;\n                if (better(current, answer))\
    \ answer = current;\n                return;\n            }\n            const\
    \ auto i = std::countr_zero(todo);\n            todo &= todo - 1;\n          \
    \  self(self, todo, right, current);\n            self(self, todo & ~neighbors_[i],\
    \ right & ~(neighbors_[i] >> left_),\n                 Result{current.score +\
    \ weights_[i], current.vertices | (Mask(1) << i)});\n        };\n        visit(visit,\
    \ left, free >> left_, answer);\n        return answer;\n    }\n};\n\n} // namespace\
    \ eez::daily\n#line 5 \"verify/verify-yosupo-graph/yosupo-maximum-independent-set.test.cpp\"\
    \n#include <iostream>\n#line 8 \"verify/verify-yosupo-graph/yosupo-maximum-independent-set.test.cpp\"\
    \n\nint main() {\n    std::ios::sync_with_stdio(false);\n    std::cin.tie(nullptr);\n\
    \    int n, m;\n    if (!(std::cin >> n >> m)) return 0;\n    std::vector<std::pair<int,\
    \ int>> edges(m);\n    for (auto& [u, v] : edges) std::cin >> u >> v;\n    const\
    \ eez::daily::IndependentSetIndex index(std::vector<std::int64_t>(n, 1), edges);\n\
    \    auto remaining = index.best(index.full_mask()).value().vertices;\n    std::cout\
    \ << std::popcount(remaining) << '\\n';\n    while (remaining) {\n        std::cout\
    \ << std::countr_zero(remaining);\n        remaining &= remaining - 1;\n     \
    \   std::cout << (remaining ? ' ' : '\\n');\n    }\n}\n"
  code: "#define PROBLEM \"https://judge.yosupo.jp/problem/maximum_independent_set\"\
    \n#include \"../../daily/graph/IndependentSetIndex.hpp\"\n#include <bit>\n#include\
    \ <cstdint>\n#include <iostream>\n#include <utility>\n#include <vector>\n\nint\
    \ main() {\n    std::ios::sync_with_stdio(false);\n    std::cin.tie(nullptr);\n\
    \    int n, m;\n    if (!(std::cin >> n >> m)) return 0;\n    std::vector<std::pair<int,\
    \ int>> edges(m);\n    for (auto& [u, v] : edges) std::cin >> u >> v;\n    const\
    \ eez::daily::IndependentSetIndex index(std::vector<std::int64_t>(n, 1), edges);\n\
    \    auto remaining = index.best(index.full_mask()).value().vertices;\n    std::cout\
    \ << std::popcount(remaining) << '\\n';\n    while (remaining) {\n        std::cout\
    \ << std::countr_zero(remaining);\n        remaining &= remaining - 1;\n     \
    \   std::cout << (remaining ? ' ' : '\\n');\n    }\n}\n"
  dependsOn:
  - daily/graph/IndependentSetIndex.hpp
  isVerificationFile: true
  path: verify/verify-yosupo-graph/yosupo-maximum-independent-set.test.cpp
  requiredBy: []
  timestamp: '2026-12-21 16:47:17+09:00'
  verificationStatus: TEST_ACCEPTED
  verifiedWith: []
documentation_of: verify/verify-yosupo-graph/yosupo-maximum-independent-set.test.cpp
layout: document
redirect_from:
- /verify/verify/verify-yosupo-graph/yosupo-maximum-independent-set.test.cpp
- /verify/verify/verify-yosupo-graph/yosupo-maximum-independent-set.test.cpp.html
title: verify/verify-yosupo-graph/yosupo-maximum-independent-set.test.cpp
---
