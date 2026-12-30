---
data:
  _extendedDependsOn:
  - icon: ':warning:'
    path: daily/algorithm/detail/TransportTree.hpp
    title: daily/algorithm/detail/TransportTree.hpp
  _extendedRequiredBy:
  - icon: ':warning:'
    path: tests/sequence_transport/batch03.cpp
    title: tests/sequence_transport/batch03.cpp
  _extendedVerifiedWith: []
  _isVerificationFailed: false
  _pathExtension: hpp
  _verificationStatusIcon: ':warning:'
  attributes:
    links:
    - https://28q.github.io/eezCPLibrary/daily/algorithm/CarFleetMergeTimes.hpp.html
    - https://github.com/28q/eezCPLibrary/blob/main/daily/algorithm/CarFleetMergeTimes.hpp
  bundledCode: "#line 2 \"daily/algorithm/CarFleetMergeTimes.hpp\"\n             //\
    \ https://github.com/28q/eezCPLibrary/blob/main/daily/algorithm/CarFleetMergeTimes.hpp\n\
    // https://28q.github.io/eezCPLibrary/daily/algorithm/CarFleetMergeTimes.hpp.html\n\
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
    \        }\n        check(order.size()==p.size());\n    }\n};\n}\n#line 5 \"daily/algorithm/CarFleetMergeTimes.hpp\"\
    \n#include <optional>\n#include <numeric>\nnamespace eez::daily {\nstruct FleetContact\
    \ {\n    std::uint64_t numerator, denominator;\n};\n// A rear car catching the\
    \ fleet ahead joins it at the lead speed. Sorted starting positions.\ninline std::vector<std::optional<FleetContact>>\n\
    car_fleet_merge_times(std::span<const std::int32_t> pos, std::span<const std::uint32_t>\
    \ speed) {\n    using namespace transport_detail;\n    check(pos.size() == speed.size());\n\
    \    int n = size(pos.size());\n    for (int i = 1; i < n; ++i)\n        check(pos[i\
    \ - 1] < pos[i]);\n    std::vector<std::optional<FleetContact>> ans(n);\n    std::vector<int>\
    \ hull;\n    for (int i = n; i--;) {\n        while (!hull.empty()) {\n      \
    \      int j = hull.back();\n            if (speed[i] > speed[j]) {\n        \
    \        U dx = U(std::int64_t(pos[j]) - pos[i]), dv = U(speed[i]) - speed[j];\n\
    \                if (!ans[j] || dx * ans[j]->denominator <= dv * ans[j]->numerator)\
    \ {\n                    U g = std::gcd(dx, dv);\n                    ans[i] =\
    \ FleetContact{dx / g, dv / g};\n                    break;\n                }\n\
    \            }\n            hull.pop_back();\n        }\n        hull.push_back(i);\n\
    \    }\n    return ans;\n}\n} // namespace eez::daily\n"
  code: "#pragma once // eez CP Library:\n             // https://github.com/28q/eezCPLibrary/blob/main/daily/algorithm/CarFleetMergeTimes.hpp\n\
    // https://28q.github.io/eezCPLibrary/daily/algorithm/CarFleetMergeTimes.hpp.html\n\
    #include \"detail/TransportTree.hpp\"\n#include <optional>\n#include <numeric>\n\
    namespace eez::daily {\nstruct FleetContact {\n    std::uint64_t numerator, denominator;\n\
    };\n// A rear car catching the fleet ahead joins it at the lead speed. Sorted\
    \ starting positions.\ninline std::vector<std::optional<FleetContact>>\ncar_fleet_merge_times(std::span<const\
    \ std::int32_t> pos, std::span<const std::uint32_t> speed) {\n    using namespace\
    \ transport_detail;\n    check(pos.size() == speed.size());\n    int n = size(pos.size());\n\
    \    for (int i = 1; i < n; ++i)\n        check(pos[i - 1] < pos[i]);\n    std::vector<std::optional<FleetContact>>\
    \ ans(n);\n    std::vector<int> hull;\n    for (int i = n; i--;) {\n        while\
    \ (!hull.empty()) {\n            int j = hull.back();\n            if (speed[i]\
    \ > speed[j]) {\n                U dx = U(std::int64_t(pos[j]) - pos[i]), dv =\
    \ U(speed[i]) - speed[j];\n                if (!ans[j] || dx * ans[j]->denominator\
    \ <= dv * ans[j]->numerator) {\n                    U g = std::gcd(dx, dv);\n\
    \                    ans[i] = FleetContact{dx / g, dv / g};\n                \
    \    break;\n                }\n            }\n            hull.pop_back();\n\
    \        }\n        hull.push_back(i);\n    }\n    return ans;\n}\n} // namespace\
    \ eez::daily\n"
  dependsOn:
  - daily/algorithm/detail/TransportTree.hpp
  isVerificationFile: false
  path: daily/algorithm/CarFleetMergeTimes.hpp
  requiredBy:
  - tests/sequence_transport/batch03.cpp
  timestamp: '2026-12-25 02:14:43+09:00'
  verificationStatus: LIBRARY_NO_TESTS
  verifiedWith: []
documentation_of: daily/algorithm/CarFleetMergeTimes.hpp
layout: document
title: "\u540C\u65B9\u5411\u306E\u7B49\u901F\u70B9\u5217\u3067\u524D\u65B9\u70B9\u306B\
  \u8FFD\u3044\u3064\u304F\u6700\u521D\u306E\u6642\u523B"
---

## 問題

位置順に並んだ車の位置と速度が与えられる。追いついた車は前車列と同じ速度になるとき、各車自身が前車列に合流する最初の時刻を求める。

## API

`car_fleet_merge_times(pos,speed)` は各車の初回合流時刻（既約分数）または接触なしを返す。

位置は int32_t の狭義昇順、速度は uint32_t（0も可）。後ろから追いつかれただけではその車の合流と数えない。追いつかない車は nullopt。時刻比較に浮動小数点を使わない。

## 計算量

N は入力要素数。 時間 $O(N)$、領域 $O(N)$。

## なぜ正しいか

右から車を調べ、前方の候補がさらに前へ合流する時刻より遅くしかその候補へ追いつけないなら、その候補を捨てる。より前の車列の軌道だけで以後の位置が決まるためである。各候補の追加・削除は1回ずつ。

## 使用例

{% raw %}
~~~cpp
#include "daily/algorithm/CarFleetMergeTimes.hpp"
#include <cassert>
int main() {
    using namespace eez::daily;
    std::vector<std::int32_t> p{1,4,6}; std::vector<std::uint32_t> v{4,2,2};
    auto t=car_fleet_merge_times(p,v);assert(t[0] && t[0]->numerator==3 && t[0]->denominator==2 && !t[1]);
}
~~~
{% endraw %}
