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
    - https://28q.github.io/eezCPLibrary/daily/algorithm/LineCascadeRadius.hpp.html
    - https://github.com/28q/eezCPLibrary/blob/main/daily/algorithm/LineCascadeRadius.hpp
  bundledCode: "#line 2 \"daily/algorithm/LineCascadeRadius.hpp\"\n// https://github.com/28q/eezCPLibrary/blob/main/daily/algorithm/LineCascadeRadius.hpp\
    \ |\n// https://28q.github.io/eezCPLibrary/daily/algorithm/LineCascadeRadius.hpp.html\n\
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
    \        }\n        check(order.size()==p.size());\n    }\n};\n}\n#line 5 \"daily/algorithm/LineCascadeRadius.hpp\"\
    \nnamespace eez::daily {\n// Initial pulse from any real x, radius R. Each newly\
    \ reached marker relays once with radius R-1, etc.\ninline std::int64_t line_cascade_radius_twice(std::vector<int>\
    \ markers) {\n    using namespace transport_detail;\n    using I = std::int64_t;\n\
    \    int n = size(markers.size());\n    std::sort(markers.begin(), markers.end());\n\
    \    check(std::adjacent_find(markers.begin(), markers.end()) == markers.end());\n\
    \    if (n <= 1)\n        return 0;\n    std::vector<I> x(markers.begin(), markers.end());\n\
    \    auto pre = [](const std::vector<I> &p) {\n        int z = int(p.size());\n\
    \        std::vector<I> w(z, -1);\n        for (int i = 1; i < z; ++i) {\n   \
    \         int l = 0, r = i;\n            while (l < r) {\n                int\
    \ j = l + (r - l) / 2;\n                if (p[i] - p[j] <= w[j] + 1)\n       \
    \             r = j;\n                else\n                    l = j + 1;\n \
    \           }\n            I ans = p[i] - p[0];\n            for (int j = std::max(0,\
    \ l - 1); j <= std::min(i - 1, l); ++j)\n                ans = std::min(ans, std::max(p[i]\
    \ - p[j], w[j] + 1));\n            w[i] = ans;\n        }\n        return w;\n\
    \    };\n    auto left = pre(x);\n    auto rev = x;\n    std::reverse(rev.begin(),\
    \ rev.end());\n    for (I &v : rev)\n        v = -v;\n    auto right = pre(rev);\n\
    \    std::reverse(right.begin(), right.end());\n    auto works = [&](I p) {\n\
    \        int l = 0, r = n - 1;\n        while (l + 1 < n && 2 * (left[l + 1] +\
    \ 1) <= p)\n            ++l;\n        while (r > 0 && 2 * (right[r - 1] + 1) <=\
    \ p)\n            --r;\n        return x[r] - x[l] <= p;\n    };\n    I lo = -1,\
    \ hi = x.back() - x.front();\n    while (hi - lo > 1) {\n        I m = lo + (hi\
    \ - lo) / 2;\n        if (works(m))\n            hi = m;\n        else\n     \
    \       lo = m;\n    }\n    return hi;\n}\n} // namespace eez::daily\n"
  code: "#pragma once\n// https://github.com/28q/eezCPLibrary/blob/main/daily/algorithm/LineCascadeRadius.hpp\
    \ |\n// https://28q.github.io/eezCPLibrary/daily/algorithm/LineCascadeRadius.hpp.html\n\
    #include \"detail/TransportTree.hpp\"\nnamespace eez::daily {\n// Initial pulse\
    \ from any real x, radius R. Each newly reached marker relays once with radius\
    \ R-1, etc.\ninline std::int64_t line_cascade_radius_twice(std::vector<int> markers)\
    \ {\n    using namespace transport_detail;\n    using I = std::int64_t;\n    int\
    \ n = size(markers.size());\n    std::sort(markers.begin(), markers.end());\n\
    \    check(std::adjacent_find(markers.begin(), markers.end()) == markers.end());\n\
    \    if (n <= 1)\n        return 0;\n    std::vector<I> x(markers.begin(), markers.end());\n\
    \    auto pre = [](const std::vector<I> &p) {\n        int z = int(p.size());\n\
    \        std::vector<I> w(z, -1);\n        for (int i = 1; i < z; ++i) {\n   \
    \         int l = 0, r = i;\n            while (l < r) {\n                int\
    \ j = l + (r - l) / 2;\n                if (p[i] - p[j] <= w[j] + 1)\n       \
    \             r = j;\n                else\n                    l = j + 1;\n \
    \           }\n            I ans = p[i] - p[0];\n            for (int j = std::max(0,\
    \ l - 1); j <= std::min(i - 1, l); ++j)\n                ans = std::min(ans, std::max(p[i]\
    \ - p[j], w[j] + 1));\n            w[i] = ans;\n        }\n        return w;\n\
    \    };\n    auto left = pre(x);\n    auto rev = x;\n    std::reverse(rev.begin(),\
    \ rev.end());\n    for (I &v : rev)\n        v = -v;\n    auto right = pre(rev);\n\
    \    std::reverse(right.begin(), right.end());\n    auto works = [&](I p) {\n\
    \        int l = 0, r = n - 1;\n        while (l + 1 < n && 2 * (left[l + 1] +\
    \ 1) <= p)\n            ++l;\n        while (r > 0 && 2 * (right[r - 1] + 1) <=\
    \ p)\n            --r;\n        return x[r] - x[l] <= p;\n    };\n    I lo = -1,\
    \ hi = x.back() - x.front();\n    while (hi - lo > 1) {\n        I m = lo + (hi\
    \ - lo) / 2;\n        if (works(m))\n            hi = m;\n        else\n     \
    \       lo = m;\n    }\n    return hi;\n}\n} // namespace eez::daily\n"
  dependsOn:
  - daily/algorithm/detail/TransportTree.hpp
  isVerificationFile: false
  path: daily/algorithm/LineCascadeRadius.hpp
  requiredBy:
  - tests/sequence_transport/batch10.cpp
  timestamp: '2026-12-25 02:35:22+09:00'
  verificationStatus: LIBRARY_NO_TESTS
  verifiedWith: []
documentation_of: daily/algorithm/LineCascadeRadius.hpp
layout: document
title: "\u534A\u5F84\u304C1\u305A\u3064\u6E1B\u5C11\u3059\u308B\u4E00\u6B21\u5143\u8FD1\
  \u508D\u4F1D\u64AD\u3067\u5168\u70B9\u3092\u8986\u3046\u6700\u5C0F\u521D\u671F\u534A\
  \u5F84"
---

## 問題

数直線上のマーカー列に対し、任意実数地点から半径 R で合図を送る。新しく届いた各点から、世代ごとに半径を1減らして全点へ届く最小 R を求める。

## API

`line_cascade_radius_twice(markers)` は最小半径の2倍を表す整数を返す。

座標は相異なる int。自分の中継は最初の受信直後に一度だけで、負の半径では送らない。

## 計算量

N は点数、D は座標幅。 時間 $O(N\log N+N\log(D+2))$、領域 $O(N)$。

## なぜ正しいか

左側を全て覆う再発信半径は、次に届く左端までの距離と、その左端の必要半径+1の最大値を最小化したもの。二項の単調性で交点を探し、右側も同様。初回の区間で両側を接続できる最小の半整数半径を探す。

## 使用例

{% raw %}
~~~cpp
#include "daily/algorithm/LineCascadeRadius.hpp"
#include <cassert>
int main() {
    using namespace eez::daily;
    assert(line_cascade_radius_twice({0,4,8})==8);
}
~~~
{% endraw %}
