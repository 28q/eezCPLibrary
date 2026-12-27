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
    - https://28q.github.io/eezCPLibrary/daily/algorithm/PublicLowerCardExchange.hpp.html
    - https://github.com/28q/eezCPLibrary/blob/main/daily/algorithm/PublicLowerCardExchange.hpp
  bundledCode: "#line 2 \"daily/algorithm/PublicLowerCardExchange.hpp\"\n// https://28q.github.io/eezCPLibrary/daily/algorithm/PublicLowerCardExchange.hpp.html\n\
    #include <bit>\n#include <span>\n#include <stdexcept>\n#include <vector>\n\nnamespace\
    \ eez::daily {\ninline bool public_lower_card_exchange(std::span<const int> first,std::span<const\
    \ int> second,std::span<const int> table){\n    if(first.size()>12||second.size()>12||table.size()>12||first.size()+second.size()+table.size()>12)throw\
    \ std::length_error(\"at most twelve cards\");\n    std::vector<int>a(first.begin(),first.end());a.insert(a.end(),second.begin(),second.end());a.insert(a.end(),table.begin(),table.end());\n\
    \    unsigned n=unsigned(a.size()),all=(1u<<n)-1;std::vector<unsigned>enc(all+1);unsigned\
    \ cells=1;for(unsigned i=0;i<n;++i){unsigned b=1u<<i;for(unsigned s=0;s<b;++s)enc[b+s]=cells+enc[s];cells*=3;}\n\
    \    std::vector<signed char> memo(cells,-1);\n    auto visit=[&](auto&& self,unsigned\
    \ me,unsigned them)->bool{auto& ans=memo[enc[me]+2*enc[them]];if(ans>=0)return\
    \ ans!=0;\n        for(auto bits=me;bits;bits&=bits-1){auto i=std::countr_zero(bits);auto\
    \ rest=me^(1u<<i);if(!self(self,them,rest)){ans=1;return true;}\n            for(auto\
    \ board=all^(me|them);board;board&=board-1){auto j=std::countr_zero(board);if(a[j]<a[i]&&!self(self,them,rest|(1u<<j))){ans=1;return\
    \ true;}}}\n        ans=0;return false;};\n    return visit(visit,(1u<<first.size())-1,((1u<<second.size())-1)<<first.size());\n\
    }\n} // namespace eez::daily\n"
  code: "#pragma once // https://github.com/28q/eezCPLibrary/blob/main/daily/algorithm/PublicLowerCardExchange.hpp\n\
    // https://28q.github.io/eezCPLibrary/daily/algorithm/PublicLowerCardExchange.hpp.html\n\
    #include <bit>\n#include <span>\n#include <stdexcept>\n#include <vector>\n\nnamespace\
    \ eez::daily {\ninline bool public_lower_card_exchange(std::span<const int> first,std::span<const\
    \ int> second,std::span<const int> table){\n    if(first.size()>12||second.size()>12||table.size()>12||first.size()+second.size()+table.size()>12)throw\
    \ std::length_error(\"at most twelve cards\");\n    std::vector<int>a(first.begin(),first.end());a.insert(a.end(),second.begin(),second.end());a.insert(a.end(),table.begin(),table.end());\n\
    \    unsigned n=unsigned(a.size()),all=(1u<<n)-1;std::vector<unsigned>enc(all+1);unsigned\
    \ cells=1;for(unsigned i=0;i<n;++i){unsigned b=1u<<i;for(unsigned s=0;s<b;++s)enc[b+s]=cells+enc[s];cells*=3;}\n\
    \    std::vector<signed char> memo(cells,-1);\n    auto visit=[&](auto&& self,unsigned\
    \ me,unsigned them)->bool{auto& ans=memo[enc[me]+2*enc[them]];if(ans>=0)return\
    \ ans!=0;\n        for(auto bits=me;bits;bits&=bits-1){auto i=std::countr_zero(bits);auto\
    \ rest=me^(1u<<i);if(!self(self,them,rest)){ans=1;return true;}\n            for(auto\
    \ board=all^(me|them);board;board&=board-1){auto j=std::countr_zero(board);if(a[j]<a[i]&&!self(self,them,rest|(1u<<j))){ans=1;return\
    \ true;}}}\n        ans=0;return false;};\n    return visit(visit,(1u<<first.size())-1,((1u<<second.size())-1)<<first.size());\n\
    }\n} // namespace eez::daily\n"
  dependsOn: []
  isVerificationFile: false
  path: daily/algorithm/PublicLowerCardExchange.hpp
  requiredBy:
  - tests/multiset_expansion_13.cpp
  - tests/multiset_expansion_13_samples.cpp
  timestamp: '2026-12-27 17:15:56+09:00'
  verificationStatus: LIBRARY_NO_TESTS
  verifiedWith: []
documentation_of: daily/algorithm/PublicLowerCardExchange.hpp
layout: document
title: "\u5C0F\u3055\u3044\u5834\u672D\u3092\u4EFB\u610F\u306B\u62FE\u3048\u308B\u6368\
  \u3066\u672D\u30B2\u30FC\u30E0\u306E\u52DD\u8005\u3092\u5224\u5B9A\u3059\u308B"
---

二人の手札と共通の場札はすべて公開されている。手番では手札を一枚場に捨て、もともと場にあったそれより小さい札を任意で一枚取る。 空の手札で手番を迎えた方が負けるとき、先手が必勝かを返す。

## API

`public_lower_card_exchange(first,second,table)` は合計12枚まで。値が同じ札も別の枚として扱う。

~~~cpp
#include "daily/algorithm/PublicLowerCardExchange.hpp"
#include <cassert>
#include <vector>
int main() {
    using namespace eez::daily;
    std::vector<int> a{2},b{1},c{1}; assert(public_lower_card_exchange(a,b,c));
}
~~~

## 正当性と計算量

現在の両手札のビット集合を状態とする。どちらの手にもない札が場札なので、各合法手後に役割を入れ替えた状態が一つでも負けなら勝ち。場札を拾えば両手の札の順位和が厳密に減り、拾わなければ札の総数が減るので閉路はない。

枚数 $N$ に対し3通りの所属をメモし、時間 $O(N^2 3^N)$（配列アクセス）、空間 $O(3^N+2^N)$。
