---
data:
  _extendedDependsOn: []
  _extendedRequiredBy:
  - icon: ':warning:'
    path: tests/multiset_expansion_07.cpp
    title: tests/multiset_expansion_07.cpp
  - icon: ':warning:'
    path: tests/multiset_expansion_07_samples.cpp
    title: tests/multiset_expansion_07_samples.cpp
  _extendedVerifiedWith: []
  _isVerificationFailed: false
  _pathExtension: hpp
  _verificationStatusIcon: ':warning:'
  attributes:
    links:
    - https://28q.github.io/eezCPLibrary/daily/algorithm/DecimalGrowthPopulation.hpp.html
    - https://github.com/28q/eezCPLibrary/blob/main/daily/algorithm/DecimalGrowthPopulation.hpp
  bundledCode: "#line 2 \"daily/algorithm/DecimalGrowthPopulation.hpp\"\n// https://28q.github.io/eezCPLibrary/daily/algorithm/DecimalGrowthPopulation.hpp.html\n\
    #include <cstddef>\n#include <cstdint>\n#include <span>\n#include <stdexcept>\n\
    #include <vector>\n\nnamespace eez::daily {\nclass DecimalGrowthPopulation{\n\
    \    std::vector<std::uint32_t> f_;std::uint32_t mod_;\npublic:\n    explicit\
    \ DecimalGrowthPopulation(std::size_t max_steps,std::uint32_t mod=1000000007):mod_(mod){\n\
    \        if(!mod)throw std::invalid_argument(\"positive modulus\");\n        if(max_steps>f_.max_size()-10)throw\
    \ std::length_error(\"growth table\");\n        f_.assign(max_steps+10,1%mod);for(std::size_t\
    \ t=10;t<f_.size();++t)f_[t]=std::uint32_t((std::uint64_t(f_[t-9])+f_[t-10])%mod);\n\
    \    }\n    std::uint32_t total(std::span<const std::uint8_t> digits,std::size_t\
    \ steps)const{\n        if(steps>f_.size()-10)throw std::out_of_range(\"generation\"\
    );\n        std::uint64_t count=0;for(auto d:digits){if(d>9)throw std::invalid_argument(\"\
    decimal digit\");count=(count+f_[steps+d])%mod_;}return std::uint32_t(count);\n\
    \    }\n};\n} // namespace eez::daily\n"
  code: "#pragma once // https://github.com/28q/eezCPLibrary/blob/main/daily/algorithm/DecimalGrowthPopulation.hpp\n\
    // https://28q.github.io/eezCPLibrary/daily/algorithm/DecimalGrowthPopulation.hpp.html\n\
    #include <cstddef>\n#include <cstdint>\n#include <span>\n#include <stdexcept>\n\
    #include <vector>\n\nnamespace eez::daily {\nclass DecimalGrowthPopulation{\n\
    \    std::vector<std::uint32_t> f_;std::uint32_t mod_;\npublic:\n    explicit\
    \ DecimalGrowthPopulation(std::size_t max_steps,std::uint32_t mod=1000000007):mod_(mod){\n\
    \        if(!mod)throw std::invalid_argument(\"positive modulus\");\n        if(max_steps>f_.max_size()-10)throw\
    \ std::length_error(\"growth table\");\n        f_.assign(max_steps+10,1%mod);for(std::size_t\
    \ t=10;t<f_.size();++t)f_[t]=std::uint32_t((std::uint64_t(f_[t-9])+f_[t-10])%mod);\n\
    \    }\n    std::uint32_t total(std::span<const std::uint8_t> digits,std::size_t\
    \ steps)const{\n        if(steps>f_.size()-10)throw std::out_of_range(\"generation\"\
    );\n        std::uint64_t count=0;for(auto d:digits){if(d>9)throw std::invalid_argument(\"\
    decimal digit\");count=(count+f_[steps+d])%mod_;}return std::uint32_t(count);\n\
    \    }\n};\n} // namespace eez::daily\n"
  dependsOn: []
  isVerificationFile: false
  path: daily/algorithm/DecimalGrowthPopulation.hpp
  requiredBy:
  - tests/multiset_expansion_07_samples.cpp
  - tests/multiset_expansion_07.cpp
  timestamp: '2026-12-27 02:49:47+09:00'
  verificationStatus: LIBRARY_NO_TESTS
  verifiedWith: []
documentation_of: daily/algorithm/DecimalGrowthPopulation.hpp
layout: document
title: "\u5341\u9032\u6570\u5B57\u3092\u4E00\u6589\u306B\u80B2\u3066\u5206\u88C2\u5F8C\
  \u306E\u500B\u6570\u3092\u6C42\u3081\u308B"
---

各世代に全ての数字粒を同時に 1 増やす。0～8 は次の数字一粒へ、9 は 1 と 0 の二粒になる。粒の並びは考えない。 与えられた世代数後の総粒数を剰余で求める。

## API

`DecimalGrowthPopulation table(max_steps,mod=1000000007)`。 `table.total(digits,steps)` は指定世代後の合計。各粒は0..9。前計算範囲外は例外。入力粒数 $N$ とは別に世代数上限 $S$ を決める。

~~~cpp
#include "daily/algorithm/DecimalGrowthPopulation.hpp"
#include <cassert>
#include <vector>
int main() {
    using namespace eez::daily;
    DecimalGrowthPopulation table(10); std::vector<std::uint8_t> a{1,9,1,2}; assert(table.total(a,1)==5);
}
~~~

## 正当性と計算量

0 から $t$ 世代後の粒数を $f(t)$ とすると $t<10$ では 1。10世代で 0 と 1 に分かれ、1 は 0 より一世代進んでいるので、その後は $f(t)=f(t-10)+f(t-9)$。数字 $d$ の初期粒から $s$ 世代後は $f(s+d)$。各粒は相互作用しないため独立に加算する。

前計算時間・空間 $O(S+1)$、一照会 $O(N)$。
