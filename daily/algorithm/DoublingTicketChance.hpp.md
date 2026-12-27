---
data:
  _extendedDependsOn: []
  _extendedRequiredBy:
  - icon: ':warning:'
    path: tests/multiset_expansion_15.cpp
    title: tests/multiset_expansion_15.cpp
  - icon: ':warning:'
    path: tests/multiset_expansion_15_samples.cpp
    title: tests/multiset_expansion_15_samples.cpp
  _extendedVerifiedWith: []
  _isVerificationFailed: false
  _pathExtension: hpp
  _verificationStatusIcon: ':warning:'
  attributes:
    links:
    - https://28q.github.io/eezCPLibrary/daily/algorithm/DoublingTicketChance.hpp.html
    - https://github.com/28q/eezCPLibrary/blob/main/daily/algorithm/DoublingTicketChance.hpp
  bundledCode: "#line 2 \"daily/algorithm/DoublingTicketChance.hpp\"\n// https://28q.github.io/eezCPLibrary/daily/algorithm/DoublingTicketChance.hpp.html\n\
    #include <algorithm>\n#include <cstdint>\n#include <stdexcept>\n#include <vector>\n\
    \nnamespace eez::daily {\nstruct DoublingTicketChance{long double probability=0;std::vector<std::uint64_t>\
    \ starts;};\ninline DoublingTicketChance doubling_ticket_chance(std::uint64_t\
    \ n,std::uint64_t target){\n    if(!n)throw std::invalid_argument(\"positive initial\
    \ range\");\n    DoublingTicketChance a;std::uint64_t prev=0,k=std::max<std::uint64_t>(1,target);long\
    \ double prob=1;\n    for(;;){auto covered=k>n?0:n-k+1;auto more=covered-prev;a.starts.push_back(more);a.probability+=prob*(static_cast<long\
    \ double>(more)/n);if(k==1)break;prev=covered;k=k/2+k%2;prob/=2;}return a;\n}\n\
    } // namespace eez::daily\n"
  code: "#pragma once // https://github.com/28q/eezCPLibrary/blob/main/daily/algorithm/DoublingTicketChance.hpp\n\
    // https://28q.github.io/eezCPLibrary/daily/algorithm/DoublingTicketChance.hpp.html\n\
    #include <algorithm>\n#include <cstdint>\n#include <stdexcept>\n#include <vector>\n\
    \nnamespace eez::daily {\nstruct DoublingTicketChance{long double probability=0;std::vector<std::uint64_t>\
    \ starts;};\ninline DoublingTicketChance doubling_ticket_chance(std::uint64_t\
    \ n,std::uint64_t target){\n    if(!n)throw std::invalid_argument(\"positive initial\
    \ range\");\n    DoublingTicketChance a;std::uint64_t prev=0,k=std::max<std::uint64_t>(1,target);long\
    \ double prob=1;\n    for(;;){auto covered=k>n?0:n-k+1;auto more=covered-prev;a.starts.push_back(more);a.probability+=prob*(static_cast<long\
    \ double>(more)/n);if(k==1)break;prev=covered;k=k/2+k%2;prob/=2;}return a;\n}\n\
    } // namespace eez::daily\n"
  dependsOn: []
  isVerificationFile: false
  path: daily/algorithm/DoublingTicketChance.hpp
  requiredBy:
  - tests/multiset_expansion_15_samples.cpp
  - tests/multiset_expansion_15.cpp
  timestamp: '2026-12-27 17:15:56+09:00'
  verificationStatus: LIBRARY_NO_TESTS
  verifiedWith: []
documentation_of: daily/algorithm/DoublingTicketChance.hpp
layout: document
title: "\u4E00\u69D8\u306A\u521D\u671F\u5F97\u70B9\u304B\u3089\u5931\u6557\u305B\u305A\
  \u500D\u3005\u306B\u8CED\u3051\u3066\u95BE\u5024\u3078\u5C4A\u304F\u78BA\u7387\u3092\
  \u6C42\u3081\u308B"
---

初期得点は1から $N$ で一様。未達の間、公平なコインを投げ、表なら得点が倍、裏なら即失敗。目標 $T$ 以上なら終了。 成功確率と、必要な表の回数ごとの初期得点数を返す。

## API

`doubling_ticket_chance(n,target)`。$N$ は正の64ビット、目標は非負64ビット。`starts[k]` がちょうど $k$ 回の表を必要とする初期値数。

~~~cpp
#include "daily/algorithm/DoublingTicketChance.hpp"
#include <cassert>
#include <vector>
int main() {
    using namespace eez::daily;
    auto v=doubling_ticket_chance(2,4); assert(v.probability==0.375L && v.starts[2]==1);
}
~~~

## 正当性と計算量

表が高々 $k$ 回でよい最低の初期値は $\lceil T/2^k\rceil$。この境界を切り上げ半分に更新すると、$[1,N]$ 内で新たに増えた個数がちょうど $k$ 回の層になる。各層の人数に $2^{-k}$ を掛け $N$ で割る。

時間・返値空間ともに $O(\log(T+2))$。
