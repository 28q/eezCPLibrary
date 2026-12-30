---
data:
  _extendedDependsOn:
  - icon: ':warning:'
    path: daily/algorithm/detail/TransportTree.hpp
    title: daily/algorithm/detail/TransportTree.hpp
  _extendedRequiredBy:
  - icon: ':warning:'
    path: tests/sequence_transport/batch2_12.cpp
    title: tests/sequence_transport/batch2_12.cpp
  - icon: ':warning:'
    path: tests/sequence_transport/official2_12.cpp
    title: tests/sequence_transport/official2_12.cpp
  _extendedVerifiedWith: []
  _isVerificationFailed: false
  _pathExtension: hpp
  _verificationStatusIcon: ':warning:'
  attributes:
    links:
    - https://28q.github.io/eezCPLibrary/daily/algorithm/TogglePortalLineCrossing.hpp.html
    - https://github.com/28q/eezCPLibrary/blob/main/daily/algorithm/TogglePortalLineCrossing.hpp
  bundledCode: "#line 2 \"daily/algorithm/TogglePortalLineCrossing.hpp\"\n// https://28q.github.io/eezCPLibrary/daily/algorithm/TogglePortalLineCrossing.hpp.html\n\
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
    \        }\n        check(order.size()==p.size());\n    }\n};\n}\n#line 4 \"daily/algorithm/TogglePortalLineCrossing.hpp\"\
    \n\nnamespace eez::daily {\nstruct LineTogglePortal{std::uint32_t at,back;bool\
    \ active;};\ninline std::uint32_t toggle_portal_line_crossing(const std::vector<LineTogglePortal>&portals,std::uint32_t\
    \ mod=998244353){\n    using namespace transport_detail;check(mod>0);std::vector<std::uint32_t>place;std::vector<U>pref{0};U\
    \ active=0;\n    for(auto p:portals){check(p.back<p.at&&(place.empty()||place.back()<p.at));\n\
    \        auto idx=static_cast<std::size_t>(std::lower_bound(place.begin(),place.end(),p.back)-place.begin());\n\
    \        U delta=(U(p.at)-p.back+pref.back()+mod-pref[idx])%mod;pref.push_back((pref.back()+delta)%mod);place.push_back(p.at);if(p.active)active=(active+delta)%mod;}\n\
    \    return static_cast<std::uint32_t>(((place.empty()?0:U(place.back()))+1+active)%mod);\n\
    }\n} // namespace eez::daily\n"
  code: "#pragma once  // eez CP Library: https://github.com/28q/eezCPLibrary/blob/main/daily/algorithm/TogglePortalLineCrossing.hpp\n\
    // https://28q.github.io/eezCPLibrary/daily/algorithm/TogglePortalLineCrossing.hpp.html\n\
    #include \"detail/TransportTree.hpp\"\n\nnamespace eez::daily {\nstruct LineTogglePortal{std::uint32_t\
    \ at,back;bool active;};\ninline std::uint32_t toggle_portal_line_crossing(const\
    \ std::vector<LineTogglePortal>&portals,std::uint32_t mod=998244353){\n    using\
    \ namespace transport_detail;check(mod>0);std::vector<std::uint32_t>place;std::vector<U>pref{0};U\
    \ active=0;\n    for(auto p:portals){check(p.back<p.at&&(place.empty()||place.back()<p.at));\n\
    \        auto idx=static_cast<std::size_t>(std::lower_bound(place.begin(),place.end(),p.back)-place.begin());\n\
    \        U delta=(U(p.at)-p.back+pref.back()+mod-pref[idx])%mod;pref.push_back((pref.back()+delta)%mod);place.push_back(p.at);if(p.active)active=(active+delta)%mod;}\n\
    \    return static_cast<std::uint32_t>(((place.empty()?0:U(place.back()))+1+active)%mod);\n\
    }\n} // namespace eez::daily\n"
  dependsOn:
  - daily/algorithm/detail/TransportTree.hpp
  isVerificationFile: false
  path: daily/algorithm/TogglePortalLineCrossing.hpp
  requiredBy:
  - tests/sequence_transport/batch2_12.cpp
  - tests/sequence_transport/official2_12.cpp
  timestamp: '2026-12-27 03:16:29+09:00'
  verificationStatus: LIBRARY_NO_TESTS
  verifiedWith: []
documentation_of: daily/algorithm/TogglePortalLineCrossing.hpp
layout: document
title: "\u53CD\u5FA9\u8A2A\u554F\u6642\u306E\u72B6\u614B\u53CD\u8EE2\u3067\u5DE6\u65B9\
  \u9077\u79FB\u3092\u884C\u3046\u4E00\u6B21\u5143\u7D4C\u8DEF\u306E\u5230\u9054\u6642\
  \u523B"
---

## 問題

右への単位移動中、開いているポータルでは所定の左方に戻る。各ポータルを踏む度に状態を反転するとき、最後を越える時刻を法付きで求める。

## API

`toggle_portal_line_crossing(portals, mod=998244353)`。`LineTogglePortal{at,back,active}`。位置は正に厳密昇順、$0\le back<at$。着地した位置にもポータルがあれば到着とみなす。ポータルが無ければ位置 1 の到着時刻。任意の正の 32 bit 法を指定可。

## 計算量

$N$ 個に対して時間 $O(N\log N)$、空間 $O(N)$。

## なぜ正しいか

初めてポータルを右へ抜けた時点で、そのポータルは必ず有効である。有効状態から発動して同じ場所を右へ抜けるまでの余分な時間は、戻る距離と、着地点以上・今の位置未満にある全ポータルの余分時間の和。これを位置順の累積和で得る。初回通過で追加されるのは初期状態が有効だったポータルの分だけなので、通常の歩行時間にそれらを足す。

## 使用例

{% raw %}
~~~cpp
#include "daily/algorithm/TogglePortalLineCrossing.hpp"
#include <cassert>
int main() {
    using namespace eez::daily;
    assert(toggle_portal_line_crossing({{2,0,true},{5,1,true}},100)==14);
}
~~~
{% endraw %}
