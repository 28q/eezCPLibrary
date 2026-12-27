---
data:
  _extendedDependsOn: []
  _extendedRequiredBy:
  - icon: ':warning:'
    path: tests/multiset_expansion_16.cpp
    title: tests/multiset_expansion_16.cpp
  - icon: ':warning:'
    path: tests/multiset_expansion_16_samples.cpp
    title: tests/multiset_expansion_16_samples.cpp
  _extendedVerifiedWith: []
  _isVerificationFailed: false
  _pathExtension: hpp
  _verificationStatusIcon: ':warning:'
  attributes:
    links:
    - https://28q.github.io/eezCPLibrary/daily/algorithm/FourDayPailExchanges.hpp.html
    - https://github.com/28q/eezCPLibrary/blob/main/daily/algorithm/FourDayPailExchanges.hpp
  bundledCode: "#line 2 \"daily/algorithm/FourDayPailExchanges.hpp\"\n// https://28q.github.io/eezCPLibrary/daily/algorithm/FourDayPailExchanges.hpp.html\n\
    #include <algorithm>\n#include <bit>\n#include <cstdint>\n#include <span>\n#include\
    \ <stdexcept>\n#include <vector>\n\nnamespace eez::daily {\ninline std::vector<std::int64_t>\
    \ four_day_pail_exchanges(std::span<const std::uint32_t> a,std::span<const std::uint32_t>b){\n\
    \    if(a.size()>30||b.size()>30||a.size()+b.size()>30)throw std::length_error(\"\
    at most thirty buckets\");\n    std::vector<std::uint32_t>w(a.begin(),a.end());w.insert(w.end(),b.begin(),b.end());unsigned\
    \ all=(1u<<w.size())-1;std::vector<std::int64_t> out;\n    auto visit=[&](auto&&self,unsigned\
    \ step,unsigned loc,std::int64_t val)->void{if(step==4){out.push_back(val);return;}for(auto\
    \ bits=step%2?all^loc:loc;bits;bits&=bits-1){auto j=std::countr_zero(bits);self(self,step+1,loc^(1u<<j),val+(step%2?std::int64_t(w[j]):-std::int64_t(w[j])));}};\n\
    \    visit(visit,0,(1u<<a.size())-1,0);std::sort(out.begin(),out.end());out.erase(std::unique(out.begin(),out.end()),out.end());return\
    \ out;\n}\n} // namespace eez::daily\n"
  code: "#pragma once // https://github.com/28q/eezCPLibrary/blob/main/daily/algorithm/FourDayPailExchanges.hpp\n\
    // https://28q.github.io/eezCPLibrary/daily/algorithm/FourDayPailExchanges.hpp.html\n\
    #include <algorithm>\n#include <bit>\n#include <cstdint>\n#include <span>\n#include\
    \ <stdexcept>\n#include <vector>\n\nnamespace eez::daily {\ninline std::vector<std::int64_t>\
    \ four_day_pail_exchanges(std::span<const std::uint32_t> a,std::span<const std::uint32_t>b){\n\
    \    if(a.size()>30||b.size()>30||a.size()+b.size()>30)throw std::length_error(\"\
    at most thirty buckets\");\n    std::vector<std::uint32_t>w(a.begin(),a.end());w.insert(w.end(),b.begin(),b.end());unsigned\
    \ all=(1u<<w.size())-1;std::vector<std::int64_t> out;\n    auto visit=[&](auto&&self,unsigned\
    \ step,unsigned loc,std::int64_t val)->void{if(step==4){out.push_back(val);return;}for(auto\
    \ bits=step%2?all^loc:loc;bits;bits&=bits-1){auto j=std::countr_zero(bits);self(self,step+1,loc^(1u<<j),val+(step%2?std::int64_t(w[j]):-std::int64_t(w[j])));}};\n\
    \    visit(visit,0,(1u<<a.size())-1,0);std::sort(out.begin(),out.end());out.erase(std::unique(out.begin(),out.end()),out.end());return\
    \ out;\n}\n} // namespace eez::daily\n"
  dependsOn: []
  isVerificationFile: false
  path: daily/algorithm/FourDayPailExchanges.hpp
  requiredBy:
  - tests/multiset_expansion_16_samples.cpp
  - tests/multiset_expansion_16.cpp
  timestamp: '2026-12-27 17:15:56+09:00'
  verificationStatus: LIBRARY_NO_TESTS
  verifiedWith: []
documentation_of: daily/algorithm/FourDayPailExchanges.hpp
layout: document
title: "\u4E8C\u3064\u306E\u5009\u5EAB\u9593\u3067\u5BB9\u5668\u3054\u3068\u4EA4\u4E92\
  \u306B\u56DB\u56DE\u904B\u3073\u3001\u6700\u521D\u306E\u5009\u5EAB\u306E\u6B63\u5473\
  \u5909\u5316\u3092\u5217\u6319\u3059\u308B"
---

各倉庫に容量が既知の容器がある。初日は第一から第二、二日目は逆向き、以降も交互に、出発側の容器一個を満たして運び、中身を移し容器も到着側に残す。各倉庫の液は十分にある。 四日後に第一倉庫で生じうる正味液量変化を、重複なし昇順で返す。

## API

`four_day_pail_exchanges(first,second)`。非負32ビット容量、全容器30個以下。運べる容器がない日はその経路を採らない。

~~~cpp
#include "daily/algorithm/FourDayPailExchanges.hpp"
#include <cassert>
#include <vector>
int main() {
    using namespace eez::daily;
    std::vector<std::uint32_t>a{1},b{5}; auto z=four_day_pail_exchanges(a,b); assert((z==std::vector<std::int64_t>{0,4}));
}
~~~

## 正当性と計算量

容器に固有番号を振り、その日の第一倉庫内の番号集合だけを保持する。持ち出すたび所属を反転し、第一倉庫の液量に符号付き容量を足す。四回の全手順を列挙して変化量を整列・重複除去すればよい。

全容器数 $N$、四手列数 $L$ に対して時間 $O(N^4+L\log(L+2))$、空間 $O(N+L)$。
