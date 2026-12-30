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
    - https://28q.github.io/eezCPLibrary/daily/algorithm/RobinHoodMultisetDistance.hpp.html
    - https://github.com/28q/eezCPLibrary/blob/main/daily/algorithm/RobinHoodMultisetDistance.hpp
  bundledCode: "#line 2 \"daily/algorithm/RobinHoodMultisetDistance.hpp\"\n// https://28q.github.io/eezCPLibrary/daily/algorithm/RobinHoodMultisetDistance.hpp.html\n\
    #include <algorithm>\n#include <cstddef>\n#include <cstdint>\n#include <limits>\n\
    #include <optional>\n#include <span>\n#include <stdexcept>\n#include <vector>\n\
    \nnamespace eez::daily {\nnamespace robin_hood_multiset_distance_detail {\nusing\
    \ U = std::uint64_t;\ninline void check(std::size_t n) { if (n > std::numeric_limits<std::uint32_t>::max())\
    \ throw std::length_error(\"label or item count exceeds UINT32_MAX\"); }\n} //\
    \ namespace robin_hood_multiset_distance_detail\n\ninline std::optional<std::uint64_t>\
    \ robin_hood_multiset_distance(std::span<const std::uint32_t> p, std::span<const\
    \ std::uint32_t> q) {\n    using namespace robin_hood_multiset_distance_detail;\n\
    \    check(p.size()); check(q.size()); if(p.size()!=q.size()) return std::nullopt;\n\
    \    std::vector<std::uint32_t>a(p.begin(),p.end()),b(q.begin(),q.end());\n  \
    \  std::sort(a.rbegin(),a.rend()); std::sort(b.rbegin(),b.rend());\n    U ps=0,qs=0,moves=0;\n\
    \    for(std::size_t i=0;i<a.size();++i) {\n        ps+=a[i]; qs+=b[i]; if(ps<qs)\
    \ return std::nullopt;\n        if(a[i]>b[i]) moves+=a[i]-b[i];\n    }\n    if(ps!=qs)\
    \ return std::nullopt;\n    return moves;\n}\n} // namespace eez::daily\n"
  code: "#pragma once  // https://github.com/28q/eezCPLibrary/blob/main/daily/algorithm/RobinHoodMultisetDistance.hpp\n\
    // https://28q.github.io/eezCPLibrary/daily/algorithm/RobinHoodMultisetDistance.hpp.html\n\
    #include <algorithm>\n#include <cstddef>\n#include <cstdint>\n#include <limits>\n\
    #include <optional>\n#include <span>\n#include <stdexcept>\n#include <vector>\n\
    \nnamespace eez::daily {\nnamespace robin_hood_multiset_distance_detail {\nusing\
    \ U = std::uint64_t;\ninline void check(std::size_t n) { if (n > std::numeric_limits<std::uint32_t>::max())\
    \ throw std::length_error(\"label or item count exceeds UINT32_MAX\"); }\n} //\
    \ namespace robin_hood_multiset_distance_detail\n\ninline std::optional<std::uint64_t>\
    \ robin_hood_multiset_distance(std::span<const std::uint32_t> p, std::span<const\
    \ std::uint32_t> q) {\n    using namespace robin_hood_multiset_distance_detail;\n\
    \    check(p.size()); check(q.size()); if(p.size()!=q.size()) return std::nullopt;\n\
    \    std::vector<std::uint32_t>a(p.begin(),p.end()),b(q.begin(),q.end());\n  \
    \  std::sort(a.rbegin(),a.rend()); std::sort(b.rbegin(),b.rend());\n    U ps=0,qs=0,moves=0;\n\
    \    for(std::size_t i=0;i<a.size();++i) {\n        ps+=a[i]; qs+=b[i]; if(ps<qs)\
    \ return std::nullopt;\n        if(a[i]>b[i]) moves+=a[i]-b[i];\n    }\n    if(ps!=qs)\
    \ return std::nullopt;\n    return moves;\n}\n} // namespace eez::daily\n"
  dependsOn: []
  isVerificationFile: false
  path: daily/algorithm/RobinHoodMultisetDistance.hpp
  requiredBy:
  - tests/sequence_operations_multiset_01.cpp
  timestamp: '2026-12-25 01:44:48+09:00'
  verificationStatus: LIBRARY_NO_TESTS
  verifiedWith: []
documentation_of: daily/algorithm/RobinHoodMultisetDistance.hpp
layout: document
title: "\u5927\u304D\u3044\u8981\u7D20\u304B\u3089\u5C0F\u3055\u3044\u8981\u7D20\u3078\
  \u306E\u5358\u4F4D\u79FB\u9001\u306B\u3088\u308B\u591A\u91CD\u96C6\u5408\u5909\u63DB"
---

非負整数の山の多重集合 $P,Q$ が与えられる。差が 2 以上の 2 山を選び、高い方から低い方へ 1 個移す。並べ替えは自由。 到達可能なら最小移動数を求める。

## API

名前空間は `eez::daily`。`robin_hood_multiset_distance(p,q)`。山数不一致、質量不一致、または到達不能なら `nullopt`。 入力配列の各要素は `uint32_t`、長さは $2^{32}-1$ 以下（超過時は `length_error`）。

~~~cpp
#include "daily/algorithm/RobinHoodMultisetDistance.hpp"
#include <cassert>
#include <vector>
int main() {
    using namespace eez::daily;
    using A = std::vector<std::uint32_t>;
    assert(robin_hood_multiset_distance(A{8,2,0},A{4,4,2})==4);
}
~~~

## 正当性と計算量

降順に整列する。各操作で上位 $j$ 山の合計は増えないので、すべての累積和で元が目標以上、かつ総和一致が必要。これが成立すれば左から見て各不足を手前の余剰から補える。供給側 $i$ はまだ $p_i>q_i$、需要側 $j$ は $p_j<q_j$ で、$q_i\ge q_j$ より差は必ず 2 以上。これで初期余剰和と同じ手数で終了する。整列対応は交差を解消する交換により絶対差和を最小化し、1 手は絶対差和を高々 2 しか減らせないので、これより少ない手数はない。

山数 $N$ として時間 $O(N\log N)$、追加空間 $O(N)$。
