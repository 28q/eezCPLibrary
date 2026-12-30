---
data:
  _extendedDependsOn: []
  _extendedRequiredBy:
  - icon: ':warning:'
    path: tests/sequence_transforms/range_05.cpp
    title: tests/sequence_transforms/range_05.cpp
  _extendedVerifiedWith: []
  _isVerificationFailed: false
  _pathExtension: hpp
  _verificationStatusIcon: ':warning:'
  attributes:
    links:
    - https://28q.github.io/eezCPLibrary/daily/algorithm/BalloonErasureSurvivors.hpp.html
    - https://github.com/28q/eezCPLibrary/blob/main/daily/algorithm/BalloonErasureSurvivors.hpp
  bundledCode: "#line 2 \"daily/algorithm/BalloonErasureSurvivors.hpp\"\n// https://28q.github.io/eezCPLibrary/daily/algorithm/BalloonErasureSurvivors.hpp.html\n\
    #include <algorithm>\n#include <cstddef>\n#include <cstdint>\n#include <limits>\n\
    #include <optional>\n#include <span>\n#include <stdexcept>\n#include <vector>\n\
    \nnamespace eez::daily {\nstruct BalloonErasureAnswer {std::int64_t reward;std::vector<std::size_t>\
    \ erase;};\n// Erasing i earns current_left * current_value * current_right; outside\
    \ neighbors\n// have value one. Keep exactly the requested subsequence (identities\
    \ need not be unique).\ninline std::optional<BalloonErasureAnswer> balloon_erasure_survivors(\n\
    \        std::span<const int> p,std::span<const int> q,std::size_t limit=250){\n\
    \    const auto n=p.size(),m=q.size();if(m>n)return std::nullopt;\n    if(n>limit\
    \ || n>500)throw std::length_error(\"balloon DP budget\");\n    std::vector<int>\
    \ a{1};for(int v:p){if(v<0 || v>10000)throw std::out_of_range(\"balloon value\
    \ range\");a.push_back(v);}a.push_back(1);\n    const auto w=n+2;std::vector<std::int64_t>\
    \ value(w*w);std::vector<std::size_t> split(w*w);\n    for(std::size_t len=2;len<w;++len)for(std::size_t\
    \ l=0;l+len<w;++l){\n        const auto r=l+len;std::int64_t best=-1;\n      \
    \  for(auto k=l+1;k<r;++k){\n            auto v=value[l*w+k]+value[k*w+r]+std::int64_t(a[l])*a[k]*a[r];\n\
    \            if(v>best){best=v;split[l*w+r]=k;}\n        }\n        value[l*w+r]=best;\n\
    \    }\n    std::vector<std::int64_t> dp((m+1)*w,-1);std::vector<std::size_t>\
    \ back((m+1)*w);dp[0]=0;\n    for(std::size_t j=0;j<m;++j)for(std::size_t l=0;l<=n;++l)if(dp[j*w+l]>=0){\n\
    \        for(auto r=l+1;r<=n;++r)if(a[r]==q[j]){\n            auto v=dp[j*w+l]+value[l*w+r];if(v>dp[(j+1)*w+r]){dp[(j+1)*w+r]=v;back[(j+1)*w+r]=l;}\n\
    \        }\n    }\n    std::int64_t best=-1;std::size_t last=0;\n    for(std::size_t\
    \ i=0;i<=n;++i)if(dp[m*w+i]>=0 && dp[m*w+i]+value[i*w+n+1]>best){best=dp[m*w+i]+value[i*w+n+1];last=i;}\n\
    \    if(best<0)return std::nullopt;\n    std::vector<std::size_t> keep{n+1,last};for(auto\
    \ j=m;j>0;--j){last=back[j*w+last];keep.push_back(last);}\n    std::reverse(keep.begin(),keep.end());BalloonErasureAnswer\
    \ result{best,{}};\n    auto build=[&](auto&& self,std::size_t l,std::size_t r)->void{\n\
    \        if(r-l<2)return;\n        auto k=split[l*w+r];self(self,l,k);self(self,k,r);result.erase.push_back(k-1);\n\
    \    };\n    for(std::size_t i=1;i<keep.size();++i)build(build,keep[i-1],keep[i]);\n\
    \    return result;\n}\n}  // namespace eez::daily\n"
  code: "#pragma once  // eez CP Library: https://github.com/28q/eezCPLibrary/blob/main/daily/algorithm/BalloonErasureSurvivors.hpp\n\
    // https://28q.github.io/eezCPLibrary/daily/algorithm/BalloonErasureSurvivors.hpp.html\n\
    #include <algorithm>\n#include <cstddef>\n#include <cstdint>\n#include <limits>\n\
    #include <optional>\n#include <span>\n#include <stdexcept>\n#include <vector>\n\
    \nnamespace eez::daily {\nstruct BalloonErasureAnswer {std::int64_t reward;std::vector<std::size_t>\
    \ erase;};\n// Erasing i earns current_left * current_value * current_right; outside\
    \ neighbors\n// have value one. Keep exactly the requested subsequence (identities\
    \ need not be unique).\ninline std::optional<BalloonErasureAnswer> balloon_erasure_survivors(\n\
    \        std::span<const int> p,std::span<const int> q,std::size_t limit=250){\n\
    \    const auto n=p.size(),m=q.size();if(m>n)return std::nullopt;\n    if(n>limit\
    \ || n>500)throw std::length_error(\"balloon DP budget\");\n    std::vector<int>\
    \ a{1};for(int v:p){if(v<0 || v>10000)throw std::out_of_range(\"balloon value\
    \ range\");a.push_back(v);}a.push_back(1);\n    const auto w=n+2;std::vector<std::int64_t>\
    \ value(w*w);std::vector<std::size_t> split(w*w);\n    for(std::size_t len=2;len<w;++len)for(std::size_t\
    \ l=0;l+len<w;++l){\n        const auto r=l+len;std::int64_t best=-1;\n      \
    \  for(auto k=l+1;k<r;++k){\n            auto v=value[l*w+k]+value[k*w+r]+std::int64_t(a[l])*a[k]*a[r];\n\
    \            if(v>best){best=v;split[l*w+r]=k;}\n        }\n        value[l*w+r]=best;\n\
    \    }\n    std::vector<std::int64_t> dp((m+1)*w,-1);std::vector<std::size_t>\
    \ back((m+1)*w);dp[0]=0;\n    for(std::size_t j=0;j<m;++j)for(std::size_t l=0;l<=n;++l)if(dp[j*w+l]>=0){\n\
    \        for(auto r=l+1;r<=n;++r)if(a[r]==q[j]){\n            auto v=dp[j*w+l]+value[l*w+r];if(v>dp[(j+1)*w+r]){dp[(j+1)*w+r]=v;back[(j+1)*w+r]=l;}\n\
    \        }\n    }\n    std::int64_t best=-1;std::size_t last=0;\n    for(std::size_t\
    \ i=0;i<=n;++i)if(dp[m*w+i]>=0 && dp[m*w+i]+value[i*w+n+1]>best){best=dp[m*w+i]+value[i*w+n+1];last=i;}\n\
    \    if(best<0)return std::nullopt;\n    std::vector<std::size_t> keep{n+1,last};for(auto\
    \ j=m;j>0;--j){last=back[j*w+last];keep.push_back(last);}\n    std::reverse(keep.begin(),keep.end());BalloonErasureAnswer\
    \ result{best,{}};\n    auto build=[&](auto&& self,std::size_t l,std::size_t r)->void{\n\
    \        if(r-l<2)return;\n        auto k=split[l*w+r];self(self,l,k);self(self,k,r);result.erase.push_back(k-1);\n\
    \    };\n    for(std::size_t i=1;i<keep.size();++i)build(build,keep[i-1],keep[i]);\n\
    \    return result;\n}\n}  // namespace eez::daily\n"
  dependsOn: []
  isVerificationFile: false
  path: daily/algorithm/BalloonErasureSurvivors.hpp
  requiredBy:
  - tests/sequence_transforms/range_05.cpp
  timestamp: '2026-12-25 02:14:10+09:00'
  verificationStatus: LIBRARY_NO_TESTS
  verifiedWith: []
