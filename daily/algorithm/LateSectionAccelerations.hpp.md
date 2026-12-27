---
data:
  _extendedDependsOn:
  - icon: ':warning:'
    path: daily/algorithm/detail/TransportTree.hpp
    title: daily/algorithm/detail/TransportTree.hpp
  _extendedRequiredBy:
  - icon: ':warning:'
    path: tests/sequence_transport/batch2_31.cpp
    title: tests/sequence_transport/batch2_31.cpp
  - icon: ':warning:'
    path: tests/sequence_transport/official2_31.cpp
    title: tests/sequence_transport/official2_31.cpp
  _extendedVerifiedWith: []
  _isVerificationFailed: false
  _pathExtension: hpp
  _verificationStatusIcon: ':warning:'
  attributes:
    links:
    - https://28q.github.io/eezCPLibrary/daily/algorithm/LateSectionAccelerations.hpp.html
    - https://github.com/28q/eezCPLibrary/blob/main/daily/algorithm/LateSectionAccelerations.hpp
  bundledCode: "#line 2 \"daily/algorithm/LateSectionAccelerations.hpp\"\n// https://28q.github.io/eezCPLibrary/daily/algorithm/LateSectionAccelerations.hpp.html\n\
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
    \        }\n        check(order.size()==p.size());\n    }\n};\n}\n#line 4 \"daily/algorithm/LateSectionAccelerations.hpp\"\
    \n#include <functional>\n\nnamespace eez::daily {\nstruct LateSectionAccelerations\
    \ {\n    using U=std::uint64_t;\n    static U twice_time(std::span<const std::uint32_t>\
    \ a,U unlock,std::size_t limit){\n        using namespace transport_detail;(void)size(a.size());U\
    \ base=0;std::vector<U> gains;for(auto d:a){U end=add(base,2*U(d));\n        \
    \    if(end>unlock)gains.push_back(end-std::max(base,unlock));\n            base=end;}\n\
    \        std::sort(gains.begin(),gains.end(),std::greater<U>{});U save=0;for(std::size_t\
    \ i=0;i<std::min(limit,gains.size());++i)save+=gains[i];\n        return add(base,base-save);\n\
    \    }\n};\n} // namespace eez::daily\n"
  code: "#pragma once  // eez CP Library: https://github.com/28q/eezCPLibrary/blob/main/daily/algorithm/LateSectionAccelerations.hpp\n\
    // https://28q.github.io/eezCPLibrary/daily/algorithm/LateSectionAccelerations.hpp.html\n\
    #include \"detail/TransportTree.hpp\"\n#include <functional>\n\nnamespace eez::daily\
    \ {\nstruct LateSectionAccelerations {\n    using U=std::uint64_t;\n    static\
    \ U twice_time(std::span<const std::uint32_t> a,U unlock,std::size_t limit){\n\
    \        using namespace transport_detail;(void)size(a.size());U base=0;std::vector<U>\
    \ gains;for(auto d:a){U end=add(base,2*U(d));\n            if(end>unlock)gains.push_back(end-std::max(base,unlock));\n\
    \            base=end;}\n        std::sort(gains.begin(),gains.end(),std::greater<U>{});U\
    \ save=0;for(std::size_t i=0;i<std::min(limit,gains.size());++i)save+=gains[i];\n\
    \        return add(base,base-save);\n    }\n};\n} // namespace eez::daily\n"
  dependsOn:
  - daily/algorithm/detail/TransportTree.hpp
  isVerificationFile: false
  path: daily/algorithm/LateSectionAccelerations.hpp
  requiredBy:
  - tests/sequence_transport/official2_31.cpp
  - tests/sequence_transport/batch2_31.cpp
  timestamp: '2026-12-27 18:35:28+09:00'
  verificationStatus: LIBRARY_NO_TESTS
  verifiedWith: []
documentation_of: daily/algorithm/LateSectionAccelerations.hpp
layout: document
title: "\u4E00\u6589\u89E3\u7981\u5F8C\u306B\u9078\u3093\u3060\u533A\u9593\u3060\u3051\
  \u3092\u500D\u901F\u306B\u3059\u308B\u6700\u77ED\u6240\u8981\u6642\u9593"
---

## 問題

順番に通る区間の長さ、速度変更の解禁時刻、変更できる区間数上限が与えられる。解禁後の選んだ区間だけ速度を二倍にするとき、全区間を通過する最短時間を求める。

## API

`twice_time(length, unlock, limit)`。平常は 1 距離に 2 時間、解禁後の選択区間のみ 1 時間。`uint32_t` の距離列は非空でなくてもよい。真の答えの二倍が `uint64_t` を超える場合は `overflow_error`。

## 計算量

時間 $O(N\log N)$、空間 $O(N)$。

## なぜ正しいか

解禁時刻までは区間選択によらず全て同じ軌跡を進む。解禁瞬間に残っていた区間ごとに、通常時の残り時間を $r_i$ とすると、その区間を選ぶ効果は $r_i/2$ で他区間と独立。大きい効果から上限個数まで選ぶ。時間を二倍して解禁が区間途中でも丸めない。

## 使用例

{% raw %}
~~~cpp
#include "daily/algorithm/LateSectionAccelerations.hpp"
#include <cassert>
int main() {
    using namespace eez::daily;
    std::vector<std::uint32_t> a{3};assert(LateSectionAccelerations::twice_time(a,1,1)==7);
}
~~~
{% endraw %}
