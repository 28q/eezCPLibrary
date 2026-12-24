---
data:
  _extendedDependsOn: []
  _extendedRequiredBy:
  - icon: ':warning:'
    path: tests/sequence_transforms/range_07.cpp
    title: tests/sequence_transforms/range_07.cpp
  _extendedVerifiedWith: []
  _isVerificationFailed: false
  _pathExtension: hpp
  _verificationStatusIcon: ':warning:'
  attributes:
    links:
    - https://28q.github.io/eezCPLibrary/daily/algorithm/IncreasingReplacementPalette.hpp.html
    - https://github.com/28q/eezCPLibrary/blob/main/daily/algorithm/IncreasingReplacementPalette.hpp
  bundledCode: "#line 2 \"daily/algorithm/IncreasingReplacementPalette.hpp\"\n// https://28q.github.io/eezCPLibrary/daily/algorithm/IncreasingReplacementPalette.hpp.html\n\
    #include <algorithm>\n#include <cstddef>\n#include <limits>\n#include <optional>\n\
    #include <span>\n#include <stdexcept>\n#include <vector>\n\nnamespace eez::daily\
    \ {\nstruct IncreasingPalettePlan{int moves;std::vector<int> result;};\n// Replace\
    \ individual elements with values from a common reusable bank.\ninline std::optional<IncreasingPalettePlan>\
    \ increasing_replacement_palette(\n        std::span<const int> p,std::span<const\
    \ int> bank,std::size_t budget=8'000'000){\n    if(p.empty())return IncreasingPalettePlan{0,{}};\n\
    \    if(p.size()>=std::size_t(std::numeric_limits<int>::max()))throw std::length_error(\"\
    sequence too long\");\n    std::vector<int> vals(p.begin(),p.end());vals.insert(vals.end(),bank.begin(),bank.end());\n\
    \    std::sort(vals.begin(),vals.end());vals.erase(std::unique(vals.begin(),vals.end()),vals.end());\n\
    \    if(vals.size()<p.size())return std::nullopt;\n    if(vals.size()>=std::size_t(std::numeric_limits<int>::max())\
    \ || vals.size()>budget/p.size())\n        throw std::length_error(\"palette DP\
    \ budget\");\n    const int w=int(vals.size()),inf=int(p.size())+1;\n    std::vector<char>\
    \ has(w);for(int x:bank)has[std::lower_bound(vals.begin(),vals.end(),x)-vals.begin()]=1;\n\
    \    std::vector<int> dp(w,inf),next(w),back(p.size()*vals.size());\n    for(std::size_t\
    \ i=0;i<p.size();++i){\n        int best=i?inf:0,who=-1;\n        for(int j=0;j<w;++j){\n\
    \            next[j]=inf;\n            if(best<inf && (vals[j]==p[i] || has[j])){\n\
    \                back[i*w+j]=who;next[j]=best+int(vals[j]!=p[i]);\n          \
    \  }\n            if(dp[j]<best){best=dp[j];who=j;}\n        }dp.swap(next);\n\
    \    }\n    const auto it=std::min_element(dp.begin(),dp.end());if(*it==inf)return\
    \ std::nullopt;\n    IncreasingPalettePlan out{*it,std::vector<int>(p.size())};int\
    \ v=int(it-dp.begin());\n    for(auto i=p.size();i>0;){--i;out.result[i]=vals[v];v=back[i*w+v];}\n\
    \    return out;\n}\n}  // namespace eez::daily\n"
  code: "#pragma once  // eez CP Library: https://github.com/28q/eezCPLibrary/blob/main/daily/algorithm/IncreasingReplacementPalette.hpp\n\
    // https://28q.github.io/eezCPLibrary/daily/algorithm/IncreasingReplacementPalette.hpp.html\n\
    #include <algorithm>\n#include <cstddef>\n#include <limits>\n#include <optional>\n\
    #include <span>\n#include <stdexcept>\n#include <vector>\n\nnamespace eez::daily\
    \ {\nstruct IncreasingPalettePlan{int moves;std::vector<int> result;};\n// Replace\
    \ individual elements with values from a common reusable bank.\ninline std::optional<IncreasingPalettePlan>\
    \ increasing_replacement_palette(\n        std::span<const int> p,std::span<const\
    \ int> bank,std::size_t budget=8'000'000){\n    if(p.empty())return IncreasingPalettePlan{0,{}};\n\
    \    if(p.size()>=std::size_t(std::numeric_limits<int>::max()))throw std::length_error(\"\
    sequence too long\");\n    std::vector<int> vals(p.begin(),p.end());vals.insert(vals.end(),bank.begin(),bank.end());\n\
    \    std::sort(vals.begin(),vals.end());vals.erase(std::unique(vals.begin(),vals.end()),vals.end());\n\
    \    if(vals.size()<p.size())return std::nullopt;\n    if(vals.size()>=std::size_t(std::numeric_limits<int>::max())\
    \ || vals.size()>budget/p.size())\n        throw std::length_error(\"palette DP\
    \ budget\");\n    const int w=int(vals.size()),inf=int(p.size())+1;\n    std::vector<char>\
    \ has(w);for(int x:bank)has[std::lower_bound(vals.begin(),vals.end(),x)-vals.begin()]=1;\n\
    \    std::vector<int> dp(w,inf),next(w),back(p.size()*vals.size());\n    for(std::size_t\
    \ i=0;i<p.size();++i){\n        int best=i?inf:0,who=-1;\n        for(int j=0;j<w;++j){\n\
    \            next[j]=inf;\n            if(best<inf && (vals[j]==p[i] || has[j])){\n\
    \                back[i*w+j]=who;next[j]=best+int(vals[j]!=p[i]);\n          \
    \  }\n            if(dp[j]<best){best=dp[j];who=j;}\n        }dp.swap(next);\n\
    \    }\n    const auto it=std::min_element(dp.begin(),dp.end());if(*it==inf)return\
    \ std::nullopt;\n    IncreasingPalettePlan out{*it,std::vector<int>(p.size())};int\
    \ v=int(it-dp.begin());\n    for(auto i=p.size();i>0;){--i;out.result[i]=vals[v];v=back[i*w+v];}\n\
    \    return out;\n}\n}  // namespace eez::daily\n"
  dependsOn: []
  isVerificationFile: false
  path: daily/algorithm/IncreasingReplacementPalette.hpp
  requiredBy:
  - tests/sequence_transforms/range_07.cpp
  timestamp: '2026-12-25 02:30:54+09:00'
  verificationStatus: LIBRARY_NO_TESTS
  verifiedWith: []
