---
data:
  _extendedDependsOn: []
  _extendedRequiredBy:
  - icon: ':warning:'
    path: tests/multiset_expansion_17.cpp
    title: tests/multiset_expansion_17.cpp
  - icon: ':warning:'
    path: tests/multiset_expansion_17_samples.cpp
    title: tests/multiset_expansion_17_samples.cpp
  _extendedVerifiedWith: []
  _isVerificationFailed: false
  _pathExtension: hpp
  _verificationStatusIcon: ':warning:'
  attributes:
    links:
    - https://28q.github.io/eezCPLibrary/daily/algorithm/ExposedCylinderSyrup.hpp.html
    - https://github.com/28q/eezCPLibrary/blob/main/daily/algorithm/ExposedCylinderSyrup.hpp
  bundledCode: "#line 2 \"daily/algorithm/ExposedCylinderSyrup.hpp\"\n// https://28q.github.io/eezCPLibrary/daily/algorithm/ExposedCylinderSyrup.hpp.html\n\
    #include <algorithm>\n#include <cstddef>\n#include <cstdint>\n#include <functional>\n\
    #include <numeric>\n#include <optional>\n#include <queue>\n#include <span>\n#include\
    \ <stdexcept>\n#include <tuple>\n#include <utility>\n#include <vector>\n\nnamespace\
    \ eez::daily {\nstruct SyrupStackSelection{std::uint64_t area_over_pi=0;std::vector<std::size_t>\
    \ items;};\ninline std::optional<SyrupStackSelection> exposed_cylinder_syrup(std::span<const\
    \ std::pair<std::uint32_t,std::uint32_t>> a,std::size_t k){\n    if(a.size()>1000000)throw\
    \ std::length_error(\"too many cylinders\");\n    for(auto [r,h]:a)if(r>1000000||h>1000000)throw\
    \ std::out_of_range(\"dimensions <=1000000\");\n    if(k>a.size())return std::nullopt;\n\
    \    if(!k)return SyrupStackSelection{};\n    using U=std::uint64_t;std::vector<std::size_t>\
    \ ix(a.size());std::iota(ix.begin(),ix.end(),std::size_t(0));std::sort(ix.begin(),ix.end(),[&](auto\
    \ i,auto j){return std::tie(a[i].first,i)<std::tie(a[j].first,j);});\n    auto\
    \ side=[&](auto j){return U(2)*a[j].first*a[j].second;};std::priority_queue<U,std::vector<U>,std::greater<U>>\
    \ q;U sum=0,best=0;std::size_t top=k-1;\n    for(std::size_t z=0;z<ix.size();++z){auto\
    \ j=ix[z],v=side(j);if(q.size()==k-1){auto area=U(a[j].first)*a[j].first+v+sum;if(area>best){best=area;top=z;}}\n\
    \        q.push(v);sum+=v;if(q.size()>=k){sum-=q.top();q.pop();}}\n    SyrupStackSelection\
    \ out{best,{ix[top]}};ix.resize(top);std::sort(ix.begin(),ix.end(),[&](auto i,auto\
    \ j){return side(i)>side(j);});\n    for(std::size_t j=0;j<k-1;++j)out.items.push_back(ix[j]);\n\
    \    return out;\n}\n} // namespace eez::daily\n"
  code: "#pragma once // https://github.com/28q/eezCPLibrary/blob/main/daily/algorithm/ExposedCylinderSyrup.hpp\n\
    // https://28q.github.io/eezCPLibrary/daily/algorithm/ExposedCylinderSyrup.hpp.html\n\
    #include <algorithm>\n#include <cstddef>\n#include <cstdint>\n#include <functional>\n\
    #include <numeric>\n#include <optional>\n#include <queue>\n#include <span>\n#include\
    \ <stdexcept>\n#include <tuple>\n#include <utility>\n#include <vector>\n\nnamespace\
    \ eez::daily {\nstruct SyrupStackSelection{std::uint64_t area_over_pi=0;std::vector<std::size_t>\
    \ items;};\ninline std::optional<SyrupStackSelection> exposed_cylinder_syrup(std::span<const\
    \ std::pair<std::uint32_t,std::uint32_t>> a,std::size_t k){\n    if(a.size()>1000000)throw\
    \ std::length_error(\"too many cylinders\");\n    for(auto [r,h]:a)if(r>1000000||h>1000000)throw\
    \ std::out_of_range(\"dimensions <=1000000\");\n    if(k>a.size())return std::nullopt;\n\
    \    if(!k)return SyrupStackSelection{};\n    using U=std::uint64_t;std::vector<std::size_t>\
    \ ix(a.size());std::iota(ix.begin(),ix.end(),std::size_t(0));std::sort(ix.begin(),ix.end(),[&](auto\
    \ i,auto j){return std::tie(a[i].first,i)<std::tie(a[j].first,j);});\n    auto\
    \ side=[&](auto j){return U(2)*a[j].first*a[j].second;};std::priority_queue<U,std::vector<U>,std::greater<U>>\
    \ q;U sum=0,best=0;std::size_t top=k-1;\n    for(std::size_t z=0;z<ix.size();++z){auto\
    \ j=ix[z],v=side(j);if(q.size()==k-1){auto area=U(a[j].first)*a[j].first+v+sum;if(area>best){best=area;top=z;}}\n\
    \        q.push(v);sum+=v;if(q.size()>=k){sum-=q.top();q.pop();}}\n    SyrupStackSelection\
    \ out{best,{ix[top]}};ix.resize(top);std::sort(ix.begin(),ix.end(),[&](auto i,auto\
    \ j){return side(i)>side(j);});\n    for(std::size_t j=0;j<k-1;++j)out.items.push_back(ix[j]);\n\
    \    return out;\n}\n} // namespace eez::daily\n"
  dependsOn: []
  isVerificationFile: false
  path: daily/algorithm/ExposedCylinderSyrup.hpp
  requiredBy:
  - tests/multiset_expansion_17_samples.cpp
  - tests/multiset_expansion_17.cpp
  timestamp: '2026-12-27 17:38:39+09:00'
  verificationStatus: LIBRARY_NO_TESTS
  verifiedWith: []
