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
    - https://28q.github.io/eezCPLibrary/daily/algorithm/TargetCreditRoulette.hpp.html
    - https://github.com/28q/eezCPLibrary/blob/main/daily/algorithm/TargetCreditRoulette.hpp
  bundledCode: "#line 2 \"daily/algorithm/TargetCreditRoulette.hpp\"\n// https://28q.github.io/eezCPLibrary/daily/algorithm/TargetCreditRoulette.hpp.html\n\
    #include <algorithm>\n#include <cmath>\n#include <cstddef>\n#include <cstdint>\n\
    #include <limits>\n#include <map>\n#include <optional>\n#include <set>\n#include\
    \ <span>\n#include <stdexcept>\n#include <utility>\n#include <vector>\n\nnamespace\
    \ eez::daily {\nstruct TargetCreditWheel{std::uint32_t price;std::vector<std::uint32_t>\
    \ outcomes;};\nstruct TargetCreditPlan{std::vector<long double> cost;std::vector<std::optional<std::size_t>>\
    \ wheel;};\ninline std::optional<TargetCreditPlan> target_credit_roulette(std::span<const\
    \ TargetCreditWheel> wheels,std::uint32_t target){\n    bool works=false;for(auto\
    \ const&w:wheels){if(!w.price||w.outcomes.empty())throw std::invalid_argument(\"\
    positive price and nonempty outcomes\");for(auto g:w.outcomes)works|=g!=0;}\n\
    \    if(target&&!works)return std::nullopt;\n    if(std::uint64_t(target)+1>std::numeric_limits<std::size_t>::max())throw\
    \ std::length_error(\"target\");\n    auto len=std::size_t(target)+1;TargetCreditPlan\
    \ out{std::vector<long double>(len),std::vector<std::optional<std::size_t>>(len)};\n\
    \    for(std::size_t r=1;r<len;++r){long double best=std::numeric_limits<long\
    \ double>::infinity();\n        for(std::size_t i=0;i<wheels.size();++i){auto\
    \ const&w=wheels[i];auto sum=static_cast<long double>(w.price)*w.outcomes.size();std::size_t\
    \ positive=0;\n            for(auto g:w.outcomes)if(g){++positive;sum+=out.cost[r>g?r-g:0];}\n\
    \            if(positive && sum/positive<best){best=sum/positive;out.wheel[r]=i;}}\n\
    \        out.cost[r]=best;}\n    return out;\n}\n} // namespace eez::daily\n"
  code: "#pragma once // https://github.com/28q/eezCPLibrary/blob/main/daily/algorithm/TargetCreditRoulette.hpp\n\
    // https://28q.github.io/eezCPLibrary/daily/algorithm/TargetCreditRoulette.hpp.html\n\
    #include <algorithm>\n#include <cmath>\n#include <cstddef>\n#include <cstdint>\n\
    #include <limits>\n#include <map>\n#include <optional>\n#include <set>\n#include\
    \ <span>\n#include <stdexcept>\n#include <utility>\n#include <vector>\n\nnamespace\
    \ eez::daily {\nstruct TargetCreditWheel{std::uint32_t price;std::vector<std::uint32_t>\
    \ outcomes;};\nstruct TargetCreditPlan{std::vector<long double> cost;std::vector<std::optional<std::size_t>>\
    \ wheel;};\ninline std::optional<TargetCreditPlan> target_credit_roulette(std::span<const\
    \ TargetCreditWheel> wheels,std::uint32_t target){\n    bool works=false;for(auto\
    \ const&w:wheels){if(!w.price||w.outcomes.empty())throw std::invalid_argument(\"\
    positive price and nonempty outcomes\");for(auto g:w.outcomes)works|=g!=0;}\n\
    \    if(target&&!works)return std::nullopt;\n    if(std::uint64_t(target)+1>std::numeric_limits<std::size_t>::max())throw\
    \ std::length_error(\"target\");\n    auto len=std::size_t(target)+1;TargetCreditPlan\
    \ out{std::vector<long double>(len),std::vector<std::optional<std::size_t>>(len)};\n\
    \    for(std::size_t r=1;r<len;++r){long double best=std::numeric_limits<long\
    \ double>::infinity();\n        for(std::size_t i=0;i<wheels.size();++i){auto\
    \ const&w=wheels[i];auto sum=static_cast<long double>(w.price)*w.outcomes.size();std::size_t\
    \ positive=0;\n            for(auto g:w.outcomes)if(g){++positive;sum+=out.cost[r>g?r-g:0];}\n\
    \            if(positive && sum/positive<best){best=sum/positive;out.wheel[r]=i;}}\n\
    \        out.cost[r]=best;}\n    return out;\n}\n} // namespace eez::daily\n"
  dependsOn: []
  isVerificationFile: false
  path: daily/algorithm/TargetCreditRoulette.hpp
  requiredBy:
  - tests/multiset_expansion_08.cpp
  - tests/multiset_expansion_08_samples.cpp
  timestamp: '2026-12-27 02:49:47+09:00'
  verificationStatus: LIBRARY_NO_TESTS
  verifiedWith: []
documentation_of: daily/algorithm/TargetCreditRoulette.hpp
layout: document
title: "\u5F97\u70B9\u304F\u3058\u3092\u9078\u3073\u3001\u76EE\u6A19\u70B9\u307E\u3067\
  \u306E\u671F\u5F85\u8CBB\u7528\u3092\u6700\u5C0F\u306B\u3059\u308B"
---

各くじには正の購入費と等確率の非負整数の出目列がある。各回、過去の得点を見て購入するくじを選べる。 目標以上を得る最小期待費用と残り点数別の購入先を求める。

## API

`target_credit_roulette(wheels,target)` は残り点数 $0$ から $T$ までの期待値と最適な添字を返す。正目が一つもなく正目標なら `nullopt`。残り0の添字は未設定。期待値は long double の近似。

~~~cpp
#include "daily/algorithm/TargetCreditRoulette.hpp"
#include <cassert>
#include <vector>
int main() {
    using namespace eez::daily;
    std::vector<TargetCreditWheel> w{ {2,{0,2}},{3,{1}} }; auto p=target_credit_roulette(w,2); assert(p && p->cost[2]==4 && p->wheel[2]==0);
}
~~~

## 正当性と計算量

残り $r$ で外れなら状態は同じ。出目数 $p$、外れ数 $z$、費用 $c$ のくじを、正目が出るまで同じ状態で反復する費用は $(pc+\sum_{g>0}E(\max(0,r-g)))/(p-z)$。この値の最小を選ぶ方策がベルマン式を満たす。正目で残量が厳密に減るので小さい順に確定できる。

全出目数 $S$ として時間 $O(TS+S)$、空間 $O(T)$（入力を除く）。
