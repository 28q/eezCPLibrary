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
    - https://28q.github.io/eezCPLibrary/daily/algorithm/TwoCourierRequests.hpp.html
    - https://github.com/28q/eezCPLibrary/blob/main/daily/algorithm/TwoCourierRequests.hpp
  bundledCode: "#line 2 \"daily/algorithm/TwoCourierRequests.hpp\"\n             //\
    \ https://github.com/28q/eezCPLibrary/blob/main/daily/algorithm/TwoCourierRequests.hpp\n\
    // https://28q.github.io/eezCPLibrary/daily/algorithm/TwoCourierRequests.hpp.html\n\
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
    \        }\n        check(order.size()==p.size());\n    }\n};\n}\n#line 5 \"daily/algorithm/TwoCourierRequests.hpp\"\
    \nnamespace eez::daily {\n// Serve requests in their given order. Either of two\
    \ couriers may travel to each request.\ninline std::int64_t two_courier_requests(std::int32_t\
    \ a, std::int32_t b,\n                                         std::span<const\
    \ std::int32_t> q) {\n    using I = std::int64_t;\n    transport_detail::size(q.size());\n\
    \    std::vector<I> coord(q.begin(), q.end());\n    coord.push_back(a);\n    coord.push_back(b);\n\
    \    std::sort(coord.begin(), coord.end());\n    coord.erase(std::unique(coord.begin(),\
    \ coord.end()), coord.end());\n    const auto n = coord.size();\n    const I inf\
    \ = std::numeric_limits<I>::max();\n    std::vector<I> minus(n + 1, inf), plus(n\
    \ + 1, inf);\n    auto rank = [&](I x) {\n        return std::size_t(std::lower_bound(coord.begin(),\
    \ coord.end(), x) - coord.begin());\n    };\n    auto put = [&](auto &bit, std::size_t\
    \ i, I val) {\n        for (; i <= n; i += i & -i)\n            bit[i] = std::min(bit[i],\
    \ val);\n    };\n    auto get = [&](const auto &bit, std::size_t i) {\n      \
    \  I v = inf;\n        for (; i; i -= i & -i)\n            v = std::min(v, bit[i]);\n\
    \        return v;\n    };\n    auto update = [&](I x, I val) {\n        auto\
    \ j = rank(x);\n        put(minus, j + 1, val - x);\n        put(plus, n - j,\
    \ val + x);\n    };\n    update(b, 0);\n    I offset = 0, best = 0, active = a;\n\
    \    for (I x : q) {\n        auto j = rank(x);\n        I l = get(minus, j +\
    \ 1), r = get(plus, n - j);\n        const I old = std::min(l == inf ? inf : l\
    \ + x, r == inf ? inf : r - x);\n        const I direct = std::max(x - active,\
    \ active - x), alt = old - direct;\n        update(active, alt);\n        best\
    \ = std::min(best, alt);\n        offset += direct;\n        active = x;\n   \
    \ }\n    return offset + best;\n}\n} // namespace eez::daily\n"
  code: "#pragma once // eez CP Library:\n             // https://github.com/28q/eezCPLibrary/blob/main/daily/algorithm/TwoCourierRequests.hpp\n\
    // https://28q.github.io/eezCPLibrary/daily/algorithm/TwoCourierRequests.hpp.html\n\
    #include \"detail/TransportTree.hpp\"\nnamespace eez::daily {\n// Serve requests\
    \ in their given order. Either of two couriers may travel to each request.\ninline\
    \ std::int64_t two_courier_requests(std::int32_t a, std::int32_t b,\n        \
    \                                 std::span<const std::int32_t> q) {\n    using\
    \ I = std::int64_t;\n    transport_detail::size(q.size());\n    std::vector<I>\
    \ coord(q.begin(), q.end());\n    coord.push_back(a);\n    coord.push_back(b);\n\
    \    std::sort(coord.begin(), coord.end());\n    coord.erase(std::unique(coord.begin(),\
    \ coord.end()), coord.end());\n    const auto n = coord.size();\n    const I inf\
    \ = std::numeric_limits<I>::max();\n    std::vector<I> minus(n + 1, inf), plus(n\
    \ + 1, inf);\n    auto rank = [&](I x) {\n        return std::size_t(std::lower_bound(coord.begin(),\
    \ coord.end(), x) - coord.begin());\n    };\n    auto put = [&](auto &bit, std::size_t\
    \ i, I val) {\n        for (; i <= n; i += i & -i)\n            bit[i] = std::min(bit[i],\
    \ val);\n    };\n    auto get = [&](const auto &bit, std::size_t i) {\n      \
    \  I v = inf;\n        for (; i; i -= i & -i)\n            v = std::min(v, bit[i]);\n\
    \        return v;\n    };\n    auto update = [&](I x, I val) {\n        auto\
    \ j = rank(x);\n        put(minus, j + 1, val - x);\n        put(plus, n - j,\
    \ val + x);\n    };\n    update(b, 0);\n    I offset = 0, best = 0, active = a;\n\
    \    for (I x : q) {\n        auto j = rank(x);\n        I l = get(minus, j +\
    \ 1), r = get(plus, n - j);\n        const I old = std::min(l == inf ? inf : l\
    \ + x, r == inf ? inf : r - x);\n        const I direct = std::max(x - active,\
    \ active - x), alt = old - direct;\n        update(active, alt);\n        best\
    \ = std::min(best, alt);\n        offset += direct;\n        active = x;\n   \
    \ }\n    return offset + best;\n}\n} // namespace eez::daily\n"
  dependsOn:
  - daily/algorithm/detail/TransportTree.hpp
  isVerificationFile: false
  path: daily/algorithm/TwoCourierRequests.hpp
  requiredBy:
  - tests/sequence_transport/batch03.cpp
  timestamp: '2026-12-25 02:14:43+09:00'
  verificationStatus: LIBRARY_NO_TESTS
  verifiedWith: []
documentation_of: daily/algorithm/TwoCourierRequests.hpp
layout: document
title: "\u4E8C\u70B9\u306B\u3088\u308B\u56FA\u5B9A\u9806\u306E\u6307\u5B9A\u5EA7\u6A19\
  \u8A2A\u554F\u306E\u6700\u77ED\u7DCF\u79FB\u52D5\u8DDD\u96E2"
---

## 問題

数直線上の2人の初期位置と依頼地点列が与えられる。各依頼でどちらか1人をその地点に移し、順に全依頼を処理する最小総移動距離を求める。

## API

`two_courier_requests(a,b,requests)` は最小総移動距離を返す。

座標は int32_t。依頼の順序は変更不可。担当者、移動時刻、担当の交代回数は返さない。空なら0。

## 計算量

N は入力要素数。 時間 $O(N\log N)$、領域 $O(N)$。

## なぜ正しいか

直前に動いた人の位置は既知なので、待機中の人の位置だけをDPで持つ。同じ人を続けて動かす費用は全状態共通。交代は「DP値＋待機位置までの距離」の最小を調べて、直前の位置1点だけを更新すればよい。絶対値を左右に分け、2本のFenwick木の最小で求める。

## 使用例

{% raw %}
~~~cpp
#include "daily/algorithm/TwoCourierRequests.hpp"
#include <cassert>
int main() {
    using namespace eez::daily;
    std::vector<std::int32_t> req{2,8,3};
    assert(two_courier_requests(0,10,req)==5);
}
~~~
{% endraw %}
