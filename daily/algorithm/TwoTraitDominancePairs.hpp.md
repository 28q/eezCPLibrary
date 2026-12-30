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
    - https://28q.github.io/eezCPLibrary/daily/algorithm/TwoTraitDominancePairs.hpp.html
    - https://github.com/28q/eezCPLibrary/blob/main/daily/algorithm/TwoTraitDominancePairs.hpp
  bundledCode: "#line 2 \"daily/algorithm/TwoTraitDominancePairs.hpp\"\n// https://28q.github.io/eezCPLibrary/daily/algorithm/TwoTraitDominancePairs.hpp.html\n\
    #include <algorithm>\n#include <cstddef>\n#include <cstdint>\n#include <limits>\n\
    #include <map>\n#include <span>\n#include <stdexcept>\n#include <utility>\n#include\
    \ <vector>\n\nnamespace eez::daily {\nnamespace strict_dominance_bag_pairs_detail\
    \ {\nusing U = std::uint64_t;\ninline void check(std::size_t n) {\n    if (n >\
    \ std::numeric_limits<std::uint32_t>::max())\n        throw std::length_error(\"\
    label or item count exceeds UINT32_MAX\");\n}\n} // namespace strict_dominance_bag_pairs_detail\n\
    inline std::vector<std::pair<std::size_t, std::size_t>>\nstrict_dominance_bag_pairs(std::span<const\
    \ std::uint32_t> rx, std::span<const std::uint32_t> ry,\n                    \
    \       std::span<const std::uint32_t> bx, std::span<const std::uint32_t> by)\
    \ {\n    using namespace strict_dominance_bag_pairs_detail;\n\n    check(rx.size());\n\
    \    check(ry.size());\n    check(bx.size());\n    check(by.size());\n    if (rx.size()\
    \ != ry.size() || bx.size() != by.size())\n        throw std::invalid_argument(\"\
    different lengths\");\n    auto order = [](auto s) {\n        std::vector<std::size_t>\
    \ z;\n        for (std::size_t i = 0; i < s.size(); ++i)\n            z.push_back(i);\n\
    \        std::sort(z.begin(), z.end(),\n                  [&](auto i, auto j)\
    \ { return s[i] != s[j] ? s[i] < s[j] : i < j; });\n        return z;\n    };\n\
    \    auto r = order(rx), b = order(bx);\n    std::map<std::pair<U, std::size_t>,\
    \ bool> avail;\n    std::size_t j = 0;\n    std::vector<std::pair<std::size_t,\
    \ std::size_t>> ans;\n    for (auto t : b) {\n        while (j < r.size() && rx[r[j]]\
    \ < bx[t]) {\n            avail.emplace(std::pair{ry[r[j]], r[j]}, true);\n  \
    \          ++j;\n        }\n        auto it = avail.lower_bound({by[t], 0});\n\
    \        if (it != avail.begin()) {\n            --it;\n            ans.emplace_back(it->first.second,\
    \ t);\n            avail.erase(it);\n        }\n    }\n    return ans;\n}\n} //\
    \ namespace eez::daily\n"
  code: "#pragma once // https://github.com/28q/eezCPLibrary/blob/main/daily/algorithm/TwoTraitDominancePairs.hpp\n\
    // https://28q.github.io/eezCPLibrary/daily/algorithm/TwoTraitDominancePairs.hpp.html\n\
    #include <algorithm>\n#include <cstddef>\n#include <cstdint>\n#include <limits>\n\
    #include <map>\n#include <span>\n#include <stdexcept>\n#include <utility>\n#include\
    \ <vector>\n\nnamespace eez::daily {\nnamespace strict_dominance_bag_pairs_detail\
    \ {\nusing U = std::uint64_t;\ninline void check(std::size_t n) {\n    if (n >\
    \ std::numeric_limits<std::uint32_t>::max())\n        throw std::length_error(\"\
    label or item count exceeds UINT32_MAX\");\n}\n} // namespace strict_dominance_bag_pairs_detail\n\
    inline std::vector<std::pair<std::size_t, std::size_t>>\nstrict_dominance_bag_pairs(std::span<const\
    \ std::uint32_t> rx, std::span<const std::uint32_t> ry,\n                    \
    \       std::span<const std::uint32_t> bx, std::span<const std::uint32_t> by)\
    \ {\n    using namespace strict_dominance_bag_pairs_detail;\n\n    check(rx.size());\n\
    \    check(ry.size());\n    check(bx.size());\n    check(by.size());\n    if (rx.size()\
    \ != ry.size() || bx.size() != by.size())\n        throw std::invalid_argument(\"\
    different lengths\");\n    auto order = [](auto s) {\n        std::vector<std::size_t>\
    \ z;\n        for (std::size_t i = 0; i < s.size(); ++i)\n            z.push_back(i);\n\
    \        std::sort(z.begin(), z.end(),\n                  [&](auto i, auto j)\
    \ { return s[i] != s[j] ? s[i] < s[j] : i < j; });\n        return z;\n    };\n\
    \    auto r = order(rx), b = order(bx);\n    std::map<std::pair<U, std::size_t>,\
    \ bool> avail;\n    std::size_t j = 0;\n    std::vector<std::pair<std::size_t,\
    \ std::size_t>> ans;\n    for (auto t : b) {\n        while (j < r.size() && rx[r[j]]\
    \ < bx[t]) {\n            avail.emplace(std::pair{ry[r[j]], r[j]}, true);\n  \
    \          ++j;\n        }\n        auto it = avail.lower_bound({by[t], 0});\n\
    \        if (it != avail.begin()) {\n            --it;\n            ans.emplace_back(it->first.second,\
    \ t);\n            avail.erase(it);\n        }\n    }\n    return ans;\n}\n} //\
    \ namespace eez::daily\n"
  dependsOn: []
  isVerificationFile: false
  path: daily/algorithm/TwoTraitDominancePairs.hpp
  requiredBy:
  - tests/sequence_operations_multiset_07.cpp
  timestamp: '2026-12-25 02:20:51+09:00'
  verificationStatus: LIBRARY_NO_TESTS
  verifiedWith: []
