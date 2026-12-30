---
data:
  _extendedDependsOn:
  - icon: ':warning:'
    path: daily/algorithm/detail/TransportTree.hpp
    title: daily/algorithm/detail/TransportTree.hpp
  _extendedRequiredBy:
  - icon: ':warning:'
    path: tests/sequence_transport/batch07.cpp
    title: tests/sequence_transport/batch07.cpp
  _extendedVerifiedWith: []
  _isVerificationFailed: false
  _pathExtension: hpp
  _verificationStatusIcon: ':warning:'
  attributes:
    links:
    - https://28q.github.io/eezCPLibrary/daily/algorithm/EndStonePacking.hpp.html
    - https://github.com/28q/eezCPLibrary/blob/main/daily/algorithm/EndStonePacking.hpp
  bundledCode: "#line 2 \"daily/algorithm/EndStonePacking.hpp\"\n// https://github.com/28q/eezCPLibrary/blob/main/daily/algorithm/EndStonePacking.hpp\
    \ |\n// https://28q.github.io/eezCPLibrary/daily/algorithm/EndStonePacking.hpp.html\n\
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
    \        }\n        check(order.size()==p.size());\n    }\n};\n}\n#line 5 \"daily/algorithm/EndStonePacking.hpp\"\
    \n#include <utility>\nnamespace eez::daily {\n// One move takes a current endpoint\
    \ and places it strictly between the remaining endpoints.\ninline std::pair<std::int64_t,\
    \ std::int64_t> end_stone_packing(std::vector<int> x) {\n    using namespace transport_detail;\n\
    \    using I = std::int64_t;\n    int n = size(x.size());\n    check(n >= 3);\n\
    \    std::sort(x.begin(), x.end());\n    check(std::adjacent_find(x.begin(), x.end())\
    \ == x.end());\n    I low = n;\n    for (int l = 0, r = 0; r < n; ++r) {\n   \
    \     while (I(x[r]) - x[l] >= n)\n            ++l;\n        I count = r - l +\
    \ 1;\n        if (count == n - 1 && I(x[r]) - x[l] == n - 2)\n            low\
    \ = std::min<I>(low, 2);\n        else\n            low = std::min<I>(low, n -\
    \ count);\n    }\n    I high = std::max(I(x[n - 2]) - x[0], I(x[n - 1]) - x[1])\
    \ - (n - 2);\n    return {low, high};\n}\n} // namespace eez::daily\n"
  code: "#pragma once\n// https://github.com/28q/eezCPLibrary/blob/main/daily/algorithm/EndStonePacking.hpp\
    \ |\n// https://28q.github.io/eezCPLibrary/daily/algorithm/EndStonePacking.hpp.html\n\
    #include \"detail/TransportTree.hpp\"\n#include <utility>\nnamespace eez::daily\
    \ {\n// One move takes a current endpoint and places it strictly between the remaining\
    \ endpoints.\ninline std::pair<std::int64_t, std::int64_t> end_stone_packing(std::vector<int>\
    \ x) {\n    using namespace transport_detail;\n    using I = std::int64_t;\n \
    \   int n = size(x.size());\n    check(n >= 3);\n    std::sort(x.begin(), x.end());\n\
    \    check(std::adjacent_find(x.begin(), x.end()) == x.end());\n    I low = n;\n\
    \    for (int l = 0, r = 0; r < n; ++r) {\n        while (I(x[r]) - x[l] >= n)\n\
    \            ++l;\n        I count = r - l + 1;\n        if (count == n - 1 &&\
    \ I(x[r]) - x[l] == n - 2)\n            low = std::min<I>(low, 2);\n        else\n\
    \            low = std::min<I>(low, n - count);\n    }\n    I high = std::max(I(x[n\
    \ - 2]) - x[0], I(x[n - 1]) - x[1]) - (n - 2);\n    return {low, high};\n}\n}\
    \ // namespace eez::daily\n"
  dependsOn:
  - daily/algorithm/detail/TransportTree.hpp
  isVerificationFile: false
  path: daily/algorithm/EndStonePacking.hpp
  requiredBy:
  - tests/sequence_transport/batch07.cpp
  timestamp: '2026-12-25 02:28:04+09:00'
  verificationStatus: LIBRARY_NO_TESTS
  verifiedWith: []
documentation_of: daily/algorithm/EndStonePacking.hpp
layout: document
title: "\u7AEF\u70B9\u3092\u53B3\u5BC6\u5185\u90E8\u306E\u672A\u9078\u629E\u5EA7\u6A19\
  \u3078\u79FB\u3059\u9023\u7D9A\u6574\u6570\u96C6\u5408\u5316\u306E\u6700\u5C11\u30FB\
  \u6700\u591A\u56DE\u6570"
---

## 問題

異なる整数座標の石の列に対し、端の石1個を残りの両端の厳密な内側の空所へ移す。全体が連続になるまでの最少・最多手数を求める。

## API

`end_stone_packing(positions)` は最少手数と最多手数の対を返す。

石は3個以上。完成後は一手も動かせない。

## 計算量

N は入力要素数。 時間 $O(N\log N)$、領域 $O(N)$。

## なぜ正しいか

最多手数は最初にどちらの端を捨てると多く穴が残るかで決まる。最少手数は N 個の連続座標内に残す石を最大化する。ただし N−1 個が連続して一方に偏る場合、遠い最後の石だけを隣に置くことはできず2手かかる。

## 使用例

{% raw %}
~~~cpp
#include "daily/algorithm/EndStonePacking.hpp"
#include <cassert>
int main() {
    using namespace eez::daily;
    auto [a,b]=end_stone_packing({7,4,9}); assert(a==1 && b==2);
}
~~~
{% endraw %}
