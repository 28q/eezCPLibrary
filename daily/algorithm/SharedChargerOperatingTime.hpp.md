---
data:
  _extendedDependsOn:
  - icon: ':warning:'
    path: daily/algorithm/detail/TransportTree.hpp
    title: daily/algorithm/detail/TransportTree.hpp
  _extendedRequiredBy:
  - icon: ':warning:'
    path: tests/sequence_transport/batch2_35.cpp
    title: tests/sequence_transport/batch2_35.cpp
  - icon: ':warning:'
    path: tests/sequence_transport/official2_35.cpp
    title: tests/sequence_transport/official2_35.cpp
  _extendedVerifiedWith: []
  _isVerificationFailed: false
  _pathExtension: hpp
  _verificationStatusIcon: ':warning:'
  attributes:
    links:
    - https://28q.github.io/eezCPLibrary/daily/algorithm/SharedChargerOperatingTime.hpp.html
    - https://github.com/28q/eezCPLibrary/blob/main/daily/algorithm/SharedChargerOperatingTime.hpp
  bundledCode: "#line 2 \"daily/algorithm/SharedChargerOperatingTime.hpp\"\n// https://28q.github.io/eezCPLibrary/daily/algorithm/SharedChargerOperatingTime.hpp.html\n\
    #line 2 \"daily/algorithm/detail/TransportTree.hpp\"\n// https://28q.github.io/eezCPLibrary/daily/algorithm/detail/TransportTree.hpp.html\n\
    #include <algorithm>\n#include <cstdint>\n#include <limits>\n#include <span>\n\
    #include <stdexcept>\n#include <vector>\n\nnamespace eez::daily::transport_detail\
    \ {\nusing U = std::uint64_t;\ninline U add(U a,U b) {\n    if (b>std::numeric_limits<U>::max()-a)\
    \ throw std::overflow_error(\"transport total\");\n    return a+b;\n}\ninline\
    \ int size(std::size_t n) {\n    if (n>static_cast<std::size_t>(std::numeric_limits<int>::max()))\
    \ throw std::length_error(\"transport size\");\n    return static_cast<int>(n);\n\
    }\ninline void check(bool ok) { if (!ok) throw std::invalid_argument(\"invalid\
    \ transport input\"); }\ninline void bits(std::span<const int> a) { for(int x:a)\
    \ check(x==0 || x==1); }\nstruct Tree {\n    int root=-1,n;\n    std::vector<std::vector<int>>\
    \ child;\n    std::vector<int> order,depth;\n    explicit Tree(std::span<const\
    \ int> p):n(size(p.size())),child(n),depth(n) {\n        for(int v=0;v<n;++v)\
    \ {\n            if(p[v]==-1) {check(root==-1);root=v;}\n            else {check(0<=p[v]\
    \ && p[v]<n && v!=p[v]);child[p[v]].push_back(v);}\n        }\n        check(root>=0);\
    \ order.push_back(root);\n        for(std::size_t i=0;i<order.size();++i) for(int\
    \ u:child[order[i]]) {\n            depth[u]=depth[order[i]]+1; order.push_back(u);\n\
    \        }\n        check(order.size()==p.size());\n    }\n};\n}\n#line 4 \"daily/algorithm/SharedChargerOperatingTime.hpp\"\
    \n#include <numeric>\n#include <optional>\n#include <utility>\n\nnamespace eez::daily\
    \ {\nstruct SharedChargerOperatingTime {\n    using U=std::uint64_t;struct Device{std::uint32_t\
    \ usage,reserve;};\n    static std::optional<std::pair<U,U>> limit(std::span<const\
    \ Device> devices,std::uint32_t power){\n        using namespace transport_detail;(void)size(devices.size());std::vector<Device>a(devices.begin(),devices.end());U\
    \ demand=0;\n        for(auto [u,b]:a){check(u>0&&b>0);demand+=u;}if(demand<=power)return\
    \ {};\n        std::sort(a.begin(),a.end(),[](auto x,auto y){return U(x.reserve)*y.usage<U(y.reserve)*x.usage;});\n\
    \        auto le=[](U x,U y,U z,U w){bool reverse=false;while(true){U a=x/y,b=z/w;if(a!=b)return\
    \ reverse?a>b:a<b;\n                U r=x%y,s=z%w;if(r==0||s==0)return r==s||(reverse?s==0:r==0);\n\
    \                x=y;y=r;z=w;w=s;reverse=!reverse;}};\n        U use=0,stock=0;for(auto[u,b]:a){if(use>power&&le(stock,use-power,b,u))break;use+=u;stock+=b;}\n\
    \        U den=use-power,g=std::gcd(stock,den);return std::pair<U,U>{stock/g,den/g};\n\
    \    }\n};\n} // namespace eez::daily\n"
  code: "#pragma once  // eez CP Library: https://github.com/28q/eezCPLibrary/blob/main/daily/algorithm/SharedChargerOperatingTime.hpp\n\
    // https://28q.github.io/eezCPLibrary/daily/algorithm/SharedChargerOperatingTime.hpp.html\n\
    #include \"detail/TransportTree.hpp\"\n#include <numeric>\n#include <optional>\n\
    #include <utility>\n\nnamespace eez::daily {\nstruct SharedChargerOperatingTime\
    \ {\n    using U=std::uint64_t;struct Device{std::uint32_t usage,reserve;};\n\
    \    static std::optional<std::pair<U,U>> limit(std::span<const Device> devices,std::uint32_t\
    \ power){\n        using namespace transport_detail;(void)size(devices.size());std::vector<Device>a(devices.begin(),devices.end());U\
    \ demand=0;\n        for(auto [u,b]:a){check(u>0&&b>0);demand+=u;}if(demand<=power)return\
    \ {};\n        std::sort(a.begin(),a.end(),[](auto x,auto y){return U(x.reserve)*y.usage<U(y.reserve)*x.usage;});\n\
    \        auto le=[](U x,U y,U z,U w){bool reverse=false;while(true){U a=x/y,b=z/w;if(a!=b)return\
    \ reverse?a>b:a<b;\n                U r=x%y,s=z%w;if(r==0||s==0)return r==s||(reverse?s==0:r==0);\n\
    \                x=y;y=r;z=w;w=s;reverse=!reverse;}};\n        U use=0,stock=0;for(auto[u,b]:a){if(use>power&&le(stock,use-power,b,u))break;use+=u;stock+=b;}\n\
    \        U den=use-power,g=std::gcd(stock,den);return std::pair<U,U>{stock/g,den/g};\n\
    \    }\n};\n} // namespace eez::daily\n"
  dependsOn:
  - daily/algorithm/detail/TransportTree.hpp
  isVerificationFile: false
  path: daily/algorithm/SharedChargerOperatingTime.hpp
  requiredBy:
  - tests/sequence_transport/batch2_35.cpp
  - tests/sequence_transport/official2_35.cpp
  timestamp: '2026-12-28 17:18:14+09:00'
  verificationStatus: LIBRARY_NO_TESTS
  verifiedWith: []
