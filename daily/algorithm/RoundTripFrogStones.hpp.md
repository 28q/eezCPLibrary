---
data:
  _extendedDependsOn:
  - icon: ':warning:'
    path: daily/algorithm/detail/TransportTree.hpp
    title: daily/algorithm/detail/TransportTree.hpp
  _extendedRequiredBy:
  - icon: ':warning:'
    path: tests/sequence_transport/batch05.cpp
    title: tests/sequence_transport/batch05.cpp
  _extendedVerifiedWith: []
  _isVerificationFailed: false
  _pathExtension: hpp
  _verificationStatusIcon: ':warning:'
  attributes:
    links:
    - https://28q.github.io/eezCPLibrary/daily/algorithm/RoundTripFrogStones.hpp.html
    - https://github.com/28q/eezCPLibrary/blob/main/daily/algorithm/RoundTripFrogStones.hpp
  bundledCode: "#line 2 \"daily/algorithm/RoundTripFrogStones.hpp\"\n            \
    \ // https://github.com/28q/eezCPLibrary/blob/main/daily/algorithm/RoundTripFrogStones.hpp\n\
    // https://28q.github.io/eezCPLibrary/daily/algorithm/RoundTripFrogStones.hpp.html\n\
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
    \        }\n        check(order.size()==p.size());\n    }\n};\n}\n#line 5 \"daily/algorithm/RoundTripFrogStones.hpp\"\
    \nnamespace eez::daily {\nstruct RoundTripFrogPlan {\n    std::uint64_t max_jump;\n\
    \    std::vector<int> itinerary;\n};\n// Travel between both endpoints and return;\
    \ an interior stone can be visited only once.\ninline RoundTripFrogPlan round_trip_frog_stones(std::span<const\
    \ std::int32_t> x) {\n    using namespace transport_detail;\n    int n = size(x.size());\n\
    \    check(n > 0);\n    for (int i = 1; i < n; ++i)\n        check(x[i - 1] <\
    \ x[i]);\n    RoundTripFrogPlan ans{0, {0}};\n    if (n == 1)\n        return\
    \ ans;\n    for (std::size_t i = 2; i + 1 < x.size(); i += 2)\n        ans.itinerary.push_back(int(i));\n\
    \    ans.itinerary.push_back(n - 1);\n    for (int i = (n - 2) % 2 == 1 ? n -\
    \ 2 : n - 3; i >= 1; i -= 2)\n        ans.itinerary.push_back(i);\n    ans.itinerary.push_back(0);\n\
    \    for (std::size_t j = 1; j < ans.itinerary.size(); ++j) {\n        auto d\
    \ = std::int64_t(x[ans.itinerary[j]]) - x[ans.itinerary[j - 1]];\n        ans.max_jump\
    \ = std::max(ans.max_jump, U(std::max(d, -d)));\n    }\n    return ans;\n}\n}\
    \ // namespace eez::daily\n"
  code: "#pragma once // eez CP Library:\n             // https://github.com/28q/eezCPLibrary/blob/main/daily/algorithm/RoundTripFrogStones.hpp\n\
    // https://28q.github.io/eezCPLibrary/daily/algorithm/RoundTripFrogStones.hpp.html\n\
    #include \"detail/TransportTree.hpp\"\nnamespace eez::daily {\nstruct RoundTripFrogPlan\
    \ {\n    std::uint64_t max_jump;\n    std::vector<int> itinerary;\n};\n// Travel\
    \ between both endpoints and return; an interior stone can be visited only once.\n\
    inline RoundTripFrogPlan round_trip_frog_stones(std::span<const std::int32_t>\
    \ x) {\n    using namespace transport_detail;\n    int n = size(x.size());\n \
    \   check(n > 0);\n    for (int i = 1; i < n; ++i)\n        check(x[i - 1] < x[i]);\n\
    \    RoundTripFrogPlan ans{0, {0}};\n    if (n == 1)\n        return ans;\n  \
    \  for (std::size_t i = 2; i + 1 < x.size(); i += 2)\n        ans.itinerary.push_back(int(i));\n\
    \    ans.itinerary.push_back(n - 1);\n    for (int i = (n - 2) % 2 == 1 ? n -\
    \ 2 : n - 3; i >= 1; i -= 2)\n        ans.itinerary.push_back(i);\n    ans.itinerary.push_back(0);\n\
    \    for (std::size_t j = 1; j < ans.itinerary.size(); ++j) {\n        auto d\
    \ = std::int64_t(x[ans.itinerary[j]]) - x[ans.itinerary[j - 1]];\n        ans.max_jump\
    \ = std::max(ans.max_jump, U(std::max(d, -d)));\n    }\n    return ans;\n}\n}\
    \ // namespace eez::daily\n"
  dependsOn:
  - daily/algorithm/detail/TransportTree.hpp
  isVerificationFile: false
  path: daily/algorithm/RoundTripFrogStones.hpp
  requiredBy:
  - tests/sequence_transport/batch05.cpp
  timestamp: '2026-12-25 02:14:43+09:00'
  verificationStatus: LIBRARY_NO_TESTS
  verifiedWith: []
documentation_of: daily/algorithm/RoundTripFrogStones.hpp
layout: document
title: "\u4E00\u6B21\u5143\u70B9\u306E\u91CD\u8907\u8A2A\u554F\u7981\u6B62\u5F80\u5FA9\
  \u306B\u304A\u3051\u308B\u6700\u5927\u8DF3\u8E8D\u8DDD\u96E2\u6700\u5C0F\u5316"
---

## 問題

順に並んだ石の座標が与えられる。左端から右端へ行き左端へ戻る過程で各中継石は高々1度だけ使えるとき、必要な最大跳躍距離を最小にする。

## API

`round_trip_frog_stones(x)` は最小の最大跳躍距離・往復の石番号列を返す。

x は空でない狭義昇順の int32_t 列。石が1つなら0。最適経路は全ての石を高々1回（左端だけ往復）使う。

## 計算量

N は入力要素数。 時間 $O(N)$、領域 $O(N)$。

## なぜ正しいか

3つ連続する石を考える。中央の石は往路・復路の片方にしか使えず、他方は外側の石の間隔以上を一度に跳ぶ必要がある。中継石を1つおきに往路・復路へ分配すると、全区間でこの下界の最大値以下の跳躍だけで足りる。

## 使用例

{% raw %}
~~~cpp
#include "daily/algorithm/RoundTripFrogStones.hpp"
#include <cassert>
int main() {
    using namespace eez::daily;
    std::vector<std::int32_t> x{0,2,5,6,7};
    auto s=round_trip_frog_stones(x);assert(s.max_jump==5);
}
~~~
{% endraw %}
