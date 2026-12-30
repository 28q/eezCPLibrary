---
data:
  _extendedDependsOn:
  - icon: ':warning:'
    path: daily/algorithm/detail/TransportTree.hpp
    title: daily/algorithm/detail/TransportTree.hpp
  _extendedRequiredBy:
  - icon: ':warning:'
    path: tests/sequence_transport/batch08.cpp
    title: tests/sequence_transport/batch08.cpp
  _extendedVerifiedWith: []
  _isVerificationFailed: false
  _pathExtension: hpp
  _verificationStatusIcon: ':warning:'
  attributes:
    links:
    - https://28q.github.io/eezCPLibrary/daily/algorithm/RaceCarCommands.hpp.html
    - https://github.com/28q/eezCPLibrary/blob/main/daily/algorithm/RaceCarCommands.hpp
  bundledCode: "#line 2 \"daily/algorithm/RaceCarCommands.hpp\"\n// https://github.com/28q/eezCPLibrary/blob/main/daily/algorithm/RaceCarCommands.hpp\
    \ |\n// https://28q.github.io/eezCPLibrary/daily/algorithm/RaceCarCommands.hpp.html\n\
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
    \        }\n        check(order.size()==p.size());\n    }\n};\n}\n#line 5 \"daily/algorithm/RaceCarCommands.hpp\"\
    \n#include <string>\n#include <bit>\n#include <functional>\nnamespace eez::daily\
    \ {\n// From (0,+1), A advances by speed and doubles it; R stays and resets speed\
    \ to +/-1 opposite its sign.\ninline std::string race_car_commands(int target,\
    \ int bound = 200000) {\n    using namespace transport_detail;\n    check(target\
    \ >= 0 && bound >= 0);\n    if (target > bound || target > 2000000)\n        throw\
    \ std::length_error(\"race car target\");\n    struct Cell {\n        int cost\
    \ = 0, m = -2;\n    };\n    std::vector<Cell> dp(target + 1);\n    for (int t\
    \ = 1; t <= target; ++t) {\n        int k = std::bit_width(unsigned(t)), full\
    \ = (1 << k) - 1;\n        if (full == t) {\n            dp[t] = {k, -2};\n  \
    \          continue;\n        }\n        dp[t] = {k + 1 + dp[full - t].cost, -1};\n\
    \        for (int m = 0; m < k - 1; ++m) {\n            int rem = t - ((1 << (k\
    \ - 1)) - (1 << m));\n            int cost = k - 1 + 1 + m + 1 + dp[rem].cost;\n\
    \            if (cost < dp[t].cost)\n                dp[t] = {cost, m};\n    \
    \    }\n    }\n    std::string ans;\n    int t = target;\n    while (t) {\n  \
    \      int k = std::bit_width(unsigned(t)), m = dp[t].m;\n        if (m == -2)\
    \ {\n            ans.append(k, 'A');\n            break;\n        }\n        if\
    \ (m == -1) {\n            ans.append(k, 'A');\n            ans += 'R';\n    \
    \        t = (1 << k) - 1 - t;\n        } else {\n            ans.append(k - 1,\
    \ 'A');\n            ans += 'R';\n            ans.append(m, 'A');\n          \
    \  ans += 'R';\n            t -= (1 << (k - 1)) - (1 << m);\n        }\n    }\n\
    \    return ans;\n}\n} // namespace eez::daily\n"
  code: "#pragma once\n// https://github.com/28q/eezCPLibrary/blob/main/daily/algorithm/RaceCarCommands.hpp\
    \ |\n// https://28q.github.io/eezCPLibrary/daily/algorithm/RaceCarCommands.hpp.html\n\
    #include \"detail/TransportTree.hpp\"\n#include <string>\n#include <bit>\n#include\
    \ <functional>\nnamespace eez::daily {\n// From (0,+1), A advances by speed and\
    \ doubles it; R stays and resets speed to +/-1 opposite its sign.\ninline std::string\
    \ race_car_commands(int target, int bound = 200000) {\n    using namespace transport_detail;\n\
    \    check(target >= 0 && bound >= 0);\n    if (target > bound || target > 2000000)\n\
    \        throw std::length_error(\"race car target\");\n    struct Cell {\n  \
    \      int cost = 0, m = -2;\n    };\n    std::vector<Cell> dp(target + 1);\n\
    \    for (int t = 1; t <= target; ++t) {\n        int k = std::bit_width(unsigned(t)),\
    \ full = (1 << k) - 1;\n        if (full == t) {\n            dp[t] = {k, -2};\n\
    \            continue;\n        }\n        dp[t] = {k + 1 + dp[full - t].cost,\
    \ -1};\n        for (int m = 0; m < k - 1; ++m) {\n            int rem = t - ((1\
    \ << (k - 1)) - (1 << m));\n            int cost = k - 1 + 1 + m + 1 + dp[rem].cost;\n\
    \            if (cost < dp[t].cost)\n                dp[t] = {cost, m};\n    \
    \    }\n    }\n    std::string ans;\n    int t = target;\n    while (t) {\n  \
    \      int k = std::bit_width(unsigned(t)), m = dp[t].m;\n        if (m == -2)\
    \ {\n            ans.append(k, 'A');\n            break;\n        }\n        if\
    \ (m == -1) {\n            ans.append(k, 'A');\n            ans += 'R';\n    \
    \        t = (1 << k) - 1 - t;\n        } else {\n            ans.append(k - 1,\
    \ 'A');\n            ans += 'R';\n            ans.append(m, 'A');\n          \
    \  ans += 'R';\n            t -= (1 << (k - 1)) - (1 << m);\n        }\n    }\n\
    \    return ans;\n}\n} // namespace eez::daily\n"
  dependsOn:
  - daily/algorithm/detail/TransportTree.hpp
  isVerificationFile: false
  path: daily/algorithm/RaceCarCommands.hpp
  requiredBy:
  - tests/sequence_transport/batch08.cpp
  timestamp: '2026-12-25 02:28:04+09:00'
  verificationStatus: LIBRARY_NO_TESTS
  verifiedWith: []
documentation_of: daily/algorithm/RaceCarCommands.hpp
layout: document
title: "\u4F4D\u7F6E\u306B\u901F\u5EA6\u52A0\u7B97\u3057\u901F\u5EA6\u3092\u500D\u5897\
  \u30FB\u5358\u4F4D\u901F\u5EA6\u3078\u53CD\u8EE2\u3059\u308B\u6700\u77ED\u547D\u4EE4\
  \u5217"
---

## 問題

座標0・速度+1の車で、速度分進んで倍速にする A、向きを反転して単位速度に戻す R だけで目標へ着く最短命令列を求める。

## API

`race_car_commands(target,bound=200000)` は最短コマンド文字列を返す。

非負整数目標。指定上限または200万を超えれば length_error。速度だけ反転する操作ではない。

## 計算量

T は目標座標。 時間 $O(T\log(T+2))$、領域 $O(T)$。

## なぜ正しいか

連続 k 回の加速で位置は 2^k−1。目標を初めて越す桁で反転して残りを鏡映する候補と、一つ前の桁で反転して短く戻り再び反転する候補を比較する標準の距離DPを用いる。

## 使用例

{% raw %}
~~~cpp
#include "daily/algorithm/RaceCarCommands.hpp"
#include <cassert>
int main() {
    using namespace eez::daily;
    auto s=race_car_commands(3); assert(s=="AA");
}
~~~
{% endraw %}
