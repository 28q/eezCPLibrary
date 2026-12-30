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
    - https://28q.github.io/eezCPLibrary/daily/algorithm/ThresholdWindowActivation.hpp.html
    - https://github.com/28q/eezCPLibrary/blob/main/daily/algorithm/ThresholdWindowActivation.hpp
  bundledCode: "#line 2 \"daily/algorithm/ThresholdWindowActivation.hpp\"\n// https://28q.github.io/eezCPLibrary/daily/algorithm/ThresholdWindowActivation.hpp.html\n\
    #include <algorithm>\n#include <cstddef>\n#include <limits>\n#include <optional>\n\
    #include <set>\n#include <span>\n#include <stdexcept>\n#include <vector>\n\nnamespace\
    \ eez::daily {\n// A full k-window containing at least threshold ones may be filled\
    \ with ones.\n// Windows crossing final zeroes are unusable. Schedule is not claimed\
    \ shortest.\ninline std::optional<std::vector<std::size_t>> threshold_window_activation(\n\
    \        std::span<const int> p,std::span<const int> q,std::size_t k,std::size_t\
    \ threshold){\n    const auto n=p.size();if(n!=q.size() || !k || threshold>k)return\
    \ std::nullopt;\n    if(n>std::size_t(std::numeric_limits<int>::max())/4)throw\
    \ std::length_error(\"sequence too long\");\n    std::vector<int> ones(n+1),bad(n+1);std::set<std::size_t>\
    \ missing;\n    for(std::size_t i=0;i<n;++i){\n        if((p[i]!=0 && p[i]!=1)||(q[i]!=0\
    \ && q[i]!=1)||p[i]>q[i])return std::nullopt;\n        ones[i+1]=ones[i]+p[i];bad[i+1]=bad[i]+!q[i];if(p[i]!=q[i])missing.insert(i);\n\
    \    }\n    std::vector<std::size_t> used;if(missing.empty())return used;if(k>n)return\
    \ std::nullopt;\n    const auto w=n-k+1;std::size_t base=1;while(base<w)base*=2;\n\
    \    const int dead=-int(2*n+1);\n    std::vector<int> mx(2*base,dead),lazy(2*base);\n\
    \    for(std::size_t l=0;l<w;++l)if(bad[l]==bad[l+k])mx[base+l]=ones[l+k]-ones[l];\n\
    \    for(auto v=base;--v;)mx[v]=std::max(mx[2*v],mx[2*v+1]);\n    auto add=[&](auto&&\
    \ self,std::size_t v,std::size_t l,std::size_t r,std::size_t a,std::size_t b,int\
    \ val)->void{\n        if(r<=a || b<=l)return;\n        if(a<=l && r<=b){mx[v]+=val;lazy[v]+=val;return;}\n\
    \        const auto mid=(l+r)/2;\n        self(self,2*v,l,mid,a,b,val);self(self,2*v+1,mid,r,a,b,val);\n\
    \        mx[v]=lazy[v]+std::max(mx[2*v],mx[2*v+1]);\n    };\n    while(!missing.empty()\
    \ && mx[1]>=int(threshold)){\n        std::size_t v=1;while(v<base)v=mx[2*v]>=mx[2*v+1]?2*v:2*v+1;\n\
    \        const auto l=v-base;\n        add(add,1,0,base,l,l+1,dead); // at most\
    \ k+n subsequent gains, stays ineligible\n        auto it=missing.lower_bound(l);if(it==missing.end()\
    \ || *it>=l+k)continue;\n        used.push_back(l);\n        while(it!=missing.end()\
    \ && *it<l+k){\n            const auto i=*it;it=missing.erase(it);\n         \
    \   add(add,1,0,base,i+1>=k?i+1-k:0,std::min(w,i+1),1);\n        }\n    }\n  \
    \  return missing.empty()?std::optional{used}:std::nullopt;\n}\n}  // namespace\
    \ eez::daily\n"
  code: "#pragma once  // eez CP Library: https://github.com/28q/eezCPLibrary/blob/main/daily/algorithm/ThresholdWindowActivation.hpp\n\
    // https://28q.github.io/eezCPLibrary/daily/algorithm/ThresholdWindowActivation.hpp.html\n\
    #include <algorithm>\n#include <cstddef>\n#include <limits>\n#include <optional>\n\
    #include <set>\n#include <span>\n#include <stdexcept>\n#include <vector>\n\nnamespace\
    \ eez::daily {\n// A full k-window containing at least threshold ones may be filled\
    \ with ones.\n// Windows crossing final zeroes are unusable. Schedule is not claimed\
    \ shortest.\ninline std::optional<std::vector<std::size_t>> threshold_window_activation(\n\
    \        std::span<const int> p,std::span<const int> q,std::size_t k,std::size_t\
    \ threshold){\n    const auto n=p.size();if(n!=q.size() || !k || threshold>k)return\
    \ std::nullopt;\n    if(n>std::size_t(std::numeric_limits<int>::max())/4)throw\
    \ std::length_error(\"sequence too long\");\n    std::vector<int> ones(n+1),bad(n+1);std::set<std::size_t>\
    \ missing;\n    for(std::size_t i=0;i<n;++i){\n        if((p[i]!=0 && p[i]!=1)||(q[i]!=0\
    \ && q[i]!=1)||p[i]>q[i])return std::nullopt;\n        ones[i+1]=ones[i]+p[i];bad[i+1]=bad[i]+!q[i];if(p[i]!=q[i])missing.insert(i);\n\
    \    }\n    std::vector<std::size_t> used;if(missing.empty())return used;if(k>n)return\
    \ std::nullopt;\n    const auto w=n-k+1;std::size_t base=1;while(base<w)base*=2;\n\
    \    const int dead=-int(2*n+1);\n    std::vector<int> mx(2*base,dead),lazy(2*base);\n\
    \    for(std::size_t l=0;l<w;++l)if(bad[l]==bad[l+k])mx[base+l]=ones[l+k]-ones[l];\n\
    \    for(auto v=base;--v;)mx[v]=std::max(mx[2*v],mx[2*v+1]);\n    auto add=[&](auto&&\
    \ self,std::size_t v,std::size_t l,std::size_t r,std::size_t a,std::size_t b,int\
    \ val)->void{\n        if(r<=a || b<=l)return;\n        if(a<=l && r<=b){mx[v]+=val;lazy[v]+=val;return;}\n\
    \        const auto mid=(l+r)/2;\n        self(self,2*v,l,mid,a,b,val);self(self,2*v+1,mid,r,a,b,val);\n\
    \        mx[v]=lazy[v]+std::max(mx[2*v],mx[2*v+1]);\n    };\n    while(!missing.empty()\
    \ && mx[1]>=int(threshold)){\n        std::size_t v=1;while(v<base)v=mx[2*v]>=mx[2*v+1]?2*v:2*v+1;\n\
    \        const auto l=v-base;\n        add(add,1,0,base,l,l+1,dead); // at most\
    \ k+n subsequent gains, stays ineligible\n        auto it=missing.lower_bound(l);if(it==missing.end()\
    \ || *it>=l+k)continue;\n        used.push_back(l);\n        while(it!=missing.end()\
    \ && *it<l+k){\n            const auto i=*it;it=missing.erase(it);\n         \
    \   add(add,1,0,base,i+1>=k?i+1-k:0,std::min(w,i+1),1);\n        }\n    }\n  \
    \  return missing.empty()?std::optional{used}:std::nullopt;\n}\n}  // namespace\
    \ eez::daily\n"
  dependsOn: []
  isVerificationFile: false
  path: daily/algorithm/ThresholdWindowActivation.hpp
  requiredBy:
  - tests/sequence_transforms/range_05.cpp
  timestamp: '2026-12-25 02:14:10+09:00'
  verificationStatus: LIBRARY_NO_TESTS
  verifiedWith: []
