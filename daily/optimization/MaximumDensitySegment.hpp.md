---
data:
  _extendedDependsOn: []
  _extendedRequiredBy:
  - icon: ':warning:'
    path: tests/daily_density_and_scheduling.cpp
    title: tests/daily_density_and_scheduling.cpp
  _extendedVerifiedWith: []
  _isVerificationFailed: false
  _pathExtension: hpp
  _verificationStatusIcon: ':warning:'
  attributes:
    links: []
  bundledCode: "#line 2 \"daily/optimization/MaximumDensitySegment.hpp\"\n#include\
    \ <cstddef>\n#include <cstdint>\n#include <optional>\n#include <span>\n#include\
    \ <stdexcept>\n#include <tuple>\n#include <vector>\n\nnamespace eez::daily {\n\
    \nstruct DensitySegment {\n    std::int64_t numerator, denominator;\n    std::size_t\
    \ left,right;\n};\n\ninline std::optional<DensitySegment> maximum_density_segment(\n\
    \    std::span<const std::int64_t> a, std::size_t minimum_length) {\n    using\
    \ I=std::int64_t;\n    if (!minimum_length) throw std::invalid_argument(\"empty\
    \ density segment\");\n    if (a.size()>1'000'000) throw std::length_error(\"\
    density segment size\");\n    if (minimum_length>a.size()) return std::nullopt;\n\
    \    const I n=a.size();\n    std::vector<I> p(n+1);\n    for (I i=0;i<n;++i)\
    \ {\n        if (a[i]<-1'000'000 || a[i]>1'000'000)\n            throw std::out_of_range(\"\
    density segment value\");\n        p[i+1]=p[i]+a[i];\n    }\n    const auto cross=[&](I\
    \ x,I y,I z) {\n        return (y-x)*(p[z]-p[y])-(z-y)*(p[y]-p[x]);\n    };\n\
    \    const auto less=[&](I x,I y,I r) {\n        return (p[r]-p[x])*(r-y)<(p[r]-p[y])*(r-x);\n\
    \    };\n    std::vector<I> hull;\n    std::optional<DensitySegment> ans;\n  \
    \  for (I r=I(minimum_length);r<=n;++r) {\n        const I l=r-I(minimum_length);\n\
    \        while (hull.size()>1 && cross(hull[hull.size()-2],hull.back(),l)<=0)\
    \ hull.pop_back();\n        hull.push_back(l);\n        std::size_t lo=0,hi=hull.size()-1;\n\
    \        while (lo<hi) {\n            const auto m=(lo+hi)/2;\n            if\
    \ (less(hull[m],hull[m+1],r)) lo=m+1;\n            else hi=m;\n        }\n   \
    \     const I v=hull[lo];\n        DensitySegment c{p[r]-p[v],r-v,std::size_t(v),std::size_t(r)};\n\
    \        if (!ans || c.numerator*ans->denominator>ans->numerator*c.denominator\
    \ ||\n            (c.numerator*ans->denominator==ans->numerator*c.denominator\
    \ &&\n             std::tie(c.left,c.right)<std::tie(ans->left,ans->right))) ans=c;\n\
    \    }\n    return ans;\n}\n\n} // namespace eez::daily\n"
  code: "#pragma once\n#include <cstddef>\n#include <cstdint>\n#include <optional>\n\
    #include <span>\n#include <stdexcept>\n#include <tuple>\n#include <vector>\n\n\
    namespace eez::daily {\n\nstruct DensitySegment {\n    std::int64_t numerator,\
    \ denominator;\n    std::size_t left,right;\n};\n\ninline std::optional<DensitySegment>\
    \ maximum_density_segment(\n    std::span<const std::int64_t> a, std::size_t minimum_length)\
    \ {\n    using I=std::int64_t;\n    if (!minimum_length) throw std::invalid_argument(\"\
    empty density segment\");\n    if (a.size()>1'000'000) throw std::length_error(\"\
    density segment size\");\n    if (minimum_length>a.size()) return std::nullopt;\n\
    \    const I n=a.size();\n    std::vector<I> p(n+1);\n    for (I i=0;i<n;++i)\
    \ {\n        if (a[i]<-1'000'000 || a[i]>1'000'000)\n            throw std::out_of_range(\"\
    density segment value\");\n        p[i+1]=p[i]+a[i];\n    }\n    const auto cross=[&](I\
    \ x,I y,I z) {\n        return (y-x)*(p[z]-p[y])-(z-y)*(p[y]-p[x]);\n    };\n\
    \    const auto less=[&](I x,I y,I r) {\n        return (p[r]-p[x])*(r-y)<(p[r]-p[y])*(r-x);\n\
    \    };\n    std::vector<I> hull;\n    std::optional<DensitySegment> ans;\n  \
    \  for (I r=I(minimum_length);r<=n;++r) {\n        const I l=r-I(minimum_length);\n\
    \        while (hull.size()>1 && cross(hull[hull.size()-2],hull.back(),l)<=0)\
    \ hull.pop_back();\n        hull.push_back(l);\n        std::size_t lo=0,hi=hull.size()-1;\n\
    \        while (lo<hi) {\n            const auto m=(lo+hi)/2;\n            if\
    \ (less(hull[m],hull[m+1],r)) lo=m+1;\n            else hi=m;\n        }\n   \
    \     const I v=hull[lo];\n        DensitySegment c{p[r]-p[v],r-v,std::size_t(v),std::size_t(r)};\n\
    \        if (!ans || c.numerator*ans->denominator>ans->numerator*c.denominator\
    \ ||\n            (c.numerator*ans->denominator==ans->numerator*c.denominator\
    \ &&\n             std::tie(c.left,c.right)<std::tie(ans->left,ans->right))) ans=c;\n\
    \    }\n    return ans;\n}\n\n} // namespace eez::daily\n"
  dependsOn: []
  isVerificationFile: false
  path: daily/optimization/MaximumDensitySegment.hpp
  requiredBy:
  - tests/daily_density_and_scheduling.cpp
  timestamp: '2026-12-19 02:11:27+09:00'
  verificationStatus: LIBRARY_NO_TESTS
  verifiedWith: []
documentation_of: daily/optimization/MaximumDensitySegment.hpp
layout: document
title: "\u6700\u5C0F\u9577\u3064\u304D\u6700\u5927\u5E73\u5747\u533A\u9593"
---

整数列と最小長 $L$ に対して、長さが $L$ 以上の連続区間の平均値を最大化し、該当区間を求める。

## API

- `maximum_density_segment(a, minimum_length)`： `numerator` が区間和、`denominator` が区間長、`left,right` が半開区間 $[l,r)$。分数は約分しない。同じ平均値なら辞書順最小の $(l,r)$。
- $L>N$ なら `nullopt`。$L=0$ は不正。

## 制約（適用条件）

- $N\leq10^6$、各値の絶対値は $10^6$ 以下。平均値を浮動小数点で比較しない。
- 接頭辞和の点列から下側凸包を作り、傾きの最大値を二分探索。時間 $O(N\log(N+1))$、空間 $O(N)$。

検索例：平均が最大の区間、長さ下限つき平均最大、maximum density segment.
