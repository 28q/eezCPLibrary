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
    - https://28q.github.io/eezCPLibrary/daily/algorithm/LimitedGrowthMultipliers.hpp.html
    - https://github.com/28q/eezCPLibrary/blob/main/daily/algorithm/LimitedGrowthMultipliers.hpp
  bundledCode: "#line 2 \"daily/algorithm/LimitedGrowthMultipliers.hpp\"\n// https://28q.github.io/eezCPLibrary/daily/algorithm/LimitedGrowthMultipliers.hpp.html\n\
    #include <algorithm>\n#include <array>\n#include <cstddef>\n#include <cstdint>\n\
    #include <span>\n#include <vector>\n\nnamespace eez::daily {\ninline std::size_t\
    \ max_three_boost_absorptions(std::uint32_t initial,std::span<const std::uint32_t>\
    \ masses){\n    std::vector<std::uint32_t> a(masses.begin(),masses.end());std::sort(a.begin(),a.end());if(a.empty())return\
    \ 0;\n    using U=std::uint64_t;const U cap=U(a.back())+1;std::size_t best=0;\n\
    \    for(unsigned triple=0;triple<3;++triple){U strength=initial;std::size_t i=0;unsigned\
    \ used=0;\n        while(i<a.size()){if(strength>a[i]){strength=std::min(cap,strength+a[i]/2);++i;}\n\
    \            else if(used<3){strength=std::min(cap,strength*(used==triple?3:2));++used;}else\
    \ break;}\n        best=std::max(best,i);}\n    return best;\n}\n} // namespace\
    \ eez::daily\n"
  code: "#pragma once // https://github.com/28q/eezCPLibrary/blob/main/daily/algorithm/LimitedGrowthMultipliers.hpp\n\
    // https://28q.github.io/eezCPLibrary/daily/algorithm/LimitedGrowthMultipliers.hpp.html\n\
    #include <algorithm>\n#include <array>\n#include <cstddef>\n#include <cstdint>\n\
    #include <span>\n#include <vector>\n\nnamespace eez::daily {\ninline std::size_t\
    \ max_three_boost_absorptions(std::uint32_t initial,std::span<const std::uint32_t>\
    \ masses){\n    std::vector<std::uint32_t> a(masses.begin(),masses.end());std::sort(a.begin(),a.end());if(a.empty())return\
    \ 0;\n    using U=std::uint64_t;const U cap=U(a.back())+1;std::size_t best=0;\n\
    \    for(unsigned triple=0;triple<3;++triple){U strength=initial;std::size_t i=0;unsigned\
    \ used=0;\n        while(i<a.size()){if(strength>a[i]){strength=std::min(cap,strength+a[i]/2);++i;}\n\
    \            else if(used<3){strength=std::min(cap,strength*(used==triple?3:2));++used;}else\
    \ break;}\n        best=std::max(best,i);}\n    return best;\n}\n} // namespace\
    \ eez::daily\n"
  dependsOn: []
  isVerificationFile: false
  path: daily/algorithm/LimitedGrowthMultipliers.hpp
  requiredBy:
  - tests/multiset_expansion_07_samples.cpp
  - tests/multiset_expansion_07.cpp
  timestamp: '2026-12-27 02:49:47+09:00'
  verificationStatus: LIBRARY_NO_TESTS
  verifiedWith: []
documentation_of: daily/algorithm/LimitedGrowthMultipliers.hpp
layout: document
title: "\u73FE\u5728\u5024\u672A\u6E80\u306E\u8981\u7D20\u306E\u5438\u53CE\u3068\u56DE\
  \u6570\u5236\u9650\u4ED8\u304D\u500D\u5897\u306B\u3088\u308B\u6700\u5927\u9078\u629E\
  \u6570"
---

自分より厳密に小さい強さ $x$ の粒は吸収でき、強さが $\lfloor x/2\rfloor$ 増える。途中で強さを 2 倍にする薬を二つ、3 倍にする薬を一つ、それぞれ高々一度使える。 初期の強さから吸収可能な最大個数を求める。

## API

`max_three_boost_absorptions(initial,masses)`。各強さは非負32ビット。薬は使い切る必要がない。

~~~cpp
#include "daily/algorithm/LimitedGrowthMultipliers.hpp"
#include <cassert>
#include <vector>
int main() {
    using namespace eez::daily;
    std::vector<std::uint32_t> a{2,8,60}; assert(max_three_boost_absorptions(2,a)==2);
}
~~~

## 正当性と計算量

小さい粒から先に取れるし、吸収して強さが減ることはない。そのため薬の順序を固定したとき、吸収できる粒があるのに薬を先に使う必要はない。吸収後に倍増すれば新たに増えた強さも倍増する。詰まったときだけ次の薬を使い、3 倍薬を置く三通りを全て比較する。

時間 $O(N\log N)$、追加空間 $O(N)$。