documentation_of: daily/algorithm/ExposedCylinderSyrup.hpp
layout: document
title: "\u5186\u7B52\u3092\u9078\u3093\u3067\u7A4D\u307F\u3001\u5074\u9762\u3068\u4E0A\
  \u304B\u3089\u898B\u3048\u308B\u9762\u306E\u9762\u7A4D\u3092\u6700\u5927\u5316\u3059\
  \u308B"
---

底面半径と高さが既知の円筒から $K$ 個を選び、大きい半径のものから下に積める。側面全てと、上方向に露出する水平面を数える。 面積を $\pi$ で割った最大整数値と、選んだ元添字を返す。

## API

`exposed_cylinder_syrup(cylinders,k)`。半径と高さは各100万以下、件数100万以下。負でない寸法に対応し、$K>N$ は解なし。

~~~cpp
#include "daily/algorithm/ExposedCylinderSyrup.hpp"
#include <cassert>
#include <vector>
int main() {
    using namespace eez::daily;
    std::vector<std::pair<std::uint32_t,std::uint32_t>> a{ {2,1},{1,4} }; auto z=exposed_cylinder_syrup(a,2); assert(z && z->area_over_pi==16);
}
~~~

## 正当性と計算量

水平面の露出は最大半径 $r$ の円面積に等しい。最大半径の代表を半径順の最後の品に固定すれば、残りは直前までの品の側面 $2rh$ の上位 $K-1$ 個を選ぶだけ。等しい半径も元番号を二次キーとして代表を一意にできる。

時間 $O(N\log N)$、空間 $O(N)$。
