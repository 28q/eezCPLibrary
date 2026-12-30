---
data:
  _extendedDependsOn:
  - icon: ':warning:'
    path: daily/algorithm/detail/TransportTree.hpp
    title: daily/algorithm/detail/TransportTree.hpp
  _extendedRequiredBy:
  - icon: ':warning:'
    path: tests/sequence_transport/batch01.cpp
    title: tests/sequence_transport/batch01.cpp
  _extendedVerifiedWith: []
  _isVerificationFailed: false
  _pathExtension: hpp
  _verificationStatusIcon: ':warning:'
  attributes:
    links:
    - https://28q.github.io/eezCPLibrary/daily/algorithm/TreePacketEvacuation.hpp.html
    - https://github.com/28q/eezCPLibrary/blob/main/daily/algorithm/TreePacketEvacuation.hpp
  bundledCode: "#line 2 \"daily/algorithm/TreePacketEvacuation.hpp\"\n// https://28q.github.io/eezCPLibrary/daily/algorithm/TreePacketEvacuation.hpp.html\n\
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
    \        }\n        check(order.size()==p.size());\n    }\n};\n}\n#line 4 \"daily/algorithm/TreePacketEvacuation.hpp\"\
    \n#include <utility>\n\nnamespace eez::daily {\nstruct TreePacketSchedule {\n\
    \    std::uint64_t rounds;\n    // For stock[v] packets at v!=root, assigned arrival\
    \ rounds are first[v]+j.\n    std::vector<std::uint64_t> first;\n};\ninline TreePacketSchedule\
    \ tree_packet_evacuation(std::span<const int> parent,\n        std::span<const\
    \ std::uint64_t> stock) {\n    using namespace transport_detail;\n    Tree t(parent);check(stock.size()==parent.size());\n\
    \    std::vector<int> branch(t.n);\n    std::vector<U> last(t.n); TreePacketSchedule\
    \ ans{0,std::vector<U>(t.n)};\n    for(int v:t.order)if(v!=t.root) {\n       \
    \ branch[v]=parent[v]==t.root?v:branch[parent[v]];\n        if(!stock[v])continue;\n\
    \        auto& end=last[branch[v]];\n        ans.first[v]=std::max(U(t.depth[v]),add(end,1));\n\
    \        end=add(ans.first[v],stock[v]-1);\n        ans.rounds=std::max(end,ans.rounds);\n\
    \    }\n    return ans;\n}\n}\n"
  code: "#pragma once  // eez CP Library: https://github.com/28q/eezCPLibrary/blob/main/daily/algorithm/TreePacketEvacuation.hpp\n\
    // https://28q.github.io/eezCPLibrary/daily/algorithm/TreePacketEvacuation.hpp.html\n\
    #include \"detail/TransportTree.hpp\"\n#include <utility>\n\nnamespace eez::daily\
    \ {\nstruct TreePacketSchedule {\n    std::uint64_t rounds;\n    // For stock[v]\
    \ packets at v!=root, assigned arrival rounds are first[v]+j.\n    std::vector<std::uint64_t>\
    \ first;\n};\ninline TreePacketSchedule tree_packet_evacuation(std::span<const\
    \ int> parent,\n        std::span<const std::uint64_t> stock) {\n    using namespace\
    \ transport_detail;\n    Tree t(parent);check(stock.size()==parent.size());\n\
    \    std::vector<int> branch(t.n);\n    std::vector<U> last(t.n); TreePacketSchedule\
    \ ans{0,std::vector<U>(t.n)};\n    for(int v:t.order)if(v!=t.root) {\n       \
    \ branch[v]=parent[v]==t.root?v:branch[parent[v]];\n        if(!stock[v])continue;\n\
    \        auto& end=last[branch[v]];\n        ans.first[v]=std::max(U(t.depth[v]),add(end,1));\n\
    \        end=add(ans.first[v],stock[v]-1);\n        ans.rounds=std::max(end,ans.rounds);\n\
    \    }\n    return ans;\n}\n}\n"
  dependsOn:
  - daily/algorithm/detail/TransportTree.hpp
  isVerificationFile: false
  path: daily/algorithm/TreePacketEvacuation.hpp
  requiredBy:
  - tests/sequence_transport/batch01.cpp
  timestamp: '2026-12-25 01:47:08+09:00'
  verificationStatus: LIBRARY_NO_TESTS
  verifiedWith: []
documentation_of: daily/algorithm/TreePacketEvacuation.hpp
layout: document
title: "\u6728\u306E\u5404\u8FBA\u6BCE\u66421\u5358\u4F4D\u306E\u5BB9\u91CF\u5236\u7D04\
  \u4ED8\u304D\u6839\u65B9\u5411\u79FB\u9001"
---

## 問題


根付き木の各頂点に初期量がある。各整数時刻に各辺を親方向へ高々一単位移送できる。 全量を根へ移す最小完了時刻と、各単位の待機を復元できる到着時間帯。

## API

`tree_packet_evacuation(parent,stock)` は最小完了時刻・各荷物の待機を復元できる到着時間帯を返す。

頂点の保管数に制限なし。一つの荷物は1ラウンドに1辺しか移動できない。頂点 v の j 番目（0始まり）の根到着は first[v]+j。そこから距離だけ遡り、遅延出発後は毎回1辺進めばよい。根の在庫は時刻0に完了。uint64_t を超える完了時刻は overflow_error。

親配列は0始まりで、根だけ `-1` とする。空の木、閉路、範囲外の親は `invalid_argument`。

## 計算量

$N$ は頂点数。 時間 $O(N)$、補助領域 $O(N)$。

## なぜ正しいか

根に入る最後の辺によって荷物を分ける。同じ枝では到着枠が重ならず、深さより早い到着もできない。深さ順に最初の空き枠へ割り当てるとこの制約下で最短になる。全行程を待ちなしで逆算すると、共有する途中の辺でも到着時刻の差が保たれ、衝突しない。

## 使用例

{% raw %}
~~~cpp
#include "daily/algorithm/TreePacketEvacuation.hpp"
#include <cassert>
int main() {
    using namespace eez::daily;
    std::vector<int> parent{-1,0,1}; std::vector<std::uint64_t> stock{0,0,3};
    auto s=tree_packet_evacuation(parent,stock);
    assert(s.rounds==4 && s.first[2]==2);
}
~~~
{% endraw %}
