---
data:
  _extendedDependsOn: []
  _extendedRequiredBy:
  - icon: ':warning:'
    path: tests/daily_quadrature_hermite_obstacles.cpp
    title: tests/daily_quadrature_hermite_obstacles.cpp
  - icon: ':warning:'
    path: verify/custom/atcoder-dp-y.cpp
    title: verify/custom/atcoder-dp-y.cpp
  _extendedVerifiedWith: []
  _isVerificationFailed: false
  _pathExtension: hpp
  _verificationStatusIcon: ':warning:'
  attributes:
    links:
    - https://28q.github.io/eezCPLibrary/daily/dp/SparseObstaclePaths.hpp.html
    - https://github.com/28q/eezCPLibrary/blob/main/daily/dp/SparseObstaclePaths.hpp
  bundledCode: "#line 2 \"daily/dp/SparseObstaclePaths.hpp\"\n// https://28q.github.io/eezCPLibrary/daily/dp/SparseObstaclePaths.hpp.html\n\
    #include <algorithm>\n#include <cstddef>\n#include <cstdint>\n#include <limits>\n\
    #include <stdexcept>\n#include <utility>\n#include <vector>\n\nnamespace eez::daily\
    \ {\n\n// Count up/right paths from (0,0) to goal with some lattice vertices forbidden.\n\
    template<class Count, class Choose>\nCount sparse_obstacle_paths(std::pair<std::uint64_t,std::uint64_t>\
    \ goal,\n        std::vector<std::pair<std::uint64_t,std::uint64_t>> blocked,\
    \ Choose choose) {\n    using Point = std::pair<std::uint64_t,std::uint64_t>;\n\
    \    const auto [x,y] = goal;\n    if (x > std::numeric_limits<std::uint64_t>::max()\
    \ - y)\n        throw std::overflow_error(\"path length\");\n    blocked.erase(std::remove_if(blocked.begin(),blocked.end(),[&](Point\
    \ p) {\n        return p.first > x || p.second > y;\n    }),blocked.end());\n\
    \    std::sort(blocked.begin(),blocked.end());\n    blocked.erase(std::unique(blocked.begin(),blocked.end()),blocked.end());\n\
    \    if (!blocked.empty() && (blocked.front() == Point{} || blocked.back() ==\
    \ goal))\n        return Count{};\n    blocked.push_back(goal);\n    const auto\
    \ paths = [&](Point a,Point b) -> Count {\n        const auto dx = b.first - a.first,\
    \ dy = b.second - a.second;\n        return choose(dx+dy,dx);\n    };\n    std::vector<Count>\
    \ dp(blocked.size());\n    for (std::size_t i=0;i<blocked.size();++i) {\n    \
    \    dp[i]=paths(Point{},blocked[i]);\n        for (std::size_t j=0;j<i;++j)\n\
    \            if (blocked[j].second <= blocked[i].second)\n                dp[i]-=dp[j]*paths(blocked[j],blocked[i]);\n\
    \    }\n    return dp.back();\n}\n\n} // namespace eez::daily\n"
  code: "#pragma once  // eez CP Library: https://github.com/28q/eezCPLibrary/blob/main/daily/dp/SparseObstaclePaths.hpp\n\
    // https://28q.github.io/eezCPLibrary/daily/dp/SparseObstaclePaths.hpp.html\n\
    #include <algorithm>\n#include <cstddef>\n#include <cstdint>\n#include <limits>\n\
    #include <stdexcept>\n#include <utility>\n#include <vector>\n\nnamespace eez::daily\
    \ {\n\n// Count up/right paths from (0,0) to goal with some lattice vertices forbidden.\n\
    template<class Count, class Choose>\nCount sparse_obstacle_paths(std::pair<std::uint64_t,std::uint64_t>\
    \ goal,\n        std::vector<std::pair<std::uint64_t,std::uint64_t>> blocked,\
    \ Choose choose) {\n    using Point = std::pair<std::uint64_t,std::uint64_t>;\n\
    \    const auto [x,y] = goal;\n    if (x > std::numeric_limits<std::uint64_t>::max()\
    \ - y)\n        throw std::overflow_error(\"path length\");\n    blocked.erase(std::remove_if(blocked.begin(),blocked.end(),[&](Point\
    \ p) {\n        return p.first > x || p.second > y;\n    }),blocked.end());\n\
    \    std::sort(blocked.begin(),blocked.end());\n    blocked.erase(std::unique(blocked.begin(),blocked.end()),blocked.end());\n\
    \    if (!blocked.empty() && (blocked.front() == Point{} || blocked.back() ==\
    \ goal))\n        return Count{};\n    blocked.push_back(goal);\n    const auto\
    \ paths = [&](Point a,Point b) -> Count {\n        const auto dx = b.first - a.first,\
    \ dy = b.second - a.second;\n        return choose(dx+dy,dx);\n    };\n    std::vector<Count>\
    \ dp(blocked.size());\n    for (std::size_t i=0;i<blocked.size();++i) {\n    \
    \    dp[i]=paths(Point{},blocked[i]);\n        for (std::size_t j=0;j<i;++j)\n\
    \            if (blocked[j].second <= blocked[i].second)\n                dp[i]-=dp[j]*paths(blocked[j],blocked[i]);\n\
    \    }\n    return dp.back();\n}\n\n} // namespace eez::daily\n"
  dependsOn: []
  isVerificationFile: false
  path: daily/dp/SparseObstaclePaths.hpp
  requiredBy:
  - verify/custom/atcoder-dp-y.cpp
  - tests/daily_quadrature_hermite_obstacles.cpp
  timestamp: '2026-12-21 16:47:17+09:00'
  verificationStatus: LIBRARY_NO_TESTS
  verifiedWith: []
