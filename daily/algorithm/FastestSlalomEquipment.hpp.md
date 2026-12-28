---
data:
  _extendedDependsOn:
  - icon: ':warning:'
    path: daily/algorithm/detail/TransportTree.hpp
    title: daily/algorithm/detail/TransportTree.hpp
  _extendedRequiredBy:
  - icon: ':warning:'
    path: tests/sequence_transport/batch2_43.cpp
    title: tests/sequence_transport/batch2_43.cpp
  - icon: ':warning:'
    path: tests/sequence_transport/official2_43.cpp
    title: tests/sequence_transport/official2_43.cpp
  _extendedVerifiedWith: []
  _isVerificationFailed: false
  _pathExtension: hpp
  _verificationStatusIcon: ':warning:'
  attributes:
    links:
    - https://28q.github.io/eezCPLibrary/daily/algorithm/FastestSlalomEquipment.hpp.html
    - https://github.com/28q/eezCPLibrary/blob/main/daily/algorithm/FastestSlalomEquipment.hpp
  bundledCode: "#line 2 \"daily/algorithm/FastestSlalomEquipment.hpp\"\n// https://28q.github.io/eezCPLibrary/daily/algorithm/FastestSlalomEquipment.hpp.html\n\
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
    \        }\n        check(order.size()==p.size());\n    }\n};\n}\n#line 4 \"daily/algorithm/FastestSlalomEquipment.hpp\"\
    \n#include <optional>\n\nnamespace eez::daily {\nstruct FastestSlalomEquipment\
    \ {\n    struct Gate{int left,height;};\n    static std::optional<int> choose(const\
    \ std::vector<Gate>& gates,int width,int horizontal,std::vector<int> speeds){\n\
    \        using transport_detail::check;using I=std::int64_t;check(width>=0&&width<=100000000&&horizontal>=0&&horizontal<=1000000);\n\
    \        for(std::size_t j=0;j<gates.size();++j){auto g=gates[j];check(g.left>=-100000000&&g.left<=100000000&&g.height>=-100000000&&g.height<=100000000&&(!j||g.height>gates[j-1].height));}\n\
    \        for(int x:speeds)check(x>0&&x<=1000000);\n        std::sort(speeds.begin(),speeds.end());\n\
    \        auto valid=[&](int speed){if(gates.empty())return true;I lo=I(speed)*gates[0].left,hi=lo+I(speed)*width;\n\
    \            for(std::size_t j=1;j<gates.size();++j){I move=I(horizontal)*(gates[j].height-gates[j-1].height),a=I(speed)*gates[j].left;\n\
    \                lo=std::max(lo-move,a);hi=std::min(hi+move,a+I(speed)*width);if(lo>hi)return\
    \ false;}return true;};\n        auto it=std::partition_point(speeds.begin(),speeds.end(),valid);if(it==speeds.begin())return\
    \ std::nullopt;return *--it;\n    }\n};\n} // namespace eez::daily\n"
  code: "#pragma once  // eez CP Library: https://github.com/28q/eezCPLibrary/blob/main/daily/algorithm/FastestSlalomEquipment.hpp\n\
    // https://28q.github.io/eezCPLibrary/daily/algorithm/FastestSlalomEquipment.hpp.html\n\
    #include \"detail/TransportTree.hpp\"\n#include <optional>\n\nnamespace eez::daily\
    \ {\nstruct FastestSlalomEquipment {\n    struct Gate{int left,height;};\n   \
    \ static std::optional<int> choose(const std::vector<Gate>& gates,int width,int\
    \ horizontal,std::vector<int> speeds){\n        using transport_detail::check;using\
    \ I=std::int64_t;check(width>=0&&width<=100000000&&horizontal>=0&&horizontal<=1000000);\n\
    \        for(std::size_t j=0;j<gates.size();++j){auto g=gates[j];check(g.left>=-100000000&&g.left<=100000000&&g.height>=-100000000&&g.height<=100000000&&(!j||g.height>gates[j-1].height));}\n\
    \        for(int x:speeds)check(x>0&&x<=1000000);\n        std::sort(speeds.begin(),speeds.end());\n\
    \        auto valid=[&](int speed){if(gates.empty())return true;I lo=I(speed)*gates[0].left,hi=lo+I(speed)*width;\n\
    \            for(std::size_t j=1;j<gates.size();++j){I move=I(horizontal)*(gates[j].height-gates[j-1].height),a=I(speed)*gates[j].left;\n\
    \                lo=std::max(lo-move,a);hi=std::min(hi+move,a+I(speed)*width);if(lo>hi)return\
    \ false;}return true;};\n        auto it=std::partition_point(speeds.begin(),speeds.end(),valid);if(it==speeds.begin())return\
    \ std::nullopt;return *--it;\n    }\n};\n} // namespace eez::daily\n"
  dependsOn:
  - daily/algorithm/detail/TransportTree.hpp
  isVerificationFile: false
  path: daily/algorithm/FastestSlalomEquipment.hpp
  requiredBy:
  - tests/sequence_transport/batch2_43.cpp
  - tests/sequence_transport/official2_43.cpp
  timestamp: '2026-12-28 17:56:05+09:00'
  verificationStatus: LIBRARY_NO_TESTS
  verifiedWith: []
documentation_of: daily/algorithm/FastestSlalomEquipment.hpp
layout: document
title: "\u5168\u30B2\u30FC\u30C8\u3092\u6A2A\u79FB\u52D5\u5236\u7D04\u5185\u3067\u901A\
  \u308C\u308B\u6700\u901F\u306E\u6ED1\u8D70\u901F\u5EA6"
---

## 問題

高さ順に置かれた横向きゲートとスキーの速度候補がある。一定の下向き速度と水平速度の上限を保ち全部を通れる最大候補速度を求める。

## API

`choose(gates,width,horizontal,speeds)`。`Gate{left,height}` は高さの昇順。最初の横位置は自由。座標の絶対値・幅は $10^8$ 以下、横速度・候補速度は $10^6$ 以下。境界でちょうど触れても通過可。

## 計算量

ゲート数 $N$、候補数 $S$ に対し時間 $O(S\log S+N\log(S+1))$、空間 $O(S)$。

## なぜ正しいか

下向き速度を $v$ として横座標を $v$ 倍すると、ゲート間で動ける幅は高さ差×水平速度という整数になる。現在到達可能な区間を左右へ広げて次のゲートと交差させる。速い候補ほど可能集合は小さくなるので、速度順の二分探索で最大値を得る。

## 使用例

{% raw %}
~~~cpp
#include "daily/algorithm/FastestSlalomEquipment.hpp"
#include <cassert>
int main() {
    using namespace eez::daily;
    using A=FastestSlalomEquipment;
    assert(A::choose({{0,0},{3,1}},1,2,{1,2})==1);
}
~~~
{% endraw %}