documentation_of: daily/algorithm/BalloonErasureSurvivors.hpp
layout: document
title: "\u524A\u9664\u8981\u7D20\u3068\u305D\u306E\u4E21\u96A3\u306E\u7A4D\u306E\u5831\
  \u916C\u306E\u6700\u5927\u5316\uFF08\u6B8B\u5B58\u5217\u6307\u5B9A\uFF09"
---

一点を削除する時点で残存する左右隣の値と自身の値の積を得る。指定した値列を残し、その総得点を最大化する。 最大報酬と削除する元添字の順序。

## API

`eez::daily::balloon_erasure_survivors(p,q,limit)`

場外の隣人の値は 1。P の値域は 0～10000、既定 N≤250、絶対上限 500。不正な初期値は `std::out_of_range`、予算超過は `std::length_error`、目標が部分列でなければ `std::nullopt`。

**計算量：** $O(N^3+MN^2)$ 時間、$O(N^2+MN)$ 空間。

## 使用例

~~~cpp
#include "daily/algorithm/BalloonErasureSurvivors.hpp"
#include <cassert>
#include <vector>
int main() {
    using namespace eez::daily;
    std::vector<int> p{3,1,5,8},q;
    auto a=balloon_erasure_survivors(p,q);
    assert(a && a->reward==167 && a->erase.size()==4);
}
~~~

## 成立する理由

残す二つの要素の間は独立。両端を残して隙間の最後に点 k を消す報酬はその両端と k の積なので、左右の最適報酬にそれを足し最大化する。続いて Q の各値に対応させる元添字を DP で選び、隙間の最適報酬を合算する。重複値のどの出現を残すかも最適化の対象。

**関連問題：** [LeetCode 312: Burst Balloons](https://leetcode.com/problems/burst-balloons/)（全削除の場合）