documentation_of: daily/algorithm/SharedChargerOperatingTime.hpp
layout: document
title: "\u5171\u6709\u52A0\u7B97\u901F\u5EA6\u3067\u5404\u6210\u5206\u3092\u9023\u7D9A\
  \u6642\u9593\u6D88\u8CBB\u304B\u3089\u7DAD\u6301\u3059\u308B\u6700\u5927\u6642\u523B"
---

## 問題

各装置の正の消費速度と初期蓄電量、任意に時間配分できる共通の充電速度が与えられる。全装置を同時に動かし続けられる時間の上限を求める。

## API

`limit(devices, power)`。各 `Device{usage, reserve}` は正の整数で、共通の連続充電速度 `power` は非負。有限なら時間の分子・分母を返し、無期限なら `nullopt`。充電先の切替に費用・時間はかからない。

## 計算量

時間 $O(N\log N+N\log U)$、空間 $O(N)$。$U$ は分数比較の整数上限。

## なぜ正しいか

時刻 $t$ までに必要な外部充電量は $\sum_i\max(0,a_it-b_i)$。これが $pt$ 以下なら期限順に充電時間を配分できる（各時刻の必要量の比は単調非減少）。初期分を使い切るまでの時刻 $b_i/a_i$ 順に並べ、既に不足する群の使用量和 $A$ と初期分和 $B$ を持つ。不足群が変わらない区間では境界が $B/(A-p)$ で求まり、分数のまま判定できる。

## 使用例

{% raw %}
~~~cpp
#include "daily/algorithm/SharedChargerOperatingTime.hpp"
#include <cassert>
int main() {
    using namespace eez::daily;
    using P=SharedChargerOperatingTime;std::vector<P::Device>d{{2,2},{2,1000}};
    auto a=P::limit(d,1);assert(a && a->first==2 && a->second==1);
}
~~~
{% endraw %}
