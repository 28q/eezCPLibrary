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
    - https://28q.github.io/eezCPLibrary/daily/algorithm/MirroredDifferenceChanges.hpp.html
    - https://github.com/28q/eezCPLibrary/blob/main/daily/algorithm/MirroredDifferenceChanges.hpp
  bundledCode: "#line 2 \"daily/algorithm/MirroredDifferenceChanges.hpp\"\n// https://28q.github.io/eezCPLibrary/daily/algorithm/MirroredDifferenceChanges.hpp.html\n\
    #include <algorithm>\n#include <cstddef>\n#include <cstdint>\n#include <limits>\n\
    #include <map>\n#include <optional>\n#include <span>\n#include <stdexcept>\n#include\
    \ <vector>\n\nnamespace eez::daily {\nstruct MirroredDifferencePlan{int moves,difference;std::vector<int>\
    \ result;};\n// Point edits in [0,k]. All mirror pairs must finish with one common\
    \ absolute difference.\ninline std::optional<MirroredDifferencePlan> mirrored_difference_changes(std::span<const\
    \ int> p,int k){\n    if(k<0)return std::nullopt;\n    if(p.size()>std::size_t(std::numeric_limits<int>::max()))throw\
    \ std::length_error(\"sequence too long\");\n    for(int x:p)if(x<0 || x>k)return\
    \ std::nullopt;\n    const int pairs=int(p.size()/2);std::vector<int> upper;std::map<int,int>\
    \ same; same[0]=0;\n    for(int i=0;i<pairs;++i){\n        const auto [x,y]=std::minmax(p[i],p[p.size()-1-i]);\n\
    \        upper.push_back(std::max(y,k-x));++same[y-x];\n    }\n    std::sort(upper.begin(),upper.end());int\
    \ answer=2*pairs,d=0;\n    for(auto [t,count]:same){\n        const int need=pairs+int(std::lower_bound(upper.begin(),upper.end(),t)-upper.begin())-count;\n\
    \        if(need<answer){answer=need;d=t;}\n    }\n    MirroredDifferencePlan\
    \ out{answer,d,std::vector<int>(p.begin(),p.end())};\n    for(int i=0;i<pairs;++i){\n\
    \        int& x=out.result[i];int& y=out.result[p.size()-1-i];\n        if(std::max(x,y)-std::min(x,y)==d)continue;\n\
    \        if(y>=d)x=y-d;else if(y<=k-d)x=y+d;\n        else if(x>=d)y=x-d;else\
    \ if(x<=k-d)y=x+d;\n        else{x=0;y=d;}\n    }\n    return out;\n}\n}  // namespace\
    \ eez::daily\n"
  code: "#pragma once  // eez CP Library: https://github.com/28q/eezCPLibrary/blob/main/daily/algorithm/MirroredDifferenceChanges.hpp\n\
    // https://28q.github.io/eezCPLibrary/daily/algorithm/MirroredDifferenceChanges.hpp.html\n\
    #include <algorithm>\n#include <cstddef>\n#include <cstdint>\n#include <limits>\n\
    #include <map>\n#include <optional>\n#include <span>\n#include <stdexcept>\n#include\
    \ <vector>\n\nnamespace eez::daily {\nstruct MirroredDifferencePlan{int moves,difference;std::vector<int>\
    \ result;};\n// Point edits in [0,k]. All mirror pairs must finish with one common\
    \ absolute difference.\ninline std::optional<MirroredDifferencePlan> mirrored_difference_changes(std::span<const\
    \ int> p,int k){\n    if(k<0)return std::nullopt;\n    if(p.size()>std::size_t(std::numeric_limits<int>::max()))throw\
    \ std::length_error(\"sequence too long\");\n    for(int x:p)if(x<0 || x>k)return\
    \ std::nullopt;\n    const int pairs=int(p.size()/2);std::vector<int> upper;std::map<int,int>\
    \ same; same[0]=0;\n    for(int i=0;i<pairs;++i){\n        const auto [x,y]=std::minmax(p[i],p[p.size()-1-i]);\n\
    \        upper.push_back(std::max(y,k-x));++same[y-x];\n    }\n    std::sort(upper.begin(),upper.end());int\
    \ answer=2*pairs,d=0;\n    for(auto [t,count]:same){\n        const int need=pairs+int(std::lower_bound(upper.begin(),upper.end(),t)-upper.begin())-count;\n\
    \        if(need<answer){answer=need;d=t;}\n    }\n    MirroredDifferencePlan\
    \ out{answer,d,std::vector<int>(p.begin(),p.end())};\n    for(int i=0;i<pairs;++i){\n\
    \        int& x=out.result[i];int& y=out.result[p.size()-1-i];\n        if(std::max(x,y)-std::min(x,y)==d)continue;\n\
    \        if(y>=d)x=y-d;else if(y<=k-d)x=y+d;\n        else if(x>=d)y=x-d;else\
    \ if(x<=k-d)y=x+d;\n        else{x=0;y=d;}\n    }\n    return out;\n}\n}  // namespace\
    \ eez::daily\n"
  dependsOn: []
  isVerificationFile: false
  path: daily/algorithm/MirroredDifferenceChanges.hpp
  requiredBy:
  - tests/sequence_transforms/range_07.cpp
  timestamp: '2026-12-25 02:30:54+09:00'
  verificationStatus: LIBRARY_NO_TESTS
  verifiedWith: []
documentation_of: daily/algorithm/MirroredDifferenceChanges.hpp
layout: document
title: "\u5BFE\u79F0\u306A\u8981\u7D20\u5BFE\u306E\u7D76\u5BFE\u5DEE\u3092\u3059\u3079\
  \u3066\u540C\u3058\u306B\u3059\u308B"
---

範囲 [0,K] の整数列の一点を同範囲の任意値に変え、左右対称な全ペアに同じ絶対差を持たせる。 最小編集数、共通差、その完成列。

## API

`eez::daily::mirrored_difference_changes(p,k)`

奇数長の中央は変更しない。不正値は std::nullopt。N≤INT_MAX。

**計算量：** $O(N\log N)$ 時間、$O(N)$ 空間。

## 使用例

~~~cpp
#include "daily/algorithm/MirroredDifferenceChanges.hpp"
#include <cassert>
#include <vector>
int main() {
    using namespace eez::daily;
    std::vector<int> p{1,0,1,2,4,3};
    auto a=mirrored_difference_changes(p,4);
    assert(a && a->moves==2);
}
~~~

## 成立する理由

対を x≤y とすると、元の差なら 0 手、$0\le d\le\max(y,K-x)$ なら一方だけで可能、それ以外は 2 手。従って「1 手以下で済む対」は d を大きくすると減る一方であり、既存差に一致したときだけ追加で 1 手安い。0 と各既存差だけを評価すればよい。
