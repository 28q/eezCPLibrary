---
data:
  _extendedDependsOn: []
  _extendedRequiredBy:
  - icon: ':warning:'
    path: tests/sequence_transforms/range_04.cpp
    title: tests/sequence_transforms/range_04.cpp
  _extendedVerifiedWith: []
  _isVerificationFailed: false
  _pathExtension: hpp
  _verificationStatusIcon: ':warning:'
  attributes:
    links:
    - https://28q.github.io/eezCPLibrary/daily/algorithm/PrefixMinSuffixMaxCollapse.hpp.html
    - https://github.com/28q/eezCPLibrary/blob/main/daily/algorithm/PrefixMinSuffixMaxCollapse.hpp
  bundledCode: "#line 2 \"daily/algorithm/PrefixMinSuffixMaxCollapse.hpp\"\n// https://28q.github.io/eezCPLibrary/daily/algorithm/PrefixMinSuffixMaxCollapse.hpp.html\n\
    #include <algorithm>\n#include <cstddef>\n#include <optional>\n#include <span>\n\
    #include <vector>\n\nnamespace eez::daily {\nstruct EndExtremeCollapse{bool prefix;std::size_t\
    \ length;};\n// Contract a prefix to its minimum OR a suffix to its maximum, reducing\
    \ length.\ninline std::optional<std::vector<EndExtremeCollapse>> prefix_min_suffix_max_collapse(\n\
    \        std::span<const int> p,int target){\n    const auto n=p.size();if(!n)return\
    \ std::nullopt;\n    std::vector<EndExtremeCollapse> a;\n    if(n==1)return p[0]==target?std::optional{a}:std::nullopt;\n\
    \    const auto [mi,ma]=std::minmax_element(p.begin(),p.end());\n    if(*mi==target){a.push_back({true,n});return\
    \ a;}if(*ma==target){a.push_back({false,n});return a;}\n    int low=p[0];\n  \
    \  for(std::size_t i=0;i<n;++i){\n        low=std::min(low,p[i]);if(p[i]!=target\
    \ || low!=target)continue;\n        if(*std::max_element(p.begin()+i+1,p.end())>=target){\n\
    \            a.push_back({false,n-i-1});a.push_back({true,i+2});\n        }else{a.push_back({true,i+1});a.push_back({false,n-i});}\n\
    \        return a;\n    }\n    int high=p[n-1];\n    for(std::size_t i=n;i--;){\n\
    \        high=std::max(high,p[i]);if(p[i]!=target || high!=target)continue;\n\
    \        if(*std::min_element(p.begin(),p.begin()+i)<=target){\n            a.push_back({true,i});a.push_back({false,n-i+1});\n\
    \        }else{a.push_back({false,n-i});a.push_back({true,i+1});}\n        return\
    \ a;\n    }\n    return std::nullopt;\n}\n}  // namespace eez::daily\n"
  code: "#pragma once  // eez CP Library: https://github.com/28q/eezCPLibrary/blob/main/daily/algorithm/PrefixMinSuffixMaxCollapse.hpp\n\
    // https://28q.github.io/eezCPLibrary/daily/algorithm/PrefixMinSuffixMaxCollapse.hpp.html\n\
    #include <algorithm>\n#include <cstddef>\n#include <optional>\n#include <span>\n\
    #include <vector>\n\nnamespace eez::daily {\nstruct EndExtremeCollapse{bool prefix;std::size_t\
    \ length;};\n// Contract a prefix to its minimum OR a suffix to its maximum, reducing\
    \ length.\ninline std::optional<std::vector<EndExtremeCollapse>> prefix_min_suffix_max_collapse(\n\
    \        std::span<const int> p,int target){\n    const auto n=p.size();if(!n)return\
    \ std::nullopt;\n    std::vector<EndExtremeCollapse> a;\n    if(n==1)return p[0]==target?std::optional{a}:std::nullopt;\n\
    \    const auto [mi,ma]=std::minmax_element(p.begin(),p.end());\n    if(*mi==target){a.push_back({true,n});return\
    \ a;}if(*ma==target){a.push_back({false,n});return a;}\n    int low=p[0];\n  \
    \  for(std::size_t i=0;i<n;++i){\n        low=std::min(low,p[i]);if(p[i]!=target\
    \ || low!=target)continue;\n        if(*std::max_element(p.begin()+i+1,p.end())>=target){\n\
    \            a.push_back({false,n-i-1});a.push_back({true,i+2});\n        }else{a.push_back({true,i+1});a.push_back({false,n-i});}\n\
    \        return a;\n    }\n    int high=p[n-1];\n    for(std::size_t i=n;i--;){\n\
    \        high=std::max(high,p[i]);if(p[i]!=target || high!=target)continue;\n\
    \        if(*std::min_element(p.begin(),p.begin()+i)<=target){\n            a.push_back({true,i});a.push_back({false,n-i+1});\n\
    \        }else{a.push_back({false,n-i});a.push_back({true,i+1});}\n        return\
    \ a;\n    }\n    return std::nullopt;\n}\n}  // namespace eez::daily\n"
  dependsOn: []
  isVerificationFile: false
  path: daily/algorithm/PrefixMinSuffixMaxCollapse.hpp
  requiredBy:
  - tests/sequence_transforms/range_04.cpp
  timestamp: '2026-12-25 02:14:10+09:00'
  verificationStatus: LIBRARY_NO_TESTS
  verifiedWith: []
documentation_of: daily/algorithm/PrefixMinSuffixMaxCollapse.hpp
layout: document
title: "\u63A5\u982D\u8F9E\u6700\u5C0F\u30FB\u63A5\u5C3E\u8F9E\u6700\u5927\u3078\u7E2E\
  \u3081\u3066\u4E00\u70B9\u306B\u3059\u308B"
---

接頭辞全体を最小値一個に、あるいは接尾辞全体を最大値一個に縮約し、指定値一個を残す。 最短の縮約手順。成功時は高々二手。

## API

`eez::daily::prefix_min_suffix_max_collapse(p,target)`

重複値も扱う。length は実行時点の列で測る。空列・到達不能は `std::nullopt`。

**計算量：** $O(N)$ 時間、$O(1)$ 空間。

## 使用例

~~~cpp
#include "daily/algorithm/PrefixMinSuffixMaxCollapse.hpp"
#include <cassert>
#include <vector>
int main() {
    using namespace eez::daily;
    std::vector<int> p{2,1,3,0};
    auto a=prefix_min_suffix_max_collapse(p,1);
    assert(a && a->size()==2);
}
~~~

## 成立する理由

値 $t$ が接頭最小として現れるなら、その後ろに $t$ 以上の値がある場合は後半を最大へ縮めてから全体を最小へ、なければその接頭辞を先に縮めて全体を最大へまとめる。接尾最大として現れる場合も対称。逆に候補が一つもなければ、最左の $t$ より前に小さい値、最右の $t$ より後に大きい値がある。これらを各側だけで縮めても小さい・大きい障壁は残る。$t$ に触れる縮約は障壁側が勝ち、最後の $t$ を残せない。一手で終わるのは全体の最小か最大が目標の場合だけ。

関連問題：[Codeforces 2123C](https://codeforces.com/problemset/problem/2123/C)（異なる値の列）。
