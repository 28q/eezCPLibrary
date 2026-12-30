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
    - https://28q.github.io/eezCPLibrary/daily/algorithm/TreeTelephoneInform.hpp.html
    - https://github.com/28q/eezCPLibrary/blob/main/daily/algorithm/TreeTelephoneInform.hpp
  bundledCode: "#line 2 \"daily/algorithm/TreeTelephoneInform.hpp\"\n// https://28q.github.io/eezCPLibrary/daily/algorithm/TreeTelephoneInform.hpp.html\n\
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
    \        }\n        check(order.size()==p.size());\n    }\n};\n}\n#line 4 \"daily/algorithm/TreeTelephoneInform.hpp\"\
    \n#include <tuple>\n\nnamespace eez::daily {\nstruct TreeTelephoneSchedule {int\
    \ rounds; std::vector<std::tuple<int,int,int>> calls;};\n// One informed vertex\
    \ calls at most one neighbor per synchronous round.\ninline TreeTelephoneSchedule\
    \ tree_telephone_inform(std::span<const int> parent,\n        std::span<const\
    \ int> required) {\n    using namespace transport_detail;\n    Tree t(parent);check(required.size()==parent.size());bits(required);\n\
    \    std::vector<int> tail(t.n,-1),start(t.n);\n    for(auto it=t.order.rbegin();it!=t.order.rend();++it)\
    \ {\n        int v=*it,slot=0;auto& ch=t.child[v];\n        std::sort(ch.begin(),ch.end(),[&](int\
    \ a,int b){return tail[a]>tail[b];});\n        if(required[v])tail[v]=0;\n   \
    \     for(int u:ch)if(tail[u]>=0)tail[v]=std::max(tail[v],++slot+tail[u]);\n \
    \   }\n    TreeTelephoneSchedule ans{std::max(0,tail[t.root]),{}};\n    for(int\
    \ v:t.order) {\n        int slot=0;for(int u:t.child[v])if(tail[u]>=0){\n    \
    \        start[u]=start[v]+(++slot);\n            ans.calls.emplace_back(start[u],v,u);\n\
    \        }\n    }\n    return ans; // calls carry one-based round numbers; order\
    \ is not chronological\n}\n}\n"
  code: "#pragma once  // eez CP Library: https://github.com/28q/eezCPLibrary/blob/main/daily/algorithm/TreeTelephoneInform.hpp\n\
    // https://28q.github.io/eezCPLibrary/daily/algorithm/TreeTelephoneInform.hpp.html\n\
    #include \"detail/TransportTree.hpp\"\n#include <tuple>\n\nnamespace eez::daily\
    \ {\nstruct TreeTelephoneSchedule {int rounds; std::vector<std::tuple<int,int,int>>\
    \ calls;};\n// One informed vertex calls at most one neighbor per synchronous\
    \ round.\ninline TreeTelephoneSchedule tree_telephone_inform(std::span<const int>\
    \ parent,\n        std::span<const int> required) {\n    using namespace transport_detail;\n\
    \    Tree t(parent);check(required.size()==parent.size());bits(required);\n  \
    \  std::vector<int> tail(t.n,-1),start(t.n);\n    for(auto it=t.order.rbegin();it!=t.order.rend();++it)\
    \ {\n        int v=*it,slot=0;auto& ch=t.child[v];\n        std::sort(ch.begin(),ch.end(),[&](int\
    \ a,int b){return tail[a]>tail[b];});\n        if(required[v])tail[v]=0;\n   \
    \     for(int u:ch)if(tail[u]>=0)tail[v]=std::max(tail[v],++slot+tail[u]);\n \
    \   }\n    TreeTelephoneSchedule ans{std::max(0,tail[t.root]),{}};\n    for(int\
    \ v:t.order) {\n        int slot=0;for(int u:t.child[v])if(tail[u]>=0){\n    \
    \        start[u]=start[v]+(++slot);\n            ans.calls.emplace_back(start[u],v,u);\n\
    \        }\n    }\n    return ans; // calls carry one-based round numbers; order\
    \ is not chronological\n}\n}\n"
  dependsOn:
  - daily/algorithm/detail/TransportTree.hpp
  isVerificationFile: false
  path: daily/algorithm/TreeTelephoneInform.hpp
  requiredBy:
  - tests/sequence_transport/batch01.cpp
  timestamp: '2026-12-25 01:47:08+09:00'
  verificationStatus: LIBRARY_NO_TESTS
  verifiedWith: []
documentation_of: daily/algorithm/TreeTelephoneInform.hpp
layout: document
title: "\u6728\u4E0A\u306E\u6642\u523B\u3054\u3068\u306E\u4E00\u5BFE\u4E00\u4F1D\u64AD\
  \u3067\u6307\u5B9A\u70B9\u3092\u8986\u3046\u6700\u77ED\u6642\u9593"
---

## 問題


根付き木と指定頂点集合が与えられる。初め根のみを到達済みとし、各整数時刻の開始時に到達済みの各頂点は隣接頂点を高々一つ到達済みにできる。 全指定頂点への到達が完了する最少時刻と各時刻の伝播辺を求める。

## API

`tree_telephone_inform(parent,required)` は最小ラウンド数・各通話の時刻と両端を返す。

required は0/1。返り値の calls は (1始まりのラウンド, 発信元, 受信先)。列挙順は時刻順とは限らない。受信者は次のラウンドから発信できる。

親配列は0始まりで、根だけ `-1` とする。空の木、閉路、範囲外の親は `invalid_argument`。

## 計算量

$N$ は頂点数。 時間 $O(N\log N)$、補助領域 $O(N)$。

## なぜ正しいか

根から対象に至る辺以外は不要。子に連絡したあと残る時間を後順で求め、その時間が長い子から発信する。隣り合う2件の発信を入れ替えると、長いほうを先にしても終了時刻は増えない。

## 使用例

{% raw %}
~~~cpp
#include "daily/algorithm/TreeTelephoneInform.hpp"
#include <cassert>
int main() {
    using namespace eez::daily;
    std::vector<int> parent{-1,0,0,1}, target{0,0,1,1};
    auto s=tree_telephone_inform(parent,target);
    assert(s.rounds==2 && s.calls.size()==3);
}
~~~
{% endraw %}
