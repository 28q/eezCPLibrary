---
data:
  _extendedDependsOn:
  - icon: ':warning:'
    path: daily/algorithm/detail/TransportTree.hpp
    title: daily/algorithm/detail/TransportTree.hpp
  _extendedRequiredBy:
  - icon: ':warning:'
    path: tests/sequence_transport/batch2_19.cpp
    title: tests/sequence_transport/batch2_19.cpp
  - icon: ':warning:'
    path: tests/sequence_transport/official2_19.cpp
    title: tests/sequence_transport/official2_19.cpp
  _extendedVerifiedWith: []
  _isVerificationFailed: false
  _pathExtension: hpp
  _verificationStatusIcon: ':warning:'
  attributes:
    links:
    - https://28q.github.io/eezCPLibrary/daily/algorithm/AdversarialPrizeErasureTreeDescent.hpp.html
    - https://github.com/28q/eezCPLibrary/blob/main/daily/algorithm/AdversarialPrizeErasureTreeDescent.hpp
  bundledCode: "#line 2 \"daily/algorithm/AdversarialPrizeErasureTreeDescent.hpp\"\
    \n// https://28q.github.io/eezCPLibrary/daily/algorithm/AdversarialPrizeErasureTreeDescent.hpp.html\n\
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
    \        }\n        check(order.size()==p.size());\n    }\n};\n}\n#line 4 \"daily/algorithm/AdversarialPrizeErasureTreeDescent.hpp\"\
    \n\nnamespace eez::daily {\ninline std::uint32_t adversarial_prize_erasure_tree_descent(const\
    \ std::vector<int>& p,const std::vector<std::uint32_t>& prize){\n    using namespace\
    \ transport_detail;Tree t(p);check(t.n>=2 && p.size()==prize.size() && prize[t.root]==0);auto\
    \ values=prize;\n    std::sort(values.begin(),values.end());values.erase(std::unique(values.begin(),values.end()),values.end());\n\
    \    auto can=[&](std::uint32_t goal){std::vector<int> need(t.n);\n        for(auto\
    \ it=t.order.rbegin();it!=t.order.rend();++it){int v=*it,s=0;for(int u:t.child[v])s+=need[u];need[v]=std::max(0,s-1)+(v!=t.root\
    \ && prize[v]>=goal);}\n        return need[t.root]>0;};\n    int lo=0,hi=size(values.size())-1;while(lo<hi){int\
    \ d=hi-lo,mid=lo+d/2+d%2;if(can(values[mid]))lo=mid;else hi=mid-1;}\n    return\
    \ values[lo];\n}\n} // namespace eez::daily\n"
  code: "#pragma once  // eez CP Library: https://github.com/28q/eezCPLibrary/blob/main/daily/algorithm/AdversarialPrizeErasureTreeDescent.hpp\n\
    // https://28q.github.io/eezCPLibrary/daily/algorithm/AdversarialPrizeErasureTreeDescent.hpp.html\n\
    #include \"detail/TransportTree.hpp\"\n\nnamespace eez::daily {\ninline std::uint32_t\
    \ adversarial_prize_erasure_tree_descent(const std::vector<int>& p,const std::vector<std::uint32_t>&\
    \ prize){\n    using namespace transport_detail;Tree t(p);check(t.n>=2 && p.size()==prize.size()\
    \ && prize[t.root]==0);auto values=prize;\n    std::sort(values.begin(),values.end());values.erase(std::unique(values.begin(),values.end()),values.end());\n\
    \    auto can=[&](std::uint32_t goal){std::vector<int> need(t.n);\n        for(auto\
    \ it=t.order.rbegin();it!=t.order.rend();++it){int v=*it,s=0;for(int u:t.child[v])s+=need[u];need[v]=std::max(0,s-1)+(v!=t.root\
    \ && prize[v]>=goal);}\n        return need[t.root]>0;};\n    int lo=0,hi=size(values.size())-1;while(lo<hi){int\
    \ d=hi-lo,mid=lo+d/2+d%2;if(can(values[mid]))lo=mid;else hi=mid-1;}\n    return\
    \ values[lo];\n}\n} // namespace eez::daily\n"
  dependsOn:
  - daily/algorithm/detail/TransportTree.hpp
  isVerificationFile: false
  path: daily/algorithm/AdversarialPrizeErasureTreeDescent.hpp
  requiredBy:
  - tests/sequence_transport/batch2_19.cpp
  - tests/sequence_transport/official2_19.cpp
  timestamp: '2026-12-27 03:32:43+09:00'
  verificationStatus: LIBRARY_NO_TESTS
  verifiedWith: []
documentation_of: daily/algorithm/AdversarialPrizeErasureTreeDescent.hpp
layout: document
title: "\u5404\u624B\u306B\u6575\u5BFE\u7684\u306A\u9802\u70B9\u5831\u916C\u524A\u9664\
  \u304C\u3042\u308B\u6839\u4ED8\u304D\u6728\u306E\u6700\u5927\u4FDD\u8A3C\u4E0B\u964D\
  \u5F97\u70B9"
---

## 問題

根から子へ一歩進む前に、相手が任意の非根頂点の報酬を一つ消す。移動後にいつでも停止できるとき、保証できる最大報酬を求める。

## API

`adversarial_prize_erasure_tree_descent(parent, prize)`。$N\ge2$、非負報酬、根はダミー値 0。消去済み地点を再指定してもよい。

## 計算量

時間 $O(N\log N)$、補助空間 $O(N)$。

## なぜ正しいか

目標点以上の報酬を印とする。$f(v)$ を、そこへ入る時点で停止による勝利を許さず、以後も阻止できるようにするため事前に消しておく最少印数とする。自分の印は前もって消す必要がある。子を選ぶ前に相手がさらに一回消せるので、全ての子で必要な消去合計から一つ分を差し引ける。この下限は、その一手以外を各子の最適配置どおり事前消去すれば達成できる。根で事前消去が一つでも必要なら目標を保証できる。

## 使用例

{% raw %}
~~~cpp
#include "daily/algorithm/AdversarialPrizeErasureTreeDescent.hpp"
#include <cassert>
int main() {
    using namespace eez::daily;
    assert(adversarial_prize_erasure_tree_descent({-1,0,0},{0,3,7})==3);
}
~~~
{% endraw %}