documentation_of: daily/dp/SparseObstaclePaths.hpp
layout: document
title: "\u758E\u306A\u901A\u884C\u7981\u6B62\u70B9\u3092\u907F\u3051\u308B\u683C\u5B50\
  \u7D4C\u8DEF\u6570"
---

## 問題

通行禁止点の座標に対して、
原点から終点まで、片方の座標だけを1増やす操作を繰り返し、禁止点を通らない経路数を求める。

## API

`sparse_obstacle_paths<Count>(goal, blocked, choose)`:
座標は `std::pair<std::uint64_t,std::uint64_t>`。禁止点一覧は値渡しで、原点と終点の間の閉長方形の外を無視し、重複点をまとめる。
終点の座標の和が型に収まらなければ、禁止点の検査より先に `std::overflow_error`。始点または終点が禁止ならコールバックを呼ばず `Count{}`（0）を返す。禁止されていない始点＝終点では `choose(0,0)` により空経路を1通りと数える。
`choose(n,k)` は $\binom nk$ を返す。型 `Count` はゼロ初期化・`-=`・乗算を備える。
余りも扱えるが、固定幅型の途中値のオーバーフローは検査しない。

## 計算量

入力禁止点数を $K$、範囲内の相異なる禁止点数を $B$、二項係数の計算時間を $C$ とする。
入力の走査は $O(K)$。残った重複込みの点数を $F$ とすると、整列に $F\ge2$ で $O(F\log F)$。DP は $O((B+1)^2(1+C))$、入力のコピーを除く補助空間は $O(B+1)$。
座標順に、自由経路からそれぞれの先行禁止点を最初に踏む経路を引く。
これを終点にも適用する。

## 使用例

~~~cpp
#include "daily/dp/SparseObstaclePaths.hpp"
#include <cassert>
int main() {
    const auto choose=[](std::uint64_t n,std::uint64_t k) {
        int r=1;
        for (std::uint64_t i=1;i<=k;++i) r=r*int(n+1-i)/int(i);
        return r;
    };
    assert(eez::daily::sparse_obstacle_paths<int>({2,2},{ {1,1} },choose)==2);
}
~~~

[AtCoder Educational DP Contest Y - Grid 2](https://atcoder.jp/contests/dp/tasks/dp_y) の公開例で確認した。
