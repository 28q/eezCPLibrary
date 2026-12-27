---
data:
  _extendedDependsOn: []
  _extendedRequiredBy:
  - icon: ':warning:'
    path: tests/multiset_expansion_08.cpp
    title: tests/multiset_expansion_08.cpp
  - icon: ':warning:'
    path: tests/multiset_expansion_08_samples.cpp
    title: tests/multiset_expansion_08_samples.cpp
  _extendedVerifiedWith: []
  _isVerificationFailed: false
  _pathExtension: hpp
  _verificationStatusIcon: ':warning:'
  attributes:
    links:
    - https://28q.github.io/eezCPLibrary/daily/algorithm/GlobalBagSubstitutions.hpp.html
    - https://github.com/28q/eezCPLibrary/blob/main/daily/algorithm/GlobalBagSubstitutions.hpp
  bundledCode: "#line 2 \"daily/algorithm/GlobalBagSubstitutions.hpp\"\n// https://28q.github.io/eezCPLibrary/daily/algorithm/GlobalBagSubstitutions.hpp.html\n\
    #include <algorithm>\n#include <cstddef>\n#include <cstdint>\n#include <limits>\n\
    #include <map>\n#include <optional>\n#include <set>\n#include <span>\n#include\
    \ <stdexcept>\n#include <utility>\n#include <vector>\n\nnamespace eez::daily {\n\
    class GlobalBagSubstitutions{\n    using W=std::uint32_t;using U=std::uint64_t;std::map<W,W>\
    \ f_;U sum_=0;\npublic:\n    explicit GlobalBagSubstitutions(std::span<const W>\
    \ a){if(a.size()>std::numeric_limits<W>::max())throw std::length_error(\"size\"\
    );for(auto x:a){++f_[x];sum_+=x;}}\n    U sum()const{return sum_;}\n    W count(W\
    \ x)const{auto it=f_.find(x);return it==f_.end()?0:it->second;}\n    U replace_all(W\
    \ x,W y){if(x==y)return sum_;auto it=f_.find(x);if(it==f_.end())return sum_;W\
    \ k=it->second;f_[y]+=k;f_.erase(it);sum_=sum_-U(x)*k+U(y)*k;return sum_;}\n};\n\
    } // namespace eez::daily\n"
  code: "#pragma once // https://github.com/28q/eezCPLibrary/blob/main/daily/algorithm/GlobalBagSubstitutions.hpp\n\
    // https://28q.github.io/eezCPLibrary/daily/algorithm/GlobalBagSubstitutions.hpp.html\n\
    #include <algorithm>\n#include <cstddef>\n#include <cstdint>\n#include <limits>\n\
    #include <map>\n#include <optional>\n#include <set>\n#include <span>\n#include\
    \ <stdexcept>\n#include <utility>\n#include <vector>\n\nnamespace eez::daily {\n\
    class GlobalBagSubstitutions{\n    using W=std::uint32_t;using U=std::uint64_t;std::map<W,W>\
    \ f_;U sum_=0;\npublic:\n    explicit GlobalBagSubstitutions(std::span<const W>\
    \ a){if(a.size()>std::numeric_limits<W>::max())throw std::length_error(\"size\"\
    );for(auto x:a){++f_[x];sum_+=x;}}\n    U sum()const{return sum_;}\n    W count(W\
    \ x)const{auto it=f_.find(x);return it==f_.end()?0:it->second;}\n    U replace_all(W\
    \ x,W y){if(x==y)return sum_;auto it=f_.find(x);if(it==f_.end())return sum_;W\
    \ k=it->second;f_[y]+=k;f_.erase(it);sum_=sum_-U(x)*k+U(y)*k;return sum_;}\n};\n\
    } // namespace eez::daily\n"
  dependsOn: []
  isVerificationFile: false
  path: daily/algorithm/GlobalBagSubstitutions.hpp
  requiredBy:
  - tests/multiset_expansion_08_samples.cpp
  - tests/multiset_expansion_08.cpp
  timestamp: '2026-12-27 02:49:47+09:00'
  verificationStatus: LIBRARY_NO_TESTS
  verifiedWith: []
documentation_of: daily/algorithm/GlobalBagSubstitutions.hpp
layout: document
title: "\u888B\u306E\u540C\u3058\u5024\u3092\u4E00\u62EC\u3067\u7F6E\u304D\u63DB\u3048\
  \u7DCF\u548C\u3092\u66F4\u65B0\u3059\u308B"
---

非負整数の袋に対し、値 $x$ の品を全て同時に $y$ に変える操作を繰り返す。 操作後の値の総和と、任意の指定値の個数を返す。

## API

`GlobalBagSubstitutions(a)`、`replace_all(x,y)` は更新後の総和、`count(x)`、`sum()`。全値と品数は非負32ビット。

~~~cpp
#include "daily/algorithm/GlobalBagSubstitutions.hpp"
#include <cassert>
#include <vector>
int main() {
    using namespace eez::daily;
    std::vector<std::uint32_t>a{2,2,3}; GlobalBagSubstitutions b(a); assert(b.replace_all(2,3)==9 && b.count(3)==3);
}
~~~

## 正当性と計算量

置換時は $x$ の個数を $y$ の個数に移すだけでよい。総和から古い値の寄与を引いて新しい寄与を加える。$x=y$ は重複して加算せず何もしない。

種類数 $D$ として初期化 $O(N\log(D+2))$、更新・個数照会 $O(\log(D+2))$、総和 $O(1)$、空間 $O(D)$。
