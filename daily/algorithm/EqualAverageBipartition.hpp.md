---
data:
  _extendedDependsOn: []
  _extendedRequiredBy:
  - icon: ':warning:'
    path: tests/sequence_operations_multiset_07.cpp
    title: tests/sequence_operations_multiset_07.cpp
  _extendedVerifiedWith: []
  _isVerificationFailed: false
  _pathExtension: hpp
  _verificationStatusIcon: ':warning:'
  attributes:
    links:
    - https://28q.github.io/eezCPLibrary/daily/algorithm/EqualAverageBipartition.hpp.html
    - https://github.com/28q/eezCPLibrary/blob/main/daily/algorithm/EqualAverageBipartition.hpp
  bundledCode: "#line 2 \"daily/algorithm/EqualAverageBipartition.hpp\"\n// https://28q.github.io/eezCPLibrary/daily/algorithm/EqualAverageBipartition.hpp.html\n\
    #include <algorithm>\n#include <cstddef>\n#include <cstdint>\n#include <limits>\n\
    #include <map>\n#include <optional>\n#include <span>\n#include <stdexcept>\n#include\
    \ <utility>\n#include <vector>\n\nnamespace eez::daily {\nnamespace same_average_bag_subset_detail\
    \ {\nusing U = std::uint64_t;\ninline void check(std::size_t n) {\n    if (n >\
    \ std::numeric_limits<std::uint32_t>::max())\n        throw std::length_error(\"\
    label or item count exceeds UINT32_MAX\");\n}\n} // namespace same_average_bag_subset_detail\n\
    inline std::optional<std::vector<std::size_t>>\nsame_average_bag_subset(std::span<const\
    \ std::uint32_t> a) {\n    using namespace same_average_bag_subset_detail;\n\n\
    \    check(a.size());\n    if (a.size() > 32)\n        throw std::length_error(\"\
    at most 32 items\");\n    if (a.size() < 2)\n        return std::nullopt;\n  \
    \  unsigned n = a.size(), l = n / 2, r = n - l;\n    std::int64_t total = 0;\n\
    \    for (auto x : a)\n        total += x;\n    auto sums = [&](unsigned start,\
    \ unsigned count) {\n        std::vector<std::int64_t> s(1u << count);\n     \
    \   for (unsigned j = 0; j < count; ++j) {\n            auto w = std::int64_t(n)\
    \ * a[start + j] - total;\n            for (unsigned m = 0; m < (1u << j); ++m)\n\
    \                s[m | (1u << j)] = s[m] + w;\n        }\n        return s;\n\
    \    };\n    auto left = sums(0, l), right = sums(l, r);\n    std::map<std::int64_t,\
    \ std::pair<unsigned, unsigned>> dict;\n    for (unsigned m = 0; m < left.size();\
    \ ++m) {\n        auto [it, inserted] = dict.emplace(left[m], std::pair{m, m});\n\
    \        if (!inserted)\n            it->second.second = m;\n    }\n    for (unsigned\
    \ m = 0; m < right.size(); ++m) {\n        auto it = dict.find(-right[m]);\n \
    \       if (it == dict.end())\n            continue;\n        for (unsigned t\
    \ : {it->second.first, it->second.second}) {\n            if ((!m && !t) || (m\
    \ + 1 == right.size() && t + 1 == left.size()))\n                continue;\n \
    \           std::vector<std::size_t> ans;\n            for (unsigned i = 0; i\
    \ < l; ++i)\n                if (t >> i & 1)\n                    ans.push_back(i);\n\
    \            for (unsigned j = 0; j < r; ++j)\n                if (m >> j & 1)\n\
    \                    ans.push_back(l + j);\n            return ans;\n        }\n\
    \    }\n    return std::nullopt;\n}\n} // namespace eez::daily\n"
  code: "#pragma once // https://github.com/28q/eezCPLibrary/blob/main/daily/algorithm/EqualAverageBipartition.hpp\n\
    // https://28q.github.io/eezCPLibrary/daily/algorithm/EqualAverageBipartition.hpp.html\n\
    #include <algorithm>\n#include <cstddef>\n#include <cstdint>\n#include <limits>\n\
    #include <map>\n#include <optional>\n#include <span>\n#include <stdexcept>\n#include\
    \ <utility>\n#include <vector>\n\nnamespace eez::daily {\nnamespace same_average_bag_subset_detail\
    \ {\nusing U = std::uint64_t;\ninline void check(std::size_t n) {\n    if (n >\
    \ std::numeric_limits<std::uint32_t>::max())\n        throw std::length_error(\"\
    label or item count exceeds UINT32_MAX\");\n}\n} // namespace same_average_bag_subset_detail\n\
    inline std::optional<std::vector<std::size_t>>\nsame_average_bag_subset(std::span<const\
    \ std::uint32_t> a) {\n    using namespace same_average_bag_subset_detail;\n\n\
    \    check(a.size());\n    if (a.size() > 32)\n        throw std::length_error(\"\
    at most 32 items\");\n    if (a.size() < 2)\n        return std::nullopt;\n  \
    \  unsigned n = a.size(), l = n / 2, r = n - l;\n    std::int64_t total = 0;\n\
    \    for (auto x : a)\n        total += x;\n    auto sums = [&](unsigned start,\
    \ unsigned count) {\n        std::vector<std::int64_t> s(1u << count);\n     \
    \   for (unsigned j = 0; j < count; ++j) {\n            auto w = std::int64_t(n)\
    \ * a[start + j] - total;\n            for (unsigned m = 0; m < (1u << j); ++m)\n\
    \                s[m | (1u << j)] = s[m] + w;\n        }\n        return s;\n\
    \    };\n    auto left = sums(0, l), right = sums(l, r);\n    std::map<std::int64_t,\
    \ std::pair<unsigned, unsigned>> dict;\n    for (unsigned m = 0; m < left.size();\
    \ ++m) {\n        auto [it, inserted] = dict.emplace(left[m], std::pair{m, m});\n\
    \        if (!inserted)\n            it->second.second = m;\n    }\n    for (unsigned\
    \ m = 0; m < right.size(); ++m) {\n        auto it = dict.find(-right[m]);\n \
    \       if (it == dict.end())\n            continue;\n        for (unsigned t\
    \ : {it->second.first, it->second.second}) {\n            if ((!m && !t) || (m\
    \ + 1 == right.size() && t + 1 == left.size()))\n                continue;\n \
    \           std::vector<std::size_t> ans;\n            for (unsigned i = 0; i\
    \ < l; ++i)\n                if (t >> i & 1)\n                    ans.push_back(i);\n\
    \            for (unsigned j = 0; j < r; ++j)\n                if (m >> j & 1)\n\
    \                    ans.push_back(l + j);\n            return ans;\n        }\n\
    \    }\n    return std::nullopt;\n}\n} // namespace eez::daily\n"
  dependsOn: []
  isVerificationFile: false
  path: daily/algorithm/EqualAverageBipartition.hpp
  requiredBy:
  - tests/sequence_operations_multiset_07.cpp
  timestamp: '2026-12-25 02:20:51+09:00'
  verificationStatus: LIBRARY_NO_TESTS
  verifiedWith: []
