---
data:
  _extendedDependsOn:
  - icon: ':warning:'
    path: daily/algorithm/detail/TransportTree.hpp
    title: daily/algorithm/detail/TransportTree.hpp
  _extendedRequiredBy:
  - icon: ':warning:'
    path: tests/sequence_transport/batch2_01.cpp
    title: tests/sequence_transport/batch2_01.cpp
  _extendedVerifiedWith: []
  _isVerificationFailed: false
  _pathExtension: hpp
  _verificationStatusIcon: ':warning:'
  attributes:
    links:
    - https://28q.github.io/eezCPLibrary/daily/algorithm/RepeatingRobotFootprint.hpp.html
    - https://github.com/28q/eezCPLibrary/blob/main/daily/algorithm/RepeatingRobotFootprint.hpp
  bundledCode: "#line 2 \"daily/algorithm/RepeatingRobotFootprint.hpp\"\n// https://28q.github.io/eezCPLibrary/daily/algorithm/RepeatingRobotFootprint.hpp.html\n\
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
    \        }\n        check(order.size()==p.size());\n    }\n};\n}\n#line 4 \"daily/algorithm/RepeatingRobotFootprint.hpp\"\
    \n#include <optional>\n#include <string_view>\n\nnamespace eez::daily {\nstruct\
    \ RobotFootprint {std::int64_t xmin=0,xmax=0,ymin=0,ymax=0;};\ninline std::optional<RobotFootprint>\
    \ repeating_robot_footprint(std::string_view commands) {\n    transport_detail::size(commands.size());\n\
    \    RobotFootprint rect;std::int64_t x=0,y=0;int d=0;\n    constexpr int dx[]{0,1,0,-1},dy[]{1,0,-1,0};\n\
    \    for(int k=0;k<4;++k) {\n        for(char c:commands){\n            if(c=='G'){\n\
    \                x+=dx[d];y+=dy[d];\n                rect.xmin=std::min(rect.xmin,x);rect.xmax=std::max(rect.xmax,x);\n\
    \                rect.ymin=std::min(rect.ymin,y);rect.ymax=std::max(rect.ymax,y);\n\
    \            } else if(c=='L')d=(d+3)%4;\n            else if(c=='R')d=(d+1)%4;\n\
    \            else throw std::invalid_argument(\"unknown robot command\");\n  \
    \      }\n        if(d==0){\n            if(x==0&&y==0)return rect;\n        \
    \    return std::nullopt;\n        }\n    }\n    throw std::logic_error(\"unreachable\
    \ rotation\");\n}\n} // namespace eez::daily\n"
  code: "#pragma once  // eez CP Library: https://github.com/28q/eezCPLibrary/blob/main/daily/algorithm/RepeatingRobotFootprint.hpp\n\
    // https://28q.github.io/eezCPLibrary/daily/algorithm/RepeatingRobotFootprint.hpp.html\n\
    #include \"detail/TransportTree.hpp\"\n#include <optional>\n#include <string_view>\n\
    \nnamespace eez::daily {\nstruct RobotFootprint {std::int64_t xmin=0,xmax=0,ymin=0,ymax=0;};\n\
    inline std::optional<RobotFootprint> repeating_robot_footprint(std::string_view\
    \ commands) {\n    transport_detail::size(commands.size());\n    RobotFootprint\
    \ rect;std::int64_t x=0,y=0;int d=0;\n    constexpr int dx[]{0,1,0,-1},dy[]{1,0,-1,0};\n\
    \    for(int k=0;k<4;++k) {\n        for(char c:commands){\n            if(c=='G'){\n\
    \                x+=dx[d];y+=dy[d];\n                rect.xmin=std::min(rect.xmin,x);rect.xmax=std::max(rect.xmax,x);\n\
    \                rect.ymin=std::min(rect.ymin,y);rect.ymax=std::max(rect.ymax,y);\n\
    \            } else if(c=='L')d=(d+3)%4;\n            else if(c=='R')d=(d+1)%4;\n\
    \            else throw std::invalid_argument(\"unknown robot command\");\n  \
    \      }\n        if(d==0){\n            if(x==0&&y==0)return rect;\n        \
    \    return std::nullopt;\n        }\n    }\n    throw std::logic_error(\"unreachable\
    \ rotation\");\n}\n} // namespace eez::daily\n"
  dependsOn:
  - daily/algorithm/detail/TransportTree.hpp
  isVerificationFile: false
  path: daily/algorithm/RepeatingRobotFootprint.hpp
  requiredBy:
  - tests/sequence_transport/batch2_01.cpp
  timestamp: '2026-12-27 01:59:52+09:00'
  verificationStatus: LIBRARY_NO_TESTS
  verifiedWith: []
documentation_of: daily/algorithm/RepeatingRobotFootprint.hpp
layout: document
title: "\u540C\u4E00\u306E\u5E73\u9762\u79FB\u52D5\u30FB\u65CB\u56DE\u547D\u4EE4\u5217\
  \u306E\u7121\u9650\u53CD\u5FA9\u8ECC\u8DE1\u306E\u6709\u754C\u6027\u30FB\u5916\u63A5\
  \u77E9\u5F62"
---

## 問題

ロボットが原点から北向きで出発し、前進・左折・右折の指令列を無限に反復する。訪問位置が有界か判定し、有界なら全訪問点の最小軸平行矩形を求める。

## API

`repeating_robot_footprint(commands)` の各文字は `G`（1歩前進）、`L`、`R`。東を $+x$、北を $+y$ とする。`{xmin,xmax,ymin,ymax}` を返し、非有界なら `nullopt`。空の指令列の矩形は原点のみ。長さは `INT_MAX` 以下。

## 計算量

時間 $O(N)$、補助領域 $O(1)$。

## なぜ正しいか

1周期後に向きが同じなら反復ごとに同一の変位が加わる。変位が非零の場合だけ無限遠へ進む。向きが変わるなら1周期の変位を90度単位で回転して足すことになり、4周期以内に向きと位置が元どおりになる。戻るまでに実際に訪れた座標の最小・最大が全反復の範囲である。

## 使用例

{% raw %}
~~~cpp
#include "daily/algorithm/RepeatingRobotFootprint.hpp"
#include <cassert>
int main() {
    using namespace eez::daily;
    auto b=repeating_robot_footprint("GL");
    assert(b && b->xmin==-1 && b->ymax==1);
    assert(!repeating_robot_footprint("GG"));
}
~~~
{% endraw %}
