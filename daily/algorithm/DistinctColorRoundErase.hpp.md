---
data:
  _extendedDependsOn: []
  _extendedRequiredBy:
  - icon: ':warning:'
    path: tests/sequence_operations_multiset_01.cpp
    title: tests/sequence_operations_multiset_01.cpp
  _extendedVerifiedWith: []
  _isVerificationFailed: false
  _pathExtension: hpp
  _verificationStatusIcon: ':warning:'
  attributes:
    links:
    - https://28q.github.io/eezCPLibrary/daily/algorithm/DistinctColorRoundErase.hpp.html
    - https://github.com/28q/eezCPLibrary/blob/main/daily/algorithm/DistinctColorRoundErase.hpp
  bundledCode: "#line 2 \"daily/algorithm/DistinctColorRoundErase.hpp\"\n// https://28q.github.io/eezCPLibrary/daily/algorithm/DistinctColorRoundErase.hpp.html\n\
    #include <algorithm>\n#include <cstddef>\n#include <cstdint>\n#include <limits>\n\
    #include <optional>\n#include <span>\n#include <stdexcept>\n\nnamespace eez::daily\
    \ {\nnamespace distinct_color_erase_rounds_detail {\nusing U = std::uint64_t;\n\
    inline void check(std::size_t n) { if (n > std::numeric_limits<std::uint32_t>::max())\
    \ throw std::length_error(\"label or item count exceeds UINT32_MAX\"); }\n} //\
    \ namespace distinct_color_erase_rounds_detail\n\ninline std::optional<std::uint64_t>\
    \ distinct_color_erase_rounds(std::span<const std::uint32_t> p, std::span<const\
    \ std::uint32_t> q, std::uint32_t k) {\n    using namespace distinct_color_erase_rounds_detail;\n\
    \    check(p.size()); check(q.size());\n    if (p.size()!=q.size() || !k) return\
    \ std::nullopt;\n    U sum=0, top=0;\n    for (std::size_t i=0;i<p.size();++i)\
    \ {\n        if (q[i]>p[i]) return std::nullopt;\n        U d=p[i]-q[i]; sum+=d;\
    \ top=std::max(top,d);\n    }\n    if (sum%k || top>sum/k) return std::nullopt;\n\
    \    return sum/k;\n}\n} // namespace eez::daily\n"
  code: "#pragma once  // https://github.com/28q/eezCPLibrary/blob/main/daily/algorithm/DistinctColorRoundErase.hpp\n\
    // https://28q.github.io/eezCPLibrary/daily/algorithm/DistinctColorRoundErase.hpp.html\n\
    #include <algorithm>\n#include <cstddef>\n#include <cstdint>\n#include <limits>\n\
    #include <optional>\n#include <span>\n#include <stdexcept>\n\nnamespace eez::daily\
    \ {\nnamespace distinct_color_erase_rounds_detail {\nusing U = std::uint64_t;\n\
    inline void check(std::size_t n) { if (n > std::numeric_limits<std::uint32_t>::max())\
    \ throw std::length_error(\"label or item count exceeds UINT32_MAX\"); }\n} //\
    \ namespace distinct_color_erase_rounds_detail\n\ninline std::optional<std::uint64_t>\
    \ distinct_color_erase_rounds(std::span<const std::uint32_t> p, std::span<const\
    \ std::uint32_t> q, std::uint32_t k) {\n    using namespace distinct_color_erase_rounds_detail;\n\
    \    check(p.size()); check(q.size());\n    if (p.size()!=q.size() || !k) return\
    \ std::nullopt;\n    U sum=0, top=0;\n    for (std::size_t i=0;i<p.size();++i)\
    \ {\n        if (q[i]>p[i]) return std::nullopt;\n        U d=p[i]-q[i]; sum+=d;\
    \ top=std::max(top,d);\n    }\n    if (sum%k || top>sum/k) return std::nullopt;\n\
    \    return sum/k;\n}\n} // namespace eez::daily\n"
  dependsOn: []
  isVerificationFile: false
  path: daily/algorithm/DistinctColorRoundErase.hpp
  requiredBy:
  - tests/sequence_operations_multiset_01.cpp
  timestamp: '2026-12-25 01:44:48+09:00'
  verificationStatus: LIBRARY_NO_TESTS
  verifiedWith: []
documentation_of: daily/algorithm/DistinctColorRoundErase.hpp
layout: document
title: "\u7570\u306A\u308B K \u8272\u3092\u540C\u6642\u306B\u53D6\u308A\u9664\u304F"
---

色ごとの所持数 $p_i$ と目標 $q_i$ に対し、毎手ちょうど $K$ 種の色を選び各 1 個消す。 目標までの手数または不可能を求める。

## API

名前空間は `eez::daily`。`distinct_color_erase_rounds(p,q,k)` は手数または `nullopt`。ラベルは共通の添字で、長さ不一致・ゼロ幅も `nullopt`。 入力配列の各要素は `uint32_t`、長さは $2^{32}-1$ 以下（超過時は `length_error`）。

~~~cpp
#include "daily/algorithm/DistinctColorRoundErase.hpp"
#include <cassert>
#include <vector>
int main() {
    using namespace eez::daily;
    using A = std::vector<std::uint32_t>;
    assert(distinct_color_erase_rounds(A{2,2,2}, A{1,1,0}, 2) == 2);
}
~~~

## 正当性と計算量

各色の余剰を $d_i$ とし、その和を $KT$ と書けなければ不可能。各色は 1 手に 1 回しか使えず $d_i\le T$ が必要。十分性は $T$ 列を円順に用意して各色の $d_i$ 個を順に並べると分かる。同色は同じ列を二度通らず、各列はちょうど $K$ 個。全列が実行可能な手になる。

色数 $D$ に対して時間 $O(D)$、追加空間 $O(1)$。
