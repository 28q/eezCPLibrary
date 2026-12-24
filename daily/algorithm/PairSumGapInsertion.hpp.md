---
data:
  _extendedDependsOn: []
  _extendedRequiredBy:
  - icon: ':warning:'
    path: tests/sequence_transforms/range_08.cpp
    title: tests/sequence_transforms/range_08.cpp
  _extendedVerifiedWith: []
  _isVerificationFailed: false
  _pathExtension: hpp
  _verificationStatusIcon: ':warning:'
  attributes:
    links:
    - https://28q.github.io/eezCPLibrary/daily/algorithm/PairSumGapInsertion.hpp.html
    - https://github.com/28q/eezCPLibrary/blob/main/daily/algorithm/PairSumGapInsertion.hpp
  bundledCode: "#line 2 \"daily/algorithm/PairSumGapInsertion.hpp\"\n// https://28q.github.io/eezCPLibrary/daily/algorithm/PairSumGapInsertion.hpp.html\n\
    #include <algorithm>\n#include <cstddef>\n#include <cstdint>\n#include <optional>\n\
    #include <iterator>\n#include <span>\n#include <vector>\n\nnamespace eez::daily\
    \ {\nstruct PairSumGapPlan{std::int64_t largest_gap;std::optional<std::int64_t>\
    \ inserted;};\n// Insert at most one d+f in the closed span of a sorted integer\
    \ array.\ninline std::optional<PairSumGapPlan> pair_sum_gap_insertion(\n     \
    \   std::span<const int> p,std::span<const int> d,std::span<const int> f){\n \
    \   if(!std::is_sorted(p.begin(),p.end()))return std::nullopt;\n    std::int64_t\
    \ g=0,second=0,a=0,b=0;\n    for(std::size_t i=1;i<p.size();++i){const auto h=std::int64_t(p[i])-p[i-1];\n\
    \        if(h>g){second=g;g=h;a=p[i-1];b=p[i];}else second=std::max(second,h);}\n\
    \    PairSumGapPlan out{g,std::nullopt};if(g==second)return out;\n    std::vector<int>\
    \ bank(f.begin(),f.end());std::sort(bank.begin(),bank.end());\n    for(int x:d){\n\
    \        const auto goal=a+(b-a)/2-x;auto it=std::lower_bound(bank.begin(),bank.end(),goal);\n\
    \        auto try_it=[&](int y){const auto t=x+std::int64_t(y);if(t<=a || t>=b)return;\n\
    \            const auto z=std::max({second,t-a,b-t});if(z<out.largest_gap){out={z,t};}};\n\
    \        if(it!=bank.end()){try_it(*it);if(it+1!=bank.end())try_it(it[1]);}\n\
    \        if(it!=bank.begin())try_it(*std::prev(it));\n    }return out;\n}\n} \
    \ // namespace eez::daily\n"
  code: "#pragma once  // eez CP Library: https://github.com/28q/eezCPLibrary/blob/main/daily/algorithm/PairSumGapInsertion.hpp\n\
    // https://28q.github.io/eezCPLibrary/daily/algorithm/PairSumGapInsertion.hpp.html\n\
    #include <algorithm>\n#include <cstddef>\n#include <cstdint>\n#include <optional>\n\
    #include <iterator>\n#include <span>\n#include <vector>\n\nnamespace eez::daily\
    \ {\nstruct PairSumGapPlan{std::int64_t largest_gap;std::optional<std::int64_t>\
    \ inserted;};\n// Insert at most one d+f in the closed span of a sorted integer\
    \ array.\ninline std::optional<PairSumGapPlan> pair_sum_gap_insertion(\n     \
    \   std::span<const int> p,std::span<const int> d,std::span<const int> f){\n \
    \   if(!std::is_sorted(p.begin(),p.end()))return std::nullopt;\n    std::int64_t\
    \ g=0,second=0,a=0,b=0;\n    for(std::size_t i=1;i<p.size();++i){const auto h=std::int64_t(p[i])-p[i-1];\n\
    \        if(h>g){second=g;g=h;a=p[i-1];b=p[i];}else second=std::max(second,h);}\n\
    \    PairSumGapPlan out{g,std::nullopt};if(g==second)return out;\n    std::vector<int>\
    \ bank(f.begin(),f.end());std::sort(bank.begin(),bank.end());\n    for(int x:d){\n\
    \        const auto goal=a+(b-a)/2-x;auto it=std::lower_bound(bank.begin(),bank.end(),goal);\n\
    \        auto try_it=[&](int y){const auto t=x+std::int64_t(y);if(t<=a || t>=b)return;\n\
    \            const auto z=std::max({second,t-a,b-t});if(z<out.largest_gap){out={z,t};}};\n\
    \        if(it!=bank.end()){try_it(*it);if(it+1!=bank.end())try_it(it[1]);}\n\
    \        if(it!=bank.begin())try_it(*std::prev(it));\n    }return out;\n}\n} \
    \ // namespace eez::daily\n"
  dependsOn: []
  isVerificationFile: false
  path: daily/algorithm/PairSumGapInsertion.hpp
  requiredBy:
  - tests/sequence_transforms/range_08.cpp
  timestamp: '2026-12-25 02:30:54+09:00'
  verificationStatus: LIBRARY_NO_TESTS
  verifiedWith: []
documentation_of: daily/algorithm/PairSumGapInsertion.hpp
layout: document
title: "\u4E8C\u5019\u88DC\u306E\u548C\u3092\u4E00\u70B9\u633F\u5165\u3057\u3066\u6700\
  \u5927\u9699\u9593\u3092\u7E2E\u3081\u308B"
---

昇順列 P に、候補集合 D,F の各一点を足した値を高々一つ挿入し、隣接差の最大を最小にする。 達成する最大差と、役立つ場合の挿入値。

## API

`eez::daily::pair_sum_gap_insertion(p,d,f)`

P は非減少、候補は int、挿入値は 64 ビット。入れる位置は元の全範囲内。長さ 0,1 または改善不能なら挿入しない。非整列なら std::nullopt。

**計算量：** 集合サイズを $D,F$ として $O(N+(D+F)\log(F+2))$ 時間、$O(F)$ 空間。

## 使用例

~~~cpp
#include "daily/algorithm/PairSumGapInsertion.hpp"
#include <cassert>
#include <vector>
int main() {
    using namespace eez::daily;
    std::vector<int> p{0,10,12},d{2,3},f{3};
    auto a=pair_sum_gap_insertion(p,d,f);
    assert(a && a->largest_gap==5 && a->inserted==5);
}
~~~

## 成立する理由

最大隙間が複数あれば一度の挿入では最大値は変わらない。一つだけなら中点に最も近い候補和を探せば、分割後の長い側を最小にできる。D の各要素ごとに F を二分探索し、中点の近傍だけを検査。得られた長さと元の二番目の隙間の大きい方が答え。
