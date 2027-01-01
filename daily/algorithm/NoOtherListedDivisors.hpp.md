---
data:
  _extendedDependsOn: []
  _extendedRequiredBy:
  - icon: ':warning:'
    path: tests/multiset_expansion_13.cpp
    title: tests/multiset_expansion_13.cpp
  - icon: ':warning:'
    path: tests/multiset_expansion_13_samples.cpp
    title: tests/multiset_expansion_13_samples.cpp
  _extendedVerifiedWith: []
  _isVerificationFailed: false
  _pathExtension: hpp
  _verificationStatusIcon: ':warning:'
  attributes:
    links:
    - https://28q.github.io/eezCPLibrary/daily/algorithm/NoOtherListedDivisors.hpp.html
    - https://github.com/28q/eezCPLibrary/blob/main/daily/algorithm/NoOtherListedDivisors.hpp
  bundledCode: "#line 2 \"daily/algorithm/NoOtherListedDivisors.hpp\"\n// https://28q.github.io/eezCPLibrary/daily/algorithm/NoOtherListedDivisors.hpp.html\n\
    #include <algorithm>\n#include <cstddef>\n#include <cstdint>\n#include <span>\n\
    #include <stdexcept>\n#include <vector>\n\nnamespace eez::daily {\ninline std::vector<std::size_t>\
    \ no_other_listed_divisors(std::span<const std::uint32_t> a){\n    std::uint32_t\
    \ v=0;for(auto x:a){if(!x||x>1000000)throw std::invalid_argument(\"values 1..1000000\"\
    );v=std::max(v,x);}\n    std::vector<unsigned char> f(v+1),bad(v+1);for(auto x:a)if(f[x]<2)++f[x];\n\
    \    for(std::uint32_t d=1;d<=v;++d)if(f[d]&&!bad[d])for(auto j=d+d;j<=v;j+=d)bad[j]=1;\n\
    \    std::vector<std::size_t> out;for(std::size_t i=0;i<a.size();++i)if(!bad[a[i]]&&f[a[i]]==1)out.push_back(i);return\
    \ out;\n}\n} // namespace eez::daily\n"
  code: "#pragma once // https://github.com/28q/eezCPLibrary/blob/main/daily/algorithm/NoOtherListedDivisors.hpp\n\
    // https://28q.github.io/eezCPLibrary/daily/algorithm/NoOtherListedDivisors.hpp.html\n\
    #include <algorithm>\n#include <cstddef>\n#include <cstdint>\n#include <span>\n\
    #include <stdexcept>\n#include <vector>\n\nnamespace eez::daily {\ninline std::vector<std::size_t>\
    \ no_other_listed_divisors(std::span<const std::uint32_t> a){\n    std::uint32_t\
    \ v=0;for(auto x:a){if(!x||x>1000000)throw std::invalid_argument(\"values 1..1000000\"\
    );v=std::max(v,x);}\n    std::vector<unsigned char> f(v+1),bad(v+1);for(auto x:a)if(f[x]<2)++f[x];\n\
    \    for(std::uint32_t d=1;d<=v;++d)if(f[d]&&!bad[d])for(auto j=d+d;j<=v;j+=d)bad[j]=1;\n\
    \    std::vector<std::size_t> out;for(std::size_t i=0;i<a.size();++i)if(!bad[a[i]]&&f[a[i]]==1)out.push_back(i);return\
    \ out;\n}\n} // namespace eez::daily\n"
  dependsOn: []
  isVerificationFile: false
  path: daily/algorithm/NoOtherListedDivisors.hpp
  requiredBy:
  - tests/multiset_expansion_13_samples.cpp
  - tests/multiset_expansion_13.cpp
  timestamp: '2026-12-27 17:15:56+09:00'
  verificationStatus: LIBRARY_NO_TESTS
  verifiedWith: []
documentation_of: daily/algorithm/NoOtherListedDivisors.hpp
layout: document
title: "\u4ED6\u306E\u3069\u306E\u5165\u529B\u5024\u3067\u3082\u5272\u308A\u5207\u308C\
  \u306A\u3044\u54C1\u306E\u6DFB\u5B57\u3092\u5217\u6319\u3059\u308B"
---

正整数列が与えられる。ある添字の値が、別の添字の値の倍数ならその品を除く。同じ値が二回あれば両方を除く。 除かれなかった元の添字を昇順に返す。

## API

`no_other_listed_divisors(a)`。値は1以上100万以下。要素数は `size_t`、空入力は空。

~~~cpp
#include "daily/algorithm/NoOtherListedDivisors.hpp"
#include <cassert>
#include <vector>
int main() {
    using namespace eez::daily;
    std::vector<std::uint32_t> a{2,3,4,3,7}; assert((no_other_listed_divisors(a)==std::vector<std::size_t>{0,4}));
}
~~~

## 正当性と計算量

値別の出現数を0・1・複数に分類する。各出現値 $d$ に対して $2d,3d,\ldots$ を印付けすれば、異なる他値が割り切る値をちょうど除外できる。残りについて出現数が1かを確認する。

最大値 $V$ に対して時間 $O(N+V\log(V+2))$、空間 $O(N+V)$。
