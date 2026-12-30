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
    - https://28q.github.io/eezCPLibrary/daily/algorithm/PortalDieRoute.hpp.html
    - https://github.com/28q/eezCPLibrary/blob/main/daily/algorithm/PortalDieRoute.hpp
  bundledCode: "#line 2 \"daily/algorithm/PortalDieRoute.hpp\"\n             // https://github.com/28q/eezCPLibrary/blob/main/daily/algorithm/PortalDieRoute.hpp\n\
    // https://28q.github.io/eezCPLibrary/daily/algorithm/PortalDieRoute.hpp.html\n\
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
    \        }\n        check(order.size()==p.size());\n    }\n};\n}\n#line 5 \"daily/algorithm/PortalDieRoute.hpp\"\
    \n#include <optional>\n#include <numeric>\nnamespace eez::daily {\n// Choose a\
    \ roll 1..die, do not overshoot, then follow all forced portals. Cyclic landings\
    \ are traps.\ninline std::optional<std::vector<int>> portal_die_route(std::span<const\
    \ int> portal, int die) {\n    using namespace transport_detail;\n    int n =\
    \ size(portal.size());\n    check(n > 0 && die >= 0 && portal[n - 1] == -1);\n\
    \    if (n == std::numeric_limits<int>::max())\n        throw std::length_error(\"\
    portal board\");\n    for (int j : portal)\n        check(j >= -1 && j < n);\n\
    \    std::vector<char> color(n);\n    std::vector<int> stop(n, -1), next(std::size_t(n)\
    \ + 1);\n    std::iota(next.begin(), next.end(), 0);\n    auto find = [&](int\
    \ v) {\n        while (v != next[v]) {\n            next[v] = next[next[v]];\n\
    \            v = next[v];\n        }\n        return v;\n    };\n    for (int\
    \ i = 0; i < n; ++i)\n        if (!color[i]) {\n            int v = i;\n     \
    \       std::vector<int> chain;\n            while (!color[v]) {\n           \
    \     color[v] = 1;\n                chain.push_back(v);\n                if (portal[v]\
    \ < 0)\n                    break;\n                v = portal[v];\n         \
    \   }\n            int goal = portal[v] < 0 ? v : color[v] == 2 ? stop[v] : -1;\n\
    \            for (int u : chain) {\n                stop[u] = goal;\n        \
    \        color[u] = 2;\n            }\n        }\n    std::vector<int> queue{0},\
    \ par(n, -1), roll(n);\n    par[0] = 0;\n    for (std::size_t z = 0; z < queue.size()\
    \ && par[n - 1] < 0; ++z) {\n        int u = queue[z];\n        const int end\
    \ = u + std::min(die, n - 1 - u);\n        for (int raw = find(u + 1); raw <=\
    \ end; raw = find(raw)) {\n            int v = stop[raw];\n            next[raw]\
    \ = find(raw + 1);\n            if (v >= 0 && par[v] < 0) {\n                par[v]\
    \ = u;\n                roll[v] = raw - u;\n                queue.push_back(v);\n\
    \            }\n        }\n    }\n    if (par[n - 1] < 0)\n        return std::nullopt;\n\
    \    std::vector<int> ans;\n    for (int z = n - 1; z; z = par[z])\n        ans.push_back(roll[z]);\n\
    \    std::reverse(ans.begin(), ans.end());\n    return ans;\n}\n} // namespace\
    \ eez::daily\n"
  code: "#pragma once // eez CP Library:\n             // https://github.com/28q/eezCPLibrary/blob/main/daily/algorithm/PortalDieRoute.hpp\n\
    // https://28q.github.io/eezCPLibrary/daily/algorithm/PortalDieRoute.hpp.html\n\
    #include \"detail/TransportTree.hpp\"\n#include <optional>\n#include <numeric>\n\
    namespace eez::daily {\n// Choose a roll 1..die, do not overshoot, then follow\
    \ all forced portals. Cyclic landings are traps.\ninline std::optional<std::vector<int>>\
    \ portal_die_route(std::span<const int> portal, int die) {\n    using namespace\
    \ transport_detail;\n    int n = size(portal.size());\n    check(n > 0 && die\
    \ >= 0 && portal[n - 1] == -1);\n    if (n == std::numeric_limits<int>::max())\n\
    \        throw std::length_error(\"portal board\");\n    for (int j : portal)\n\
    \        check(j >= -1 && j < n);\n    std::vector<char> color(n);\n    std::vector<int>\
    \ stop(n, -1), next(std::size_t(n) + 1);\n    std::iota(next.begin(), next.end(),\
    \ 0);\n    auto find = [&](int v) {\n        while (v != next[v]) {\n        \
    \    next[v] = next[next[v]];\n            v = next[v];\n        }\n        return\
    \ v;\n    };\n    for (int i = 0; i < n; ++i)\n        if (!color[i]) {\n    \
    \        int v = i;\n            std::vector<int> chain;\n            while (!color[v])\
    \ {\n                color[v] = 1;\n                chain.push_back(v);\n    \
    \            if (portal[v] < 0)\n                    break;\n                v\
    \ = portal[v];\n            }\n            int goal = portal[v] < 0 ? v : color[v]\
    \ == 2 ? stop[v] : -1;\n            for (int u : chain) {\n                stop[u]\
    \ = goal;\n                color[u] = 2;\n            }\n        }\n    std::vector<int>\
    \ queue{0}, par(n, -1), roll(n);\n    par[0] = 0;\n    for (std::size_t z = 0;\
    \ z < queue.size() && par[n - 1] < 0; ++z) {\n        int u = queue[z];\n    \
    \    const int end = u + std::min(die, n - 1 - u);\n        for (int raw = find(u\
    \ + 1); raw <= end; raw = find(raw)) {\n            int v = stop[raw];\n     \
    \       next[raw] = find(raw + 1);\n            if (v >= 0 && par[v] < 0) {\n\
    \                par[v] = u;\n                roll[v] = raw - u;\n           \
    \     queue.push_back(v);\n            }\n        }\n    }\n    if (par[n - 1]\
    \ < 0)\n        return std::nullopt;\n    std::vector<int> ans;\n    for (int\
    \ z = n - 1; z; z = par[z])\n        ans.push_back(roll[z]);\n    std::reverse(ans.begin(),\
    \ ans.end());\n    return ans;\n}\n} // namespace eez::daily\n"
  dependsOn:
  - daily/algorithm/detail/TransportTree.hpp
  isVerificationFile: false
  path: daily/algorithm/PortalDieRoute.hpp
  requiredBy:
  - tests/sequence_transport/batch05.cpp
  timestamp: '2026-12-25 02:14:43+09:00'
  verificationStatus: LIBRARY_NO_TESTS
  verifiedWith: []
documentation_of: daily/algorithm/PortalDieRoute.hpp
layout: document
title: "\u5F37\u5236\u9077\u79FB\u4ED8\u304D\u4E00\u6B21\u5143\u70B9\u5217\u3067\u4E0A\
  \u9650 D \u306E\u4EFB\u610F\u52A0\u7B97\u3092\u4F7F\u3046\u6700\u5C11\u624B\u9806"
---

## 問題

直線の盤、各マスの強制ワープ先、出目の最大値 $D$ が与えられる。1から $D$ の任意の目を選んで進み、ワープが尽きるまで移る操作で終点への最少手順を求める。

## API

`portal_die_route(portal,die)` は最少手数の出目列、または不可能を返す。

−1はワープなし。0番から開始し、最初の出目より前にはワープしない。盤外に出る目は選べない。終点はワープなし、途中のワープ閉路は罠。始点が終点なら空手順。

## 計算量

N は入力要素数。 時間 $O(N\log N)$、領域 $O(N)$。

## なぜ正しいか

まず全着地マスのワープ連鎖をまとめ、終端または罠を記録する。幅優先探索で各出目の着地範囲を処理する際、一度検査した着地マスはどの出発点でも同じ終端になる。後継集合から外して以後は飛ばし、出目数の全列挙を避ける。

## 使用例

{% raw %}
~~~cpp
#include "daily/algorithm/PortalDieRoute.hpp"
#include <cassert>
int main() {
    using namespace eez::daily;
    std::vector<int> board{-1,3,-1,-1};auto s=portal_die_route(board,1);
    assert(s && *s==std::vector<int>{1});
}
~~~
{% endraw %}
