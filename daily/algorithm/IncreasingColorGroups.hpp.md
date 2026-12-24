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
    - https://28q.github.io/eezCPLibrary/daily/algorithm/IncreasingColorGroups.hpp.html
    - https://github.com/28q/eezCPLibrary/blob/main/daily/algorithm/IncreasingColorGroups.hpp
  bundledCode: "#line 2 \"daily/algorithm/IncreasingColorGroups.hpp\"\n// https://28q.github.io/eezCPLibrary/daily/algorithm/IncreasingColorGroups.hpp.html\n\
    #include <algorithm>\n#include <cstddef>\n#include <cstdint>\n#include <limits>\n\
    #include <span>\n#include <stdexcept>\n#include <vector>\n\nnamespace eez::daily\
    \ {\nnamespace maximum_increasing_color_groups_detail {\nusing U = std::uint64_t;\n\
    inline void check(std::size_t n) { if (n > std::numeric_limits<std::uint32_t>::max())\
    \ throw std::length_error(\"label or item count exceeds UINT32_MAX\"); }\n} //\
    \ namespace maximum_increasing_color_groups_detail\n\ninline std::uint64_t maximum_increasing_color_groups(std::span<const\
    \ std::uint32_t> c) {\n    using namespace maximum_increasing_color_groups_detail;\n\
    \    check(c.size()); std::vector<std::uint32_t> a(c.begin(),c.end()); std::sort(a.begin(),a.end());\n\
    \    auto ok=[&](U g) {\n        U small=0; std::size_t j=0;\n        for(U r=1;r<=g;++r)\
    \ {\n            while(j<a.size() && a[j]<r) small+=a[j++];\n            if(small+r*(a.size()-j)<r*(2*g-r+1)/2)\
    \ return false;\n        }\n        return true;\n    };\n    U lo=0,hi=a.size()+U{1};\n\
    \    while(lo+1<hi) { U mid=(lo+hi)/2; if(ok(mid)) lo=mid; else hi=mid; }\n  \
    \  return lo;\n}\n} // namespace eez::daily\n"
  code: "#pragma once  // https://github.com/28q/eezCPLibrary/blob/main/daily/algorithm/IncreasingColorGroups.hpp\n\
    // https://28q.github.io/eezCPLibrary/daily/algorithm/IncreasingColorGroups.hpp.html\n\
    #include <algorithm>\n#include <cstddef>\n#include <cstdint>\n#include <limits>\n\
    #include <span>\n#include <stdexcept>\n#include <vector>\n\nnamespace eez::daily\
    \ {\nnamespace maximum_increasing_color_groups_detail {\nusing U = std::uint64_t;\n\
    inline void check(std::size_t n) { if (n > std::numeric_limits<std::uint32_t>::max())\
    \ throw std::length_error(\"label or item count exceeds UINT32_MAX\"); }\n} //\
    \ namespace maximum_increasing_color_groups_detail\n\ninline std::uint64_t maximum_increasing_color_groups(std::span<const\
    \ std::uint32_t> c) {\n    using namespace maximum_increasing_color_groups_detail;\n\
    \    check(c.size()); std::vector<std::uint32_t> a(c.begin(),c.end()); std::sort(a.begin(),a.end());\n\
    \    auto ok=[&](U g) {\n        U small=0; std::size_t j=0;\n        for(U r=1;r<=g;++r)\
    \ {\n            while(j<a.size() && a[j]<r) small+=a[j++];\n            if(small+r*(a.size()-j)<r*(2*g-r+1)/2)\
    \ return false;\n        }\n        return true;\n    };\n    U lo=0,hi=a.size()+U{1};\n\
    \    while(lo+1<hi) { U mid=(lo+hi)/2; if(ok(mid)) lo=mid; else hi=mid; }\n  \
    \  return lo;\n}\n} // namespace eez::daily\n"
  dependsOn: []
  isVerificationFile: false
  path: daily/algorithm/IncreasingColorGroups.hpp
  requiredBy:
  - tests/sequence_operations_multiset_01.cpp
  timestamp: '2026-12-25 01:44:48+09:00'
  verificationStatus: LIBRARY_NO_TESTS
  verifiedWith: []
documentation_of: daily/algorithm/IncreasingColorGroups.hpp
layout: document
title: "\u540C\u8272\u3092\u91CD\u306D\u305A\u5927\u304D\u3055\u304C\u5897\u3048\u308B\
  \u30B0\u30EB\u30FC\u30D7\u3092\u4F5C\u308B"
---

色別上限が与えられる。各グループは同色を 2 回使わず、グループの大きさは正で狭義増加とする。余りは捨ててよい。 作れるグループ数の最大値を求める。

## API

名前空間は `eez::daily`。`maximum_increasing_color_groups(limits)`。色ごとに指定した上限まで使用可能。 入力配列の各要素は `uint32_t`、長さは $2^{32}-1$ 以下（超過時は `length_error`）。

~~~cpp
#include "daily/algorithm/IncreasingColorGroups.hpp"
#include <cassert>
#include <vector>
int main() {
    using namespace eez::daily;
    using A = std::vector<std::uint32_t>;
    assert(maximum_increasing_color_groups(A{1,2,5})==3);
}
~~~

## 正当性と計算量

グループ数 $g$ を固定すると、大きさを $1,2,\ldots,g$ に削れる。各色から各グループに 1 本の容量 1 の辺を張る二部流を考える。任意の $r$ グループが消費できる色個数は高々 $\sum_i\min(c_i,r)$。最大流最小カット定理より、全グループ部分集合について需要の和がこの容量以下なら十分。大きい $r$ 組の和 $r(2g-r+1)/2$ だけを各 $r$ で照合すればよい。ソート後に色上限の総和を掃き、$g$ を二分探索する。

色数 $D$ として時間 $O(D\log D)$、追加空間 $O(D)$。
