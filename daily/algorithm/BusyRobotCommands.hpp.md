---
data:
  _extendedDependsOn:
  - icon: ':warning:'
    path: daily/algorithm/detail/TransportTree.hpp
    title: daily/algorithm/detail/TransportTree.hpp
  _extendedRequiredBy:
  - icon: ':warning:'
    path: tests/sequence_transport/batch10.cpp
    title: tests/sequence_transport/batch10.cpp
  _extendedVerifiedWith: []
  _isVerificationFailed: false
  _pathExtension: hpp
  _verificationStatusIcon: ':warning:'
  attributes:
    links:
    - https://28q.github.io/eezCPLibrary/daily/algorithm/BusyRobotCommands.hpp.html
    - https://github.com/28q/eezCPLibrary/blob/main/daily/algorithm/BusyRobotCommands.hpp
  bundledCode: "#line 2 \"daily/algorithm/BusyRobotCommands.hpp\"\n// https://github.com/28q/eezCPLibrary/blob/main/daily/algorithm/BusyRobotCommands.hpp\
    \ |\n// https://28q.github.io/eezCPLibrary/daily/algorithm/BusyRobotCommands.hpp.html\n\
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
    \        }\n        check(order.size()==p.size());\n    }\n};\n}\n#line 5 \"daily/algorithm/BusyRobotCommands.hpp\"\
    \nnamespace eez::daily {\n// At each request, accept its destination only if stopped.\
    \ All requests score if crossed before the\n// next.\ninline std::vector<bool>\
    \ busy_robot_commands(std::span<const std::uint64_t> time,\n                 \
    \                            std::span<const int> target, int origin = 0) {\n\
    \    using namespace transport_detail;\n    using I = std::int64_t;\n    check(time.size()\
    \ == target.size());\n    for (std::size_t i = 1; i < time.size(); ++i)\n    \
    \    check(time[i - 1] < time[i]);\n    int from = origin, to = origin;\n    U\
    \ since = 0;\n    auto pos = [&](U now) {\n        I d = I(to) - from;\n     \
    \   U dt = std::min(now - since, U(d < 0 ? -d : d));\n        return I(from) +\
    \ (d < 0 ? -I(dt) : I(dt));\n    };\n    std::vector<bool> out;\n    for (std::size_t\
    \ i = 0; i < time.size(); ++i) {\n        I prev = pos(time[i]);\n        if (prev\
    \ == to) {\n            from = to;\n            to = target[i];\n            since\
    \ = time[i];\n        }\n        I end = i + 1 < time.size() ? pos(time[i + 1])\
    \ : to;\n        out.push_back(std::min(prev, end) <= target[i] && target[i] <=\
    \ std::max(prev, end));\n    }\n    return out;\n}\n} // namespace eez::daily\n"
  code: "#pragma once\n// https://github.com/28q/eezCPLibrary/blob/main/daily/algorithm/BusyRobotCommands.hpp\
    \ |\n// https://28q.github.io/eezCPLibrary/daily/algorithm/BusyRobotCommands.hpp.html\n\
    #include \"detail/TransportTree.hpp\"\nnamespace eez::daily {\n// At each request,\
    \ accept its destination only if stopped. All requests score if crossed before\
    \ the\n// next.\ninline std::vector<bool> busy_robot_commands(std::span<const\
    \ std::uint64_t> time,\n                                             std::span<const\
    \ int> target, int origin = 0) {\n    using namespace transport_detail;\n    using\
    \ I = std::int64_t;\n    check(time.size() == target.size());\n    for (std::size_t\
    \ i = 1; i < time.size(); ++i)\n        check(time[i - 1] < time[i]);\n    int\
    \ from = origin, to = origin;\n    U since = 0;\n    auto pos = [&](U now) {\n\
    \        I d = I(to) - from;\n        U dt = std::min(now - since, U(d < 0 ? -d\
    \ : d));\n        return I(from) + (d < 0 ? -I(dt) : I(dt));\n    };\n    std::vector<bool>\
    \ out;\n    for (std::size_t i = 0; i < time.size(); ++i) {\n        I prev =\
    \ pos(time[i]);\n        if (prev == to) {\n            from = to;\n         \
    \   to = target[i];\n            since = time[i];\n        }\n        I end =\
    \ i + 1 < time.size() ? pos(time[i + 1]) : to;\n        out.push_back(std::min(prev,\
    \ end) <= target[i] && target[i] <= std::max(prev, end));\n    }\n    return out;\n\
    }\n} // namespace eez::daily\n"
  dependsOn:
  - daily/algorithm/detail/TransportTree.hpp
  isVerificationFile: false
  path: daily/algorithm/BusyRobotCommands.hpp
  requiredBy:
  - tests/sequence_transport/batch10.cpp
  timestamp: '2026-12-25 02:35:22+09:00'
  verificationStatus: LIBRARY_NO_TESTS
  verifiedWith: []
documentation_of: daily/algorithm/BusyRobotCommands.hpp
layout: document
title: "\u505C\u6B62\u6642\u306E\u307F\u65B0\u76EE\u7684\u5730\u3092\u53D7\u7406\u3059\
  \u308B\u6642\u523B\u4ED8\u304D\u547D\u4EE4\u5217\u306E\u901A\u904E\u5224\u5B9A"
---

## 問題

時刻と目的座標の命令列に対し、ロボットは停止中に限り新しい目的地へ単位速度で走り始める。各命令の座標を次の命令までに通ったか求める。

## API

`busy_robot_commands(time,target,origin=0)` は元の命令順の達成可否列を返す。

時刻は厳密昇順。次の命令時刻ちょうどの通過も成功で、最後の命令には期限がない。無視された命令も通過すれば成功。

## 計算量

N は入力要素数。 時間 $O(N)$、領域 $O(N)$。

## なぜ正しいか

採用済み目的地と出発時刻から任意のイベント時刻の位置が直接計算できる。連続するイベント間では単調に移動するので、両端の間に命令座標があることが達成と同値。

## 使用例

{% raw %}
~~~cpp
#include "daily/algorithm/BusyRobotCommands.hpp"
#include <cassert>
int main() {
    using namespace eez::daily;
    auto a=busy_robot_commands(std::vector<std::uint64_t>{1,2},std::vector<int>{4,2}); assert(!a[0] && a[1]);
}
~~~
{% endraw %}
