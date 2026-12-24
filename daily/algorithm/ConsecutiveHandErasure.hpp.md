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
    - https://28q.github.io/eezCPLibrary/daily/algorithm/ConsecutiveHandErasure.hpp.html
    - https://github.com/28q/eezCPLibrary/blob/main/daily/algorithm/ConsecutiveHandErasure.hpp
  bundledCode: "#line 2 \"daily/algorithm/ConsecutiveHandErasure.hpp\"\n// https://28q.github.io/eezCPLibrary/daily/algorithm/ConsecutiveHandErasure.hpp.html\n\
    #include <algorithm>\n#include <cstddef>\n#include <cstdint>\n#include <limits>\n\
    #include <map>\n#include <span>\n#include <stdexcept>\n\nnamespace eez::daily\
    \ {\nnamespace consecutive_hand_erasable_detail {\nusing U = std::uint64_t;\n\
    inline void check(std::size_t n) { if (n > std::numeric_limits<std::uint32_t>::max())\
    \ throw std::length_error(\"label or item count exceeds UINT32_MAX\"); }\n} //\
    \ namespace consecutive_hand_erasable_detail\n\ninline bool consecutive_hand_erasable(std::span<const\
    \ std::uint32_t> a, std::uint32_t k, std::uint32_t d=1) {\n    using namespace\
    \ consecutive_hand_erasable_detail;\n    check(a.size()); if(!k || !d || a.size()%k)\
    \ return false;\n    std::map<U,U> f; for(U x:a) ++f[x];\n    while(!f.empty())\
    \ {\n        const auto x=f.begin()->first, n=f.begin()->second;\n        for(U\
    \ j=0;j<k;++j) {\n            const U key=x+j*d; auto it=f.find(key);\n      \
    \      if(it==f.end() || it->second<n) return false;\n            it->second-=n;\
    \ if(!it->second) f.erase(it);\n        }\n    }\n    return true;\n}\n} // namespace\
    \ eez::daily\n"
  code: "#pragma once  // https://github.com/28q/eezCPLibrary/blob/main/daily/algorithm/ConsecutiveHandErasure.hpp\n\
    // https://28q.github.io/eezCPLibrary/daily/algorithm/ConsecutiveHandErasure.hpp.html\n\
    #include <algorithm>\n#include <cstddef>\n#include <cstdint>\n#include <limits>\n\
    #include <map>\n#include <span>\n#include <stdexcept>\n\nnamespace eez::daily\
    \ {\nnamespace consecutive_hand_erasable_detail {\nusing U = std::uint64_t;\n\
    inline void check(std::size_t n) { if (n > std::numeric_limits<std::uint32_t>::max())\
    \ throw std::length_error(\"label or item count exceeds UINT32_MAX\"); }\n} //\
    \ namespace consecutive_hand_erasable_detail\n\ninline bool consecutive_hand_erasable(std::span<const\
    \ std::uint32_t> a, std::uint32_t k, std::uint32_t d=1) {\n    using namespace\
    \ consecutive_hand_erasable_detail;\n    check(a.size()); if(!k || !d || a.size()%k)\
    \ return false;\n    std::map<U,U> f; for(U x:a) ++f[x];\n    while(!f.empty())\
    \ {\n        const auto x=f.begin()->first, n=f.begin()->second;\n        for(U\
    \ j=0;j<k;++j) {\n            const U key=x+j*d; auto it=f.find(key);\n      \
    \      if(it==f.end() || it->second<n) return false;\n            it->second-=n;\
    \ if(!it->second) f.erase(it);\n        }\n    }\n    return true;\n}\n} // namespace\
    \ eez::daily\n"
  dependsOn: []
  isVerificationFile: false
  path: daily/algorithm/ConsecutiveHandErasure.hpp
  requiredBy:
  - tests/sequence_operations_multiset_01.cpp
  timestamp: '2026-12-25 01:44:48+09:00'
  verificationStatus: LIBRARY_NO_TESTS
  verifiedWith: []
documentation_of: daily/algorithm/ConsecutiveHandErasure.hpp
layout: document
title: "\u516C\u5DEE\u56FA\u5B9A\u306E\u7B49\u5DEE\u6570\u5217\u3092 1 \u7D44\u305A\
  \u3064\u6D88\u3059"
---

非負整数の多重集合から、長さ $K$、公差 $d>0$ の等差数列を 1 本ずつ取り除く。 空にできるか判定する。

## API

名前空間は `eez::daily`。`consecutive_hand_erasable(values,k,d=1)`。要素列（頻度配列ではない）を渡す。$K=0$ または $d=0$ は `false`。 入力配列の各要素は `uint32_t`、長さは $2^{32}-1$ 以下（超過時は `length_error`）。

~~~cpp
#include "daily/algorithm/ConsecutiveHandErasure.hpp"
#include <cassert>
#include <vector>
int main() {
    using namespace eez::daily;
    using A = std::vector<std::uint32_t>;
    assert(consecutive_hand_erasable(A{1,3,3,5},2,2));
}
~~~

## 正当性と計算量

現存する最小値はそれより小さい前任者がないため、すべて新しい組の先頭となる。その個数ぶん各後続値を引き、一つでも不足すれば不可能。成功した組を除いた残りに同じ議論を適用できる。

要素数 $N$、異なる値数 $D$ として時間 $O(N\log D)$、追加空間 $O(D)$。 対数の引数は計算量表記では最低 2 とする。
