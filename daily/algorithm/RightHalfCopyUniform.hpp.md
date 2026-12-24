---
data:
  _extendedDependsOn: []
  _extendedRequiredBy:
  - icon: ':warning:'
    path: tests/sequence_transforms/range_06.cpp
    title: tests/sequence_transforms/range_06.cpp
  _extendedVerifiedWith: []
  _isVerificationFailed: false
  _pathExtension: hpp
  _verificationStatusIcon: ':warning:'
  attributes:
    links:
    - https://28q.github.io/eezCPLibrary/daily/algorithm/RightHalfCopyUniform.hpp.html
    - https://github.com/28q/eezCPLibrary/blob/main/daily/algorithm/RightHalfCopyUniform.hpp
  bundledCode: "#line 2 \"daily/algorithm/RightHalfCopyUniform.hpp\"\n// https://28q.github.io/eezCPLibrary/daily/algorithm/RightHalfCopyUniform.hpp.html\n\
    #include <algorithm>\n#include <cstddef>\n#include <optional>\n#include <span>\n\
    #include <vector>\n\nnamespace eez::daily {\nstruct RightHalfCopyStep{std::size_t\
    \ left,half;};\n// Copy the right half of an even-length interval onto its left\
    \ half.\ninline std::optional<std::vector<RightHalfCopyStep>> right_half_copy_uniform(\n\
    \        std::span<const int> p,int value){\n    std::vector<RightHalfCopyStep>\
    \ answer;\n    if(p.empty())return answer;\n    if(p.back()!=value)return std::nullopt;\n\
    \    std::size_t end=p.size()-1;\n    while(end){\n        if(p[end-1]==value){--end;continue;}\n\
    \        const auto k=std::min(end,p.size()-end);\n        answer.push_back({end-k,k});end-=k;\n\
    \    }\n    return answer;\n}\n}  // namespace eez::daily\n"
  code: "#pragma once  // eez CP Library: https://github.com/28q/eezCPLibrary/blob/main/daily/algorithm/RightHalfCopyUniform.hpp\n\
    // https://28q.github.io/eezCPLibrary/daily/algorithm/RightHalfCopyUniform.hpp.html\n\
    #include <algorithm>\n#include <cstddef>\n#include <optional>\n#include <span>\n\
    #include <vector>\n\nnamespace eez::daily {\nstruct RightHalfCopyStep{std::size_t\
    \ left,half;};\n// Copy the right half of an even-length interval onto its left\
    \ half.\ninline std::optional<std::vector<RightHalfCopyStep>> right_half_copy_uniform(\n\
    \        std::span<const int> p,int value){\n    std::vector<RightHalfCopyStep>\
    \ answer;\n    if(p.empty())return answer;\n    if(p.back()!=value)return std::nullopt;\n\
    \    std::size_t end=p.size()-1;\n    while(end){\n        if(p[end-1]==value){--end;continue;}\n\
    \        const auto k=std::min(end,p.size()-end);\n        answer.push_back({end-k,k});end-=k;\n\
    \    }\n    return answer;\n}\n}  // namespace eez::daily\n"
  dependsOn: []
  isVerificationFile: false
  path: daily/algorithm/RightHalfCopyUniform.hpp
  requiredBy:
  - tests/sequence_transforms/range_06.cpp
  timestamp: '2026-12-25 02:30:54+09:00'
  verificationStatus: LIBRARY_NO_TESTS
  verifiedWith: []
documentation_of: daily/algorithm/RightHalfCopyUniform.hpp
layout: document
title: "\u5076\u6570\u9577\u533A\u9593\u306E\u53F3\u534A\u5206\u3092\u5DE6\u534A\u5206\
  \u306B\u8907\u5199\u3057\u3066\u305D\u308D\u3048\u308B"
---

P の偶数長の連続区間について右半分を左半分に上書きし、全要素を指定値にする。 最小手数の区間列。

## API

`eez::daily::right_half_copy_uniform(p,value)`

戻り値 {left,half} は [left+half,left+2half) を [left,left+half) にコピー。末尾を変えられない場合は `std::nullopt`。

**計算量：** $O(N)$ 時間、出力以外 $O(1)$ 空間。

## 使用例

~~~cpp
#include "daily/algorithm/RightHalfCopyUniform.hpp"
#include <cassert>
#include <vector>
int main() {
    using namespace eez::daily;
    std::vector<int> p{1,1,1,2};
    auto s=right_half_copy_uniform(p,2);
    assert(s && s->size()==2 && s->back().left==0);
}
~~~

## 成立する理由

右端の不一致 r を直す手の半幅は $N-1-r$ 以下。したがって一手では r からその幅以上左にある点を同時に直せない。右側のそろった部分を可能な限り複写し、次に残った右端不一致に移る。各回が選ぶ不一致の組は同じ一手で直せないためこの回数が下界にもなる。
