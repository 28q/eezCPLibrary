---
data:
  _extendedDependsOn: []
  _extendedRequiredBy:
  - icon: ':warning:'
    path: tests/multiset_expansion_01.cpp
    title: tests/multiset_expansion_01.cpp
  _extendedVerifiedWith: []
  _isVerificationFailed: false
  _pathExtension: hpp
  _verificationStatusIcon: ':warning:'
  attributes:
    links:
    - https://28q.github.io/eezCPLibrary/daily/algorithm/DescendingLedgerPairing.hpp.html
    - https://github.com/28q/eezCPLibrary/blob/main/daily/algorithm/DescendingLedgerPairing.hpp
  bundledCode: "#line 2 \"daily/algorithm/DescendingLedgerPairing.hpp\"\n// https://28q.github.io/eezCPLibrary/daily/algorithm/DescendingLedgerPairing.hpp.html\n\
    #include <algorithm>\n#include <cstdint>\n#include <iterator>\n#include <optional>\n\
    #include <set>\n#include <span>\n#include <stdexcept>\n#include <utility>\n#include\
    \ <vector>\n\nnamespace eez::daily {\ninline std::optional<std::vector<std::pair<std::uint32_t,std::uint32_t>>>\
    \ descending_ledger_pairs(std::span<const std::uint32_t> values){\n    using U=std::uint32_t;\n\
    \    using Plan=std::vector<std::pair<U,U>>;\n    if(std::find(values.begin(),values.end(),0)!=values.end())\
    \ throw std::invalid_argument(\"positive stones required\");\n    if(values.size()%2)\
    \ return std::nullopt;\n    if(values.empty()) return Plan{};\n    std::vector<U>\
    \ a(values.begin(),values.end()); std::sort(a.begin(),a.end());\n    for(std::size_t\
    \ i=0;i+1<a.size();++i){\n        if(i && a[i]==a[i-1]) continue;\n        std::multiset<U>\
    \ bag(a.begin(),a.end()-1); bag.erase(bag.find(a[i]));\n        Plan pairs{std::pair{a.back(),a[i]}};\
    \ U target=a.back();\n        while(!bag.empty()){\n            auto end=std::prev(bag.end());\
    \ U h=*end; bag.erase(end);\n            if(h>=target) break;\n            auto\
    \ it=bag.find(target-h);\n            if(it==bag.end()) break;\n            pairs.emplace_back(h,*it);\
    \ bag.erase(it); target=h;\n        }\n        if(pairs.size()==a.size()/2) return\
    \ pairs;\n    }\n    return std::nullopt;\n}\n} // namespace eez::daily\n"
  code: "#pragma once // https://github.com/28q/eezCPLibrary/blob/main/daily/algorithm/DescendingLedgerPairing.hpp\n\
    // https://28q.github.io/eezCPLibrary/daily/algorithm/DescendingLedgerPairing.hpp.html\n\
    #include <algorithm>\n#include <cstdint>\n#include <iterator>\n#include <optional>\n\
    #include <set>\n#include <span>\n#include <stdexcept>\n#include <utility>\n#include\
    \ <vector>\n\nnamespace eez::daily {\ninline std::optional<std::vector<std::pair<std::uint32_t,std::uint32_t>>>\
    \ descending_ledger_pairs(std::span<const std::uint32_t> values){\n    using U=std::uint32_t;\n\
    \    using Plan=std::vector<std::pair<U,U>>;\n    if(std::find(values.begin(),values.end(),0)!=values.end())\
    \ throw std::invalid_argument(\"positive stones required\");\n    if(values.size()%2)\
    \ return std::nullopt;\n    if(values.empty()) return Plan{};\n    std::vector<U>\
    \ a(values.begin(),values.end()); std::sort(a.begin(),a.end());\n    for(std::size_t\
    \ i=0;i+1<a.size();++i){\n        if(i && a[i]==a[i-1]) continue;\n        std::multiset<U>\
    \ bag(a.begin(),a.end()-1); bag.erase(bag.find(a[i]));\n        Plan pairs{std::pair{a.back(),a[i]}};\
    \ U target=a.back();\n        while(!bag.empty()){\n            auto end=std::prev(bag.end());\
    \ U h=*end; bag.erase(end);\n            if(h>=target) break;\n            auto\
    \ it=bag.find(target-h);\n            if(it==bag.end()) break;\n            pairs.emplace_back(h,*it);\
    \ bag.erase(it); target=h;\n        }\n        if(pairs.size()==a.size()/2) return\
    \ pairs;\n    }\n    return std::nullopt;\n}\n} // namespace eez::daily\n"
  dependsOn: []
  isVerificationFile: false
  path: daily/algorithm/DescendingLedgerPairing.hpp
  requiredBy:
  - tests/multiset_expansion_01.cpp
  timestamp: '2026-12-27 02:01:43+09:00'
  verificationStatus: LIBRARY_NO_TESTS
  verifiedWith: []
documentation_of: daily/algorithm/DescendingLedgerPairing.hpp
layout: document
title: "\u53D6\u308A\u9664\u3044\u305F\u30DA\u30A2\u306E\u5927\u304D\u3044\u5024\u3092\
  \u6B21\u306E\u76EE\u6A19\u548C\u306B\u3059\u308B"
---

正の整数の袋を二個ずつ消す。最初の目標和は自由。以後は直前に消した二個の大きい方を次のペアの和とする。 空にできるか判定し、可能なら実際の消去列を返す。

## API

`descending_ledger_pairs(values)` は消去順の重さの組か `nullopt`。空入力は空の成功列、奇数個は不可能。0 は `invalid_argument`。

~~~cpp
#include "daily/algorithm/DescendingLedgerPairing.hpp"
#include <cassert>
#include <vector>
int main() {
    using namespace eez::daily;
    std::vector<std::uint32_t> a{1,1,2,3};
    auto p=descending_ledger_pairs(a);
    assert(p && p->size()==2);
}
~~~

## 正当性と計算量

正の値を二個消すと次の目標和は必ず小さくなる。残る最大値を今消さずに後回しにすると、次の目標和はその最大値以下となり、後から正の相棒を選べない。よって毎回最大値が必要。初手の相棒だけ全て試し、次からは残る最大値と現目標和で相棒が一意に決まる。

入力個数 $N$ に対して時間 $O(N^2\log N)$、追加空間 $O(N)$。