documentation_of: daily/algorithm/EqualAverageBipartition.hpp
layout: document
title: "2 \u3064\u306E\u975E\u7A7A\u888B\u306B\u5206\u3051\u3066\u5E73\u5747\u3092\
  \u7B49\u3057\u304F\u3059\u308B"
---

すべての品を 2 つの非空袋に分配し、両袋の値の算術平均を一致させる。 一方に入れる元添字集合、または不可能を返す。

## API

名前空間は `eez::daily`。`same_average_bag_subset(values)`。$N\le32$ 専用（上限超は `length_error`）。結果の補集合がもう片方。 入力配列の各要素は `uint32_t`、長さは $2^{32}-1$ 以下（超過時は `length_error`）。

~~~cpp
#include "daily/algorithm/EqualAverageBipartition.hpp"
#include <cassert>
#include <vector>
int main() {
    using namespace eez::daily;
    using A = std::vector<std::uint32_t>;
    auto s=same_average_bag_subset(A{1,2,3,4}); assert(s && s->size()==2);
}
~~~

## 正当性と計算量

総和を $S$ とすると、袋 $I$ の平均が全体と一致する条件は $\sum_{i\in I}(Na_i-S)=0$。添字を左右半分に分け、一方の部分和の符号を反転した値を他方の表で探す。空集合と全体集合は除く。ある左部分和につき、最小・最大マスクを両方残せば、右マスクが空または全体の場合の除外による取りこぼしもない。

品数 $N$ として時間 $O(N2^{\lceil N/2\rceil})$、追加空間 $O(2^{\lceil N/2\rceil})$。
