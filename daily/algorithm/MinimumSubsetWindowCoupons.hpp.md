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
    - https://28q.github.io/eezCPLibrary/daily/algorithm/MinimumSubsetWindowCoupons.hpp.html
    - https://github.com/28q/eezCPLibrary/blob/main/daily/algorithm/MinimumSubsetWindowCoupons.hpp
  bundledCode: "#line 2 \"daily/algorithm/MinimumSubsetWindowCoupons.hpp\"\n// https://28q.github.io/eezCPLibrary/daily/algorithm/MinimumSubsetWindowCoupons.hpp.html\n\
    #include <algorithm>\n#include <cstddef>\n#include <cstdint>\n#include <optional>\n\
    #include <queue>\n#include <span>\n#include <utility>\n#include <vector>\n\nnamespace\
    \ eez::daily {\nstruct SubsetWindowCoupon{std::size_t left,right;}; // [left,right)\n\
    // Coupon j may be used once: add one to any subset of its interval.\ninline std::optional<std::vector<std::size_t>>\
    \ minimum_subset_window_coupons(\n        std::span<const int> p,std::span<const\
    \ int> q,std::span<const SubsetWindowCoupon> coupons){\n    const auto n=p.size();if(q.size()!=n)return\
    \ std::nullopt;\n    std::vector<std::pair<std::size_t,std::size_t>> by_left;\n\
    \    for(std::size_t j=0;j<coupons.size();++j){\n        auto [l,r]=coupons[j];if(l>r\
    \ || r>n)return std::nullopt;by_left.emplace_back(l,j);\n    }\n    std::sort(by_left.begin(),by_left.end());\n\
    \    std::priority_queue<std::pair<std::size_t,std::size_t>> unused;\n    std::vector<std::size_t>end(n+1),chosen;std::size_t\
    \ active=0,t=0;\n    for(std::size_t i=0;i<n;++i){\n        if(q[i]<p[i])return\
    \ std::nullopt;\n        active-=end[i];\n        while(t<by_left.size() && by_left[t].first==i){\n\
    \            const auto j=by_left[t++].second;unused.emplace(coupons[j].right,j);\n\
    \        }\n        const auto need=std::uint64_t(std::int64_t(q[i])-p[i]);\n\
    \        while(active<need){\n            if(unused.empty() || unused.top().first<=i)return\
    \ std::nullopt;\n            auto [r,j]=unused.top();unused.pop();chosen.push_back(j);++end[r];++active;\n\
    \        }\n    }\n    return chosen;\n}\n}  // namespace eez::daily\n"
  code: "#pragma once  // eez CP Library: https://github.com/28q/eezCPLibrary/blob/main/daily/algorithm/MinimumSubsetWindowCoupons.hpp\n\
    // https://28q.github.io/eezCPLibrary/daily/algorithm/MinimumSubsetWindowCoupons.hpp.html\n\
    #include <algorithm>\n#include <cstddef>\n#include <cstdint>\n#include <optional>\n\
    #include <queue>\n#include <span>\n#include <utility>\n#include <vector>\n\nnamespace\
    \ eez::daily {\nstruct SubsetWindowCoupon{std::size_t left,right;}; // [left,right)\n\
    // Coupon j may be used once: add one to any subset of its interval.\ninline std::optional<std::vector<std::size_t>>\
    \ minimum_subset_window_coupons(\n        std::span<const int> p,std::span<const\
    \ int> q,std::span<const SubsetWindowCoupon> coupons){\n    const auto n=p.size();if(q.size()!=n)return\
    \ std::nullopt;\n    std::vector<std::pair<std::size_t,std::size_t>> by_left;\n\
    \    for(std::size_t j=0;j<coupons.size();++j){\n        auto [l,r]=coupons[j];if(l>r\
    \ || r>n)return std::nullopt;by_left.emplace_back(l,j);\n    }\n    std::sort(by_left.begin(),by_left.end());\n\
    \    std::priority_queue<std::pair<std::size_t,std::size_t>> unused;\n    std::vector<std::size_t>end(n+1),chosen;std::size_t\
    \ active=0,t=0;\n    for(std::size_t i=0;i<n;++i){\n        if(q[i]<p[i])return\
    \ std::nullopt;\n        active-=end[i];\n        while(t<by_left.size() && by_left[t].first==i){\n\
    \            const auto j=by_left[t++].second;unused.emplace(coupons[j].right,j);\n\
    \        }\n        const auto need=std::uint64_t(std::int64_t(q[i])-p[i]);\n\
    \        while(active<need){\n            if(unused.empty() || unused.top().first<=i)return\
    \ std::nullopt;\n            auto [r,j]=unused.top();unused.pop();chosen.push_back(j);++end[r];++active;\n\
    \        }\n    }\n    return chosen;\n}\n}  // namespace eez::daily\n"
  dependsOn: []
  isVerificationFile: false
  path: daily/algorithm/MinimumSubsetWindowCoupons.hpp
  requiredBy:
  - tests/sequence_transforms/range_04.cpp
  timestamp: '2026-12-25 02:14:10+09:00'
  verificationStatus: LIBRARY_NO_TESTS
  verifiedWith: []
documentation_of: daily/algorithm/MinimumSubsetWindowCoupons.hpp
layout: document
title: "\u6307\u5B9A\u533A\u9593\u5185\u306E\u4E00\u70B9\u3078\u306E\u5358\u4F4D\u52A0\
  \u7B97\u3067\u76EE\u6A19\u5217\u3092\u4F5C\u308B\u6700\u5C0F\u533A\u9593\u4F7F\u7528\
  \u6570"
---

使用回数1の指定区間群から一部を選び、各区間に含まれる任意の1点へ1を加える。目標列に一致する選択区間数を最小化する。 最少枚数分の元の券 ID。

## API

`eez::daily::minimum_subset_window_coupons(p,q,coupons)`

各券の [left,right) 内では、位置ごとに使うか独立に選べる。長さ違い・範囲外の区間・不能は `std::nullopt`。

**計算量：** 券数 $M$ として $O(N+M\log(M+1))$ 時間、$O(N+M)$ 空間。

## 使用例

~~~cpp
#include "daily/algorithm/MinimumSubsetWindowCoupons.hpp"
#include <cassert>
#include <vector>
int main() {
    using namespace eez::daily;
    std::vector<int> p(3),q{1,2,1};
    std::vector<SubsetWindowCoupon> c{ {0,2},{1,3},{0,1} };
    assert(minimum_subset_window_coupons(p,q,c)->size()==2);
}
~~~

## 成立する理由

左から不足 $Q_i-P_i$ を見る。すでに選んだ券のうち現在を覆うものが足りないとき、未使用で現在を覆う券のうち終点が最も右のものを取る。どの最適解も現在の不足を埋める券を必要とし、その券をより長く右に届く券に交換しても、今後のどの位置の被覆も減らない。すでに処理した位置は貪欲が確保した券だけで覆える。
