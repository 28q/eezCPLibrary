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
    - https://28q.github.io/eezCPLibrary/daily/algorithm/SunChargeWalk.hpp.html
    - https://github.com/28q/eezCPLibrary/blob/main/daily/algorithm/SunChargeWalk.hpp
  bundledCode: "#line 2 \"daily/algorithm/SunChargeWalk.hpp\"\n// https://github.com/28q/eezCPLibrary/blob/main/daily/algorithm/SunChargeWalk.hpp\
    \ |\n// https://28q.github.io/eezCPLibrary/daily/algorithm/SunChargeWalk.hpp.html\n\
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
    \        }\n        check(order.size()==p.size());\n    }\n};\n}\n#line 5 \"daily/algorithm/SunChargeWalk.hpp\"\
    \nnamespace eez::daily {\nstruct SunChargePlan {\n    int reached;\n    std::vector<bool>\
    \ use_battery;\n};\ninline SunChargePlan sun_charge_walk(std::span<const int>\
    \ sun, std::uint64_t battery,\n                                     std::uint64_t\
    \ maxcharge) {\n    using namespace transport_detail;\n    bits(sun);\n    size(sun.size());\n\
    \    U acc = maxcharge;\n    SunChargePlan ans{0, {}};\n    for (int bright :\
    \ sun) {\n        bool b = false;\n        if (bright && battery && acc < maxcharge)\
    \ {\n            b = true;\n            --battery;\n            ++acc;\n     \
    \   } else if (acc)\n            --acc;\n        else if (battery) {\n       \
    \     b = true;\n            --battery;\n        } else\n            break;\n\
    \        ans.use_battery.push_back(b);\n        ++ans.reached;\n    }\n    return\
    \ ans;\n}\n} // namespace eez::daily\n"
  code: "#pragma once\n// https://github.com/28q/eezCPLibrary/blob/main/daily/algorithm/SunChargeWalk.hpp\
    \ |\n// https://28q.github.io/eezCPLibrary/daily/algorithm/SunChargeWalk.hpp.html\n\
    #include \"detail/TransportTree.hpp\"\nnamespace eez::daily {\nstruct SunChargePlan\
    \ {\n    int reached;\n    std::vector<bool> use_battery;\n};\ninline SunChargePlan\
    \ sun_charge_walk(std::span<const int> sun, std::uint64_t battery,\n         \
    \                            std::uint64_t maxcharge) {\n    using namespace transport_detail;\n\
    \    bits(sun);\n    size(sun.size());\n    U acc = maxcharge;\n    SunChargePlan\
    \ ans{0, {}};\n    for (int bright : sun) {\n        bool b = false;\n       \
    \ if (bright && battery && acc < maxcharge) {\n            b = true;\n       \
    \     --battery;\n            ++acc;\n        } else if (acc)\n            --acc;\n\
    \        else if (battery) {\n            b = true;\n            --battery;\n\
    \        } else\n            break;\n        ans.use_battery.push_back(b);\n \
    \       ++ans.reached;\n    }\n    return ans;\n}\n} // namespace eez::daily\n"
  dependsOn:
  - daily/algorithm/detail/TransportTree.hpp
  isVerificationFile: false
  path: daily/algorithm/SunChargeWalk.hpp
  requiredBy:
  - tests/sequence_transport/batch10.cpp
  timestamp: '2026-12-25 02:35:22+09:00'
  verificationStatus: LIBRARY_NO_TESTS
  verifiedWith: []
documentation_of: daily/algorithm/SunChargeWalk.hpp
layout: document
title: "\u4E8C\u7A2E\u985E\u306E\u6B8B\u91CF\u3068\u6761\u4EF6\u4ED8\u304D\u7247\u5074\
  \u56DE\u5FA9\u306B\u3088\u308B\u6700\u5927\u79FB\u52D5\u9577"
---

## 問題

晴天・曇天の道と使い捨て電池・満充電の蓄電池から、各地点で1単位を使って進む。晴天で使い捨て電池を使えば蓄電池が1回復する。

## API

`sun_charge_walk(sun,battery,maxcharge)` は最大進行距離と、各歩で使い捨て電池を使ったかの列を返す。

蓄電池の容量を超える充電は失われる。進行順は固定。

## 計算量

N は入力要素数。 時間 $O(N)$、領域 $O(N)$。

## なぜ正しいか

晴天で蓄電池に空きがあるときに使い捨て電池を使えば、1歩分の消費を充電で補える。それ以外では蓄電池を先に使って次の充電余地と、より柔軟な使い捨て電池を残す。

## 使用例

{% raw %}
~~~cpp
#include "daily/algorithm/SunChargeWalk.hpp"
#include <cassert>
int main() {
    using namespace eez::daily;
    auto p=sun_charge_walk(std::vector<int>{0,1,0},1,1); assert(p.reached==3);
}
~~~
{% endraw %}
