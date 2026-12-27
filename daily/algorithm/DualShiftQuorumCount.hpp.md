---
data:
  _extendedDependsOn: []
  _extendedRequiredBy:
  - icon: ':warning:'
    path: tests/multiset_expansion_23.cpp
    title: tests/multiset_expansion_23.cpp
  - icon: ':warning:'
    path: tests/multiset_expansion_23_samples.cpp
    title: tests/multiset_expansion_23_samples.cpp
  _extendedVerifiedWith: []
  _isVerificationFailed: false
  _pathExtension: hpp
  _verificationStatusIcon: ':warning:'
  attributes:
    links:
    - https://28q.github.io/eezCPLibrary/daily/algorithm/DualShiftQuorumCount.hpp.html
    - https://github.com/28q/eezCPLibrary/blob/main/daily/algorithm/DualShiftQuorumCount.hpp
  bundledCode: "#line 2 \"daily/algorithm/DualShiftQuorumCount.hpp\"\n// https://28q.github.io/eezCPLibrary/daily/algorithm/DualShiftQuorumCount.hpp.html\n\
    #include <algorithm>\n#include <cstddef>\n#include <cstdint>\n#include <functional>\n\
    #include <span>\n#include <stdexcept>\n#include <utility>\n#include <vector>\n\
    \nnamespace eez::daily {\ninline std::uint64_t dual_shift_quorum_count(std::span<const\
    \ std::pair<std::uint32_t, std::uint32_t>> s,\n                              \
    \               std::uint64_t ga, std::uint64_t gb) {\n    using U = std::uint64_t;\n\
    \    using P = std::pair<U, U>;\n    if (s.size() > 24)\n        throw std::length_error(\"\
    shift limit\");\n    auto gen = [](auto a) {\n        std::vector<P> v{P{0, 0}};\n\
    \        for (auto [x, y] : a) {\n            auto n = v.size();\n           \
    \ v.resize(3 * n);\n            for (std::size_t i = 0; i < n; ++i) {\n      \
    \          auto [p, q] = v[i];\n                v[i] = {p + x, q};\n         \
    \       v[i + n] = {p, q + y};\n                v[i + 2 * n] = {p + x, q + y};\n\
    \            }\n        }\n        return v;\n    };\n    auto l = gen(s.first(s.size()\
    \ / 2)), r = gen(s.subspan(s.size() / 2));\n    std::sort(l.begin(), l.end());\n\
    \    std::sort(r.begin(), r.end(), std::greater<P>{});\n    std::vector<U> b;\n\
    \    for (auto p : r)\n        b.push_back(p.second);\n    std::sort(b.begin(),\
    \ b.end());\n    b.erase(std::unique(b.begin(), b.end()), b.end());\n    std::vector<unsigned>\
    \ bit(b.size() + 1);\n    U ans = 0;\n    std::size_t j = 0;\n    for (auto [x,\
    \ y] : l) {\n        U na = ga > x ? ga - x : 0, nb = gb > y ? gb - y : 0;\n \
    \       while (j < r.size() && r[j].first >= na) {\n            auto t =\n   \
    \             static_cast<std::size_t>(std::lower_bound(b.begin(), b.end(), r[j].second)\
    \ - b.begin()) + 1;\n            for (; t < bit.size(); t += t & -t)\n       \
    \         ++bit[t];\n            ++j;\n        }\n        auto k = static_cast<std::size_t>(std::lower_bound(b.begin(),\
    \ b.end(), nb) - b.begin());\n        std::size_t less = 0;\n        for (; k;\
    \ k -= k & -k)\n            less += bit[k];\n        ans += j - less;\n    }\n\
    \    return ans;\n}\n} // namespace eez::daily\n"
  code: "#pragma once // https://github.com/28q/eezCPLibrary/blob/main/daily/algorithm/DualShiftQuorumCount.hpp\n\
    // https://28q.github.io/eezCPLibrary/daily/algorithm/DualShiftQuorumCount.hpp.html\n\
    #include <algorithm>\n#include <cstddef>\n#include <cstdint>\n#include <functional>\n\
    #include <span>\n#include <stdexcept>\n#include <utility>\n#include <vector>\n\
    \nnamespace eez::daily {\ninline std::uint64_t dual_shift_quorum_count(std::span<const\
    \ std::pair<std::uint32_t, std::uint32_t>> s,\n                              \
    \               std::uint64_t ga, std::uint64_t gb) {\n    using U = std::uint64_t;\n\
    \    using P = std::pair<U, U>;\n    if (s.size() > 24)\n        throw std::length_error(\"\
    shift limit\");\n    auto gen = [](auto a) {\n        std::vector<P> v{P{0, 0}};\n\
    \        for (auto [x, y] : a) {\n            auto n = v.size();\n           \
    \ v.resize(3 * n);\n            for (std::size_t i = 0; i < n; ++i) {\n      \
    \          auto [p, q] = v[i];\n                v[i] = {p + x, q};\n         \
    \       v[i + n] = {p, q + y};\n                v[i + 2 * n] = {p + x, q + y};\n\
    \            }\n        }\n        return v;\n    };\n    auto l = gen(s.first(s.size()\
    \ / 2)), r = gen(s.subspan(s.size() / 2));\n    std::sort(l.begin(), l.end());\n\
    \    std::sort(r.begin(), r.end(), std::greater<P>{});\n    std::vector<U> b;\n\
    \    for (auto p : r)\n        b.push_back(p.second);\n    std::sort(b.begin(),\
    \ b.end());\n    b.erase(std::unique(b.begin(), b.end()), b.end());\n    std::vector<unsigned>\
    \ bit(b.size() + 1);\n    U ans = 0;\n    std::size_t j = 0;\n    for (auto [x,\
    \ y] : l) {\n        U na = ga > x ? ga - x : 0, nb = gb > y ? gb - y : 0;\n \
    \       while (j < r.size() && r[j].first >= na) {\n            auto t =\n   \
    \             static_cast<std::size_t>(std::lower_bound(b.begin(), b.end(), r[j].second)\
    \ - b.begin()) + 1;\n            for (; t < bit.size(); t += t & -t)\n       \
    \         ++bit[t];\n            ++j;\n        }\n        auto k = static_cast<std::size_t>(std::lower_bound(b.begin(),\
    \ b.end(), nb) - b.begin());\n        std::size_t less = 0;\n        for (; k;\
    \ k -= k & -k)\n            less += bit[k];\n        ans += j - less;\n    }\n\
    \    return ans;\n}\n} // namespace eez::daily\n"
  dependsOn: []
  isVerificationFile: false
  path: daily/algorithm/DualShiftQuorumCount.hpp
  requiredBy:
  - tests/multiset_expansion_23.cpp
  - tests/multiset_expansion_23_samples.cpp
  timestamp: '2026-12-27 18:11:16+09:00'
  verificationStatus: LIBRARY_NO_TESTS
  verifiedWith: []
