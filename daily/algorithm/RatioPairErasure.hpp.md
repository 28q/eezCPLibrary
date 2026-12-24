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
    - https://28q.github.io/eezCPLibrary/daily/algorithm/RatioPairErasure.hpp.html
    - https://github.com/28q/eezCPLibrary/blob/main/daily/algorithm/RatioPairErasure.hpp
  bundledCode: "#line 2 \"daily/algorithm/RatioPairErasure.hpp\"\n// https://28q.github.io/eezCPLibrary/daily/algorithm/RatioPairErasure.hpp.html\n\
    #include <algorithm>\n#include <cstddef>\n#include <cstdint>\n#include <limits>\n\
    #include <map>\n#include <span>\n#include <stdexcept>\n\nnamespace eez::daily\
    \ {\nnamespace ratio_pair_erasable_detail {\nusing U = std::uint64_t;\ninline\
    \ void check(std::size_t n) { if (n > std::numeric_limits<std::uint32_t>::max())\
    \ throw std::length_error(\"label or item count exceeds UINT32_MAX\"); }\n} //\
    \ namespace ratio_pair_erasable_detail\n\ninline bool ratio_pair_erasable(std::span<const\
    \ std::uint32_t> a, std::uint32_t r) {\n    using namespace ratio_pair_erasable_detail;\n\
    \    check(a.size()); if(r<2 || a.size()%2) return false;\n    std::map<U,U> f;\
    \ U zeros=0;\n    for(U x:a) { if(x) ++f[x]; else ++zeros; }\n    if(zeros%2)\
    \ return false;\n    while(!f.empty()) {\n        auto [x,n]=*f.begin(); f.erase(f.begin());\n\
    \        auto it=f.find(x*r); if(it==f.end() || it->second<n) return false;\n\
    \        it->second-=n; if(!it->second) f.erase(it);\n    }\n    return true;\n\
    }\n} // namespace eez::daily\n"
  code: "#pragma once  // https://github.com/28q/eezCPLibrary/blob/main/daily/algorithm/RatioPairErasure.hpp\n\
    // https://28q.github.io/eezCPLibrary/daily/algorithm/RatioPairErasure.hpp.html\n\
    #include <algorithm>\n#include <cstddef>\n#include <cstdint>\n#include <limits>\n\
    #include <map>\n#include <span>\n#include <stdexcept>\n\nnamespace eez::daily\
    \ {\nnamespace ratio_pair_erasable_detail {\nusing U = std::uint64_t;\ninline\
    \ void check(std::size_t n) { if (n > std::numeric_limits<std::uint32_t>::max())\
    \ throw std::length_error(\"label or item count exceeds UINT32_MAX\"); }\n} //\
    \ namespace ratio_pair_erasable_detail\n\ninline bool ratio_pair_erasable(std::span<const\
    \ std::uint32_t> a, std::uint32_t r) {\n    using namespace ratio_pair_erasable_detail;\n\
    \    check(a.size()); if(r<2 || a.size()%2) return false;\n    std::map<U,U> f;\
    \ U zeros=0;\n    for(U x:a) { if(x) ++f[x]; else ++zeros; }\n    if(zeros%2)\
    \ return false;\n    while(!f.empty()) {\n        auto [x,n]=*f.begin(); f.erase(f.begin());\n\
    \        auto it=f.find(x*r); if(it==f.end() || it->second<n) return false;\n\
    \        it->second-=n; if(!it->second) f.erase(it);\n    }\n    return true;\n\
    }\n} // namespace eez::daily\n"
  dependsOn: []
  isVerificationFile: false
  path: daily/algorithm/RatioPairErasure.hpp
  requiredBy:
  - tests/sequence_operations_multiset_01.cpp
  timestamp: '2026-12-25 01:44:48+09:00'
  verificationStatus: LIBRARY_NO_TESTS
  verifiedWith: []
documentation_of: daily/algorithm/RatioPairErasure.hpp
layout: document
title: "\u4E00\u5B9A\u500D\u7387\u306E\u7D44\u3092\u6D88\u3057\u3066\u7A7A\u306B\u3059\
  \u308B"
---

非負整数の多重集合から、$x$ と $rx$ を 1 個ずつ消す。 全要素をペアにできるか判定する。

## API

名前空間は `eez::daily`。`ratio_pair_erasable(values,r)` は倍率 $r\ge2$ 専用（それ以外は `false`）。0 同士はペアにできる。 入力配列の各要素は `uint32_t`、長さは $2^{32}-1$ 以下（超過時は `length_error`）。

~~~cpp
#include "daily/algorithm/RatioPairErasure.hpp"
#include <cassert>
#include <vector>
int main() {
    using namespace eez::daily;
    using A = std::vector<std::uint32_t>;
    assert(ratio_pair_erasable(A{0,0,3,6,6,12},2));
}
~~~

## 正当性と計算量

正の最小値は大きい側になれない。その全個数に等しい個数を $rx$ 側から引く操作が強制される。反復で空になれば十分。0 は正の値と組めないので偶数個が必要十分。積の比較は 64 bit で行う。

要素数 $N$、異なる値数 $D$ として時間 $O(N\log D)$、追加空間 $O(D)$。 対数の引数は計算量表記では最低 2 とする。
