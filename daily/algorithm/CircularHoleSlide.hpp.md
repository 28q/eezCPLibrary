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
    - https://28q.github.io/eezCPLibrary/daily/algorithm/CircularHoleSlide.hpp.html
    - https://github.com/28q/eezCPLibrary/blob/main/daily/algorithm/CircularHoleSlide.hpp
  bundledCode: "#line 2 \"daily/algorithm/CircularHoleSlide.hpp\"\n             //\
    \ https://github.com/28q/eezCPLibrary/blob/main/daily/algorithm/CircularHoleSlide.hpp\n\
    // https://28q.github.io/eezCPLibrary/daily/algorithm/CircularHoleSlide.hpp.html\n\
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
    \        }\n        check(order.size()==p.size());\n    }\n};\n}\n#line 5 \"daily/algorithm/CircularHoleSlide.hpp\"\
    \n#include <optional>\nnamespace eez::daily {\n// Swap the unique -1 blank with\
    \ a cyclic neighbor. Signed optimal number of clockwise moves.\ninline std::optional<std::int64_t>\
    \ circular_hole_slide(std::span<const int> p, std::span<const int> q) {\n    using\
    \ namespace transport_detail;\n    check(p.size() == q.size() && !p.empty());\n\
    \    int n = size(p.size()), m = n - 1;\n    auto read = [&](auto a, int &h) {\n\
    \        auto it = std::find(a.begin(), a.end(), -1);\n        check(it != a.end()\
    \ && std::find(it + 1, a.end(), -1) == a.end());\n        h = int(it - a.begin());\n\
    \        std::vector<int> x;\n        for (int i = (h + 1 == n ? 0 : h + 1); i\
    \ != h; i = i + 1 == n ? 0 : i + 1)\n            x.push_back(a[i]);\n        return\
    \ x;\n    };\n    int h = 0, g = 0;\n    auto a = read(p, h), b = read(q, g);\n\
    \    if (!m)\n        return 0;\n    std::vector<int> pi(m);\n    for (int i =\
    \ 1, j = 0; i < m; ++i) {\n        while (j && b[j] != b[i])\n            j =\
    \ pi[j - 1];\n        if (b[j] == b[i])\n            ++j;\n        pi[i] = j;\n\
    \    }\n    using I = std::int64_t;\n    I delta = (I(g) - h + n) % n, back =\
    \ (I(h) - g + n) % n;\n    std::optional<I> best;\n    auto offer = [&](I x) {\n\
    \        if (!best || std::max(x, -x) < std::max(*best, -*best))\n           \
    \ best = x;\n    };\n    for (I i = 0, j = 0; i < 2 * I(m) - 1; ++i) {\n     \
    \   int x = a[i % m];\n        while (j && b[j] != x)\n            j = pi[j -\
    \ 1];\n        if (b[j] == x)\n            ++j;\n        if (j == m) {\n     \
    \       I shift = i - m + 1;\n            offer(delta + I(n) * ((shift - delta\
    \ % m + m) % m));\n            offer(-(back + I(n) * ((2 * I(m) - shift - back\
    \ % m) % m)));\n            j = pi[j - 1];\n        }\n    }\n    return best;\n\
    }\n} // namespace eez::daily\n"
  code: "#pragma once // eez CP Library:\n             // https://github.com/28q/eezCPLibrary/blob/main/daily/algorithm/CircularHoleSlide.hpp\n\
    // https://28q.github.io/eezCPLibrary/daily/algorithm/CircularHoleSlide.hpp.html\n\
    #include \"detail/TransportTree.hpp\"\n#include <optional>\nnamespace eez::daily\
    \ {\n// Swap the unique -1 blank with a cyclic neighbor. Signed optimal number\
    \ of clockwise moves.\ninline std::optional<std::int64_t> circular_hole_slide(std::span<const\
    \ int> p, std::span<const int> q) {\n    using namespace transport_detail;\n \
    \   check(p.size() == q.size() && !p.empty());\n    int n = size(p.size()), m\
    \ = n - 1;\n    auto read = [&](auto a, int &h) {\n        auto it = std::find(a.begin(),\
    \ a.end(), -1);\n        check(it != a.end() && std::find(it + 1, a.end(), -1)\
    \ == a.end());\n        h = int(it - a.begin());\n        std::vector<int> x;\n\
    \        for (int i = (h + 1 == n ? 0 : h + 1); i != h; i = i + 1 == n ? 0 : i\
    \ + 1)\n            x.push_back(a[i]);\n        return x;\n    };\n    int h =\
    \ 0, g = 0;\n    auto a = read(p, h), b = read(q, g);\n    if (!m)\n        return\
    \ 0;\n    std::vector<int> pi(m);\n    for (int i = 1, j = 0; i < m; ++i) {\n\
    \        while (j && b[j] != b[i])\n            j = pi[j - 1];\n        if (b[j]\
    \ == b[i])\n            ++j;\n        pi[i] = j;\n    }\n    using I = std::int64_t;\n\
    \    I delta = (I(g) - h + n) % n, back = (I(h) - g + n) % n;\n    std::optional<I>\
    \ best;\n    auto offer = [&](I x) {\n        if (!best || std::max(x, -x) < std::max(*best,\
    \ -*best))\n            best = x;\n    };\n    for (I i = 0, j = 0; i < 2 * I(m)\
    \ - 1; ++i) {\n        int x = a[i % m];\n        while (j && b[j] != x)\n   \
    \         j = pi[j - 1];\n        if (b[j] == x)\n            ++j;\n        if\
    \ (j == m) {\n            I shift = i - m + 1;\n            offer(delta + I(n)\
    \ * ((shift - delta % m + m) % m));\n            offer(-(back + I(n) * ((2 * I(m)\
    \ - shift - back % m) % m)));\n            j = pi[j - 1];\n        }\n    }\n\
    \    return best;\n}\n} // namespace eez::daily\n"
  dependsOn:
  - daily/algorithm/detail/TransportTree.hpp
  isVerificationFile: false
  path: daily/algorithm/CircularHoleSlide.hpp
  requiredBy:
  - tests/sequence_transport/batch05.cpp
  timestamp: '2026-12-25 02:14:43+09:00'
  verificationStatus: LIBRARY_NO_TESTS
  verifiedWith: []