documentation_of: daily/algorithm/TwoTraitDominancePairs.hpp
layout: document
title: "\u4E8C\u5C5E\u6027\u3068\u3082\u53B3\u5BC6\u306B\u5C0F\u3055\u3044\u8981\u7D20\
  \u5BFE\u306E\u6700\u5927\u30DE\u30C3\u30C1\u30F3\u30B0"
---

赤と青の 2 種類の品はそれぞれ 2 属性を持つ。赤の両属性が青より厳密に小さいときのみまとめて消費できる。 最大個数の対応を元添字ペアで返す。

## API

名前空間は `eez::daily`。`strict_dominance_bag_pairs(red_x,red_y,blue_x,blue_y)`。同色内での属性配列長不一致は `invalid_argument`。属性の同値は不可。 入力配列の各要素は `uint32_t`、長さは $2^{32}-1$ 以下（超過時は `length_error`）。

~~~cpp
#include "daily/algorithm/TwoTraitDominancePairs.hpp"
#include <cassert>
#include <vector>
int main() {
    using namespace eez::daily;
    using A = std::vector<std::uint32_t>;
    auto w=strict_dominance_bag_pairs(A{1,2},A{2,1},A{2,3},A{3,2}); assert(w.size()==2);
}
~~~

## 正当性と計算量

青を第 1 属性の昇順で処理し、赤の候補として第 1 属性が厳密に小さい品だけを加える。第 2 属性が許す候補の最大を選ぶ。元の最適解で別の候補を使っていたなら、それより難しい（第 2 属性の大きい）赤をここで消費し、容易な赤を後の対応に回せる。これは組数を減らさない。

総品数 $N$ として時間 $O(N\log N)$、出力を含む追加空間 $O(N)$。