documentation_of: daily/algorithm/IncreasingReplacementPalette.hpp
layout: document
title: "\u5171\u901A\u306E\u7F6E\u63DB\u5019\u88DC\u3067\u72ED\u7FA9\u5897\u52A0\u5217\
  \u3078\u76F4\u3059"
---

整数列 P の各点を何度でも使える共通候補の値に置換し、狭義増加列にする。 最小置換回数と修正済み列。

## API

`eez::daily::increasing_replacement_palette(p,bank,budget)`

元値は候補に無くてもその位置で保持可能。不能は std::nullopt、既定 800 万セル超過は std::length_error。

**計算量：** 和集合の相異値数 $U$、入力全長 $L$ として $O(L\log L+NU)$ 時間、$O(L+NU)$ 空間。

## 使用例

~~~cpp
#include "daily/algorithm/IncreasingReplacementPalette.hpp"
#include <cassert>
#include <vector>
int main() {
    using namespace eez::daily;
    std::vector<int> p{1,5,3,6,7},b{1,3,2,4};
    auto a=increasing_replacement_palette(p,b);
    assert(a && a->moves==1 && a->result[1]==2);
}
~~~

## 成立する理由

元値と候補をまとめて座標圧縮し、直前の値ごとに最少編集回数を持つ。次を値 v にする費用は、元値なら 0、共通候補なら 1。それより小さい直前値の最小費用は順位走査で維持する。前駆の順位をたどって実際の列へ戻す。