documentation_of: daily/algorithm/ThresholdWindowActivation.hpp
layout: document
title: "1\u306E\u500B\u6570\u304C\u95BE\u5024\u4EE5\u4E0A\u306E\u56FA\u5B9A\u9577\u533A\
  \u9593\u3078\u306E\u4E00\u62EC\u4EE3\u51651\u306B\u3088\u308B\u5217\u5909\u63DB"
---

長さ K の窓に T 個以上の 1 があれば全て 1 にできる。指定された二値列へ到達する手順を求める。 合法な窓の始点列。最短手数の保証なし。

## API

`eez::daily::threshold_window_activation(p,q,k,threshold)`

K>0、0≤T≤K。既存の 1 は消せない。目標の 0 をまたぐ窓は使えない。長さ違い・不能・入力不正は `std::nullopt`。N≤INT_MAX/4。

**計算量：** $O(N\log(N+1))$ 時間、$O(N)$ 空間。

## 使用例

~~~cpp
#include "daily/algorithm/ThresholdWindowActivation.hpp"
#include <cassert>
#include <vector>
int main() {
    using namespace eez::daily;
    std::vector<int> p{1,0,0,0,0},q(5,1);
    auto a=threshold_window_activation(p,q,3,1);
    assert(a && !a->empty());
}
~~~

## 成立する理由

目標 1 だけからなる窓を点けると、他の窓が使えなくなることはない。合法な窓を処理し続けた閉包に目標が含まれるかで必要十分。新しく点いた位置に重なる窓の始点は連続区間なので、遅延セグメント木に窓内点灯数を持ち、範囲への +1 と最大値で次の窓を探す。既に点けたセルや処理した窓を再走査しない。