documentation_of: daily/algorithm/CircularHoleSlide.hpp
layout: document
title: "\u5186\u74B0\u4E0A\u306E\u7A7A\u6240\u3068\u306E\u96A3\u63A5\u4EA4\u63DB\u306B\
  \u3088\u308B\u6700\u5C11\u914D\u7F6E\u5909\u63DB"
---

## 問題

円環上の2配置 $P,Q$ がそれぞれ唯一の空所を持つ。空所を左右どちらかの隣の駒と交換して $Q$ にする最少回数を求める。

## API

`circular_hole_slide(p,q)` は最少回数の符号付き移動量（正は時計回り・負は逆）を返す。

空所は −1、他の int ラベルは重複可。空でない同長列が必要。成功時は返された符号の方向へ空所を絶対値回滑らせるだけでよい。同数のときの方向は未規定。

## 計算量

N は入力要素数。 時間 $O(N)$、領域 $O(N)$。

## なぜ正しいか

直後に逆走する2手は相殺できるので最短手順は一方向。空所は1手ごとに1マス進み、空所の直後から読んだ残りのラベル列は1つ回転する。KMPで有効な全シフトを見つける。円環を1周したとき空所は同じ位置に戻り、駒列はさらに1つシフトすることを用いて、各方向の最少回数を直接求める。

## 使用例

{% raw %}
~~~cpp
#include "daily/algorithm/CircularHoleSlide.hpp"
#include <cassert>
int main() {
    using namespace eez::daily;
    std::vector<int> p{-1,7,9}, q{7,-1,9};
    auto d=circular_hole_slide(p,q);assert(d && *d==1);
}
~~~
{% endraw %}