documentation_of: daily/algorithm/DualShiftQuorumCount.hpp
layout: document
title: "\u5404\u52E4\u52D9\u306B\u5FC5\u305A\u4E00\u4EBA\u4EE5\u4E0A\u3092\u914D\u7F6E\
  \u3057\u3001\u4E8C\u4EBA\u304C\u5225\u3005\u306E\u6E80\u8DB3\u5EA6\u57FA\u6E96\u3092\
  \u6E80\u305F\u3059\u5272\u5F53\u6570\u3092\u6C42\u3081\u308B"
---

各日はAのみ、Bのみ、両方のいずれかが勤務する。個人ごとの日別得点と必要合計点を与える。 両方の下限を満たす異なる配置の総数を正確に返す。

## API

`dual_shift_quorum_count(shifts,goal_a,goal_b)`。各得点は32ビット非負、日数24以下。

~~~cpp
#include "daily/algorithm/DualShiftQuorumCount.hpp"
#include <cassert>
#include <vector>
int main() {
    using namespace eez::daily;
    std::vector<std::pair<std::uint32_t,std::uint32_t>> a{ {5,3} }; assert(dual_shift_quorum_count(a,1,1)==1);
}
~~~

## 正当性と計算量

日を二分し、半分ごとの得点対を三択で列挙する。左の得点対をAの昇順に見れば、右で必要なA得点は非増加。Aを満たす右候補を取り込みながら、Bの座標圧縮とFenwick木でBも足りるものを数える。重複した得点でも割当は別なので度数を加算する。

時間 $O(N3^{\lceil N/2\rceil})$、空間 $O(3^{\lceil N/2\rceil})$。
