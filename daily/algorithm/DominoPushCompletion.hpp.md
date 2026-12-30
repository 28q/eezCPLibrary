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
    - https://28q.github.io/eezCPLibrary/daily/algorithm/DominoPushCompletion.hpp.html
    - https://github.com/28q/eezCPLibrary/blob/main/daily/algorithm/DominoPushCompletion.hpp
  bundledCode: "#line 2 \"daily/algorithm/DominoPushCompletion.hpp\"\n           \
    \  // https://github.com/28q/eezCPLibrary/blob/main/daily/algorithm/DominoPushCompletion.hpp\n\
    // https://28q.github.io/eezCPLibrary/daily/algorithm/DominoPushCompletion.hpp.html\n\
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
    \        }\n        check(order.size()==p.size());\n    }\n};\n}\n#line 5 \"daily/algorithm/DominoPushCompletion.hpp\"\
    \n#include <optional>\n#include <string>\n#include <string_view>\nnamespace eez::daily\
    \ {\nstruct DominoPushPlan {\n    int extra;\n    std::string initial;\n};\n//\
    \ Add simultaneous initial L/R pushes to reach the specified final configuration.\n\
    inline std::optional<DominoPushPlan> domino_push_completion(std::string_view fixed,\n\
    \                                                            std::string_view\
    \ q) {\n    using namespace transport_detail;\n    check(fixed.size() == q.size());\n\
    \    if (q.size() > std::size_t(std::numeric_limits<int>::max() - 2))\n      \
    \  throw std::length_error(\"domino line\");\n    int n = static_cast<int>(q.size());\n\
    \    std::vector<int> ls(n + 1), rs(n + 1), forced(n + 1);\n    for (int i = 0;\
    \ i < n; ++i) {\n        auto valid = [](char x) { return x == '.' || x == 'L'\
    \ || x == 'R'; };\n        check(valid(q[i]) && valid(fixed[i]));\n        if\
    \ (fixed[i] != '.' && fixed[i] != q[i])\n            return std::nullopt;\n  \
    \      ls[i + 1] = ls[i] + (q[i] == 'L');\n        rs[i + 1] = rs[i] + (q[i] ==\
    \ 'R');\n        forced[i + 1] = forced[i] + (fixed[i] != '.');\n    }\n    auto\
    \ gap = [&](int i, int j) {\n        int l = i + 1, r = j;\n        if (forced[r]\
    \ != forced[l])\n            return false;\n        char a = i == -1 ? 'L' : q[i],\
    \ b = j == n ? 'R' : q[j];\n        int len = r - l;\n        int lc = ls[r] -\
    \ ls[l], rc = rs[r] - rs[l];\n        if (a == 'L' && b == 'R')\n            return\
    \ lc + rc == 0;\n        if (a == b)\n            return (a == 'L' ? lc : rc)\
    \ == len;\n        int h = len / 2;\n        return rs[l + h] - rs[l] == h &&\
    \ ls[r] - ls[r - h] == h && (!(len % 2) || q[l + h] == '.');\n    };\n    const\
    \ int inf = n + 1;\n    std::vector<int> dp(n + 2, inf), prev(n + 2);\n    dp[0]\
    \ = 0;\n    for (int j = 0; j <= n; ++j)\n        if (j == n || q[j] != '.')\n\
    \            for (int i = -1; i < j; ++i)\n                if (dp[i + 1] != inf)\
    \ {\n                    int cost = dp[i + 1] + (j != n && fixed[j] == '.');\n\
    \                    if (cost < dp[j + 1] && gap(i, j)) {\n                  \
    \      dp[j + 1] = cost;\n                        prev[j + 1] = i;\n         \
    \           }\n                }\n    if (dp[n + 1] == inf)\n        return std::nullopt;\n\
    \    DominoPushPlan out{dp[n + 1], std::string(fixed)};\n    for (int i = prev[n\
    \ + 1]; i >= 0; i = prev[i + 1])\n        out.initial[i] = q[i];\n    return out;\n\
    }\n} // namespace eez::daily\n"
  code: "#pragma once // eez CP Library:\n             // https://github.com/28q/eezCPLibrary/blob/main/daily/algorithm/DominoPushCompletion.hpp\n\
    // https://28q.github.io/eezCPLibrary/daily/algorithm/DominoPushCompletion.hpp.html\n\
    #include \"detail/TransportTree.hpp\"\n#include <optional>\n#include <string>\n\
    #include <string_view>\nnamespace eez::daily {\nstruct DominoPushPlan {\n    int\
    \ extra;\n    std::string initial;\n};\n// Add simultaneous initial L/R pushes\
    \ to reach the specified final configuration.\ninline std::optional<DominoPushPlan>\
    \ domino_push_completion(std::string_view fixed,\n                           \
    \                                 std::string_view q) {\n    using namespace transport_detail;\n\
    \    check(fixed.size() == q.size());\n    if (q.size() > std::size_t(std::numeric_limits<int>::max()\
    \ - 2))\n        throw std::length_error(\"domino line\");\n    int n = static_cast<int>(q.size());\n\
    \    std::vector<int> ls(n + 1), rs(n + 1), forced(n + 1);\n    for (int i = 0;\
    \ i < n; ++i) {\n        auto valid = [](char x) { return x == '.' || x == 'L'\
    \ || x == 'R'; };\n        check(valid(q[i]) && valid(fixed[i]));\n        if\
    \ (fixed[i] != '.' && fixed[i] != q[i])\n            return std::nullopt;\n  \
    \      ls[i + 1] = ls[i] + (q[i] == 'L');\n        rs[i + 1] = rs[i] + (q[i] ==\
    \ 'R');\n        forced[i + 1] = forced[i] + (fixed[i] != '.');\n    }\n    auto\
    \ gap = [&](int i, int j) {\n        int l = i + 1, r = j;\n        if (forced[r]\
    \ != forced[l])\n            return false;\n        char a = i == -1 ? 'L' : q[i],\
    \ b = j == n ? 'R' : q[j];\n        int len = r - l;\n        int lc = ls[r] -\
    \ ls[l], rc = rs[r] - rs[l];\n        if (a == 'L' && b == 'R')\n            return\
    \ lc + rc == 0;\n        if (a == b)\n            return (a == 'L' ? lc : rc)\
    \ == len;\n        int h = len / 2;\n        return rs[l + h] - rs[l] == h &&\
    \ ls[r] - ls[r - h] == h && (!(len % 2) || q[l + h] == '.');\n    };\n    const\
    \ int inf = n + 1;\n    std::vector<int> dp(n + 2, inf), prev(n + 2);\n    dp[0]\
    \ = 0;\n    for (int j = 0; j <= n; ++j)\n        if (j == n || q[j] != '.')\n\
    \            for (int i = -1; i < j; ++i)\n                if (dp[i + 1] != inf)\
    \ {\n                    int cost = dp[i + 1] + (j != n && fixed[j] == '.');\n\
    \                    if (cost < dp[j + 1] && gap(i, j)) {\n                  \
    \      dp[j + 1] = cost;\n                        prev[j + 1] = i;\n         \
    \           }\n                }\n    if (dp[n + 1] == inf)\n        return std::nullopt;\n\
    \    DominoPushPlan out{dp[n + 1], std::string(fixed)};\n    for (int i = prev[n\
    \ + 1]; i >= 0; i = prev[i + 1])\n        out.initial[i] = q[i];\n    return out;\n\
    }\n} // namespace eez::daily\n"
  dependsOn:
  - daily/algorithm/detail/TransportTree.hpp
  isVerificationFile: false
  path: daily/algorithm/DominoPushCompletion.hpp
  requiredBy:
  - tests/sequence_transport/batch03.cpp
  timestamp: '2026-12-25 02:14:43+09:00'
  verificationStatus: LIBRARY_NO_TESTS
  verifiedWith: []
documentation_of: daily/algorithm/DominoPushCompletion.hpp
layout: document
title: "\u65B9\u5411\u4ED8\u304D\u4E00\u6B21\u5143\u4F1D\u64AD\u3067\u6307\u5B9A\u6700\
  \u7D42\u72B6\u614B\u3092\u4F5C\u308B\u6700\u5C11\u521D\u671F\u8FFD\u52A0\u70B9\u6570"
---

## 問題

初めに倒す向きが一部指定されたドミノ列 $P$ と、静止後の目標 $Q$ が与えられる。時刻0に追加で倒す枚数を最小にして $Q$ を作る。

## API

`domino_push_completion(fixed,target)` は可否・最少追加枚数・完成した初期配置を返す。

文字は L/R/.。同時に両側から逆向きに押されたドミノは直立を保つ。固定済みの初動を消したり反転したりできない。最終的に倒れたかを計算するだけでなく逆問題を解く。

## 計算量

N は入力要素数。 時間 $O(N^2)$、領域 $O(N)$。

## なぜ正しいか

隣接する2つの初動の間はその向きだけで決まる。同向きなら全てその方向、外向きなら全て直立、内向きなら左右から半分ずつ倒れ奇数長なら中央だけ直立する。目標と合い固定初動を飛ばさない区間を辺とする最短路を取る。端は外向きの仮想初動で扱う。

## 使用例

{% raw %}
~~~cpp
#include "daily/algorithm/DominoPushCompletion.hpp"
#include <cassert>
int main() {
    using namespace eez::daily;
    auto s=domino_push_completion("....","RRLL");
    assert(s && s->extra==2 && s->initial=="R..L");
}
~~~
{% endraw %}
