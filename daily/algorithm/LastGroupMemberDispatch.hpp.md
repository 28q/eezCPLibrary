---
data:
  _extendedDependsOn:
  - icon: ':warning:'
    path: daily/algorithm/detail/TransportTree.hpp
    title: daily/algorithm/detail/TransportTree.hpp
  _extendedRequiredBy:
  - icon: ':warning:'
    path: tests/sequence_transport/batch2_33.cpp
    title: tests/sequence_transport/batch2_33.cpp
  - icon: ':warning:'
    path: tests/sequence_transport/official2_33.cpp
    title: tests/sequence_transport/official2_33.cpp
  _extendedVerifiedWith: []
  _isVerificationFailed: false
  _pathExtension: hpp
  _verificationStatusIcon: ':warning:'
  attributes:
    links:
    - https://28q.github.io/eezCPLibrary/daily/algorithm/LastGroupMemberDispatch.hpp.html
    - https://github.com/28q/eezCPLibrary/blob/main/daily/algorithm/LastGroupMemberDispatch.hpp
  bundledCode: "#line 2 \"daily/algorithm/LastGroupMemberDispatch.hpp\"\n// https://28q.github.io/eezCPLibrary/daily/algorithm/LastGroupMemberDispatch.hpp.html\n\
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
    \        }\n        check(order.size()==p.size());\n    }\n};\n}\n#line 4 \"daily/algorithm/LastGroupMemberDispatch.hpp\"\
    \n\nnamespace eez::daily {\nstruct LastGroupMemberDispatch {\n    static std::vector<int>\
    \ members(int n,const std::vector<std::vector<int>>& groups,std::span<const int>\
    \ seed){\n        using namespace transport_detail;check(n>=0);int m=size(groups.size());std::vector<std::vector<int>>member(n);std::vector<int>last(n,-1),count(m),val(m);\n\
    \        for(int j=0;j<m;++j){count[j]=size(groups[j].size());check(count[j]>=2);for(int\
    \ x:groups[j]){check(0<=x&&x<n&&last[x]!=j);last[x]=j;member[x].push_back(j);val[j]^=x;}}\n\
    \        std::vector<bool> seen(n);std::vector<int>q;auto offer=[&](int x){if(!seen[x]){seen[x]=true;q.push_back(x);}};\n\
    \        for(int x:seed){check(0<=x&&x<n);offer(x);}for(std::size_t i=0;i<q.size();++i){int\
    \ x=q[i];for(int j:member[x]){val[j]^=x;if(--count[j]==1)offer(val[j]);}}\n  \
    \      q.clear();for(int x=0;x<n;++x)if(seen[x])q.push_back(x);\n        return\
    \ q;\n    }\n};\n} // namespace eez::daily\n"
  code: "#pragma once  // eez CP Library: https://github.com/28q/eezCPLibrary/blob/main/daily/algorithm/LastGroupMemberDispatch.hpp\n\
    // https://28q.github.io/eezCPLibrary/daily/algorithm/LastGroupMemberDispatch.hpp.html\n\
    #include \"detail/TransportTree.hpp\"\n\nnamespace eez::daily {\nstruct LastGroupMemberDispatch\
    \ {\n    static std::vector<int> members(int n,const std::vector<std::vector<int>>&\
    \ groups,std::span<const int> seed){\n        using namespace transport_detail;check(n>=0);int\
    \ m=size(groups.size());std::vector<std::vector<int>>member(n);std::vector<int>last(n,-1),count(m),val(m);\n\
    \        for(int j=0;j<m;++j){count[j]=size(groups[j].size());check(count[j]>=2);for(int\
    \ x:groups[j]){check(0<=x&&x<n&&last[x]!=j);last[x]=j;member[x].push_back(j);val[j]^=x;}}\n\
    \        std::vector<bool> seen(n);std::vector<int>q;auto offer=[&](int x){if(!seen[x]){seen[x]=true;q.push_back(x);}};\n\
    \        for(int x:seed){check(0<=x&&x<n);offer(x);}for(std::size_t i=0;i<q.size();++i){int\
    \ x=q[i];for(int j:member[x]){val[j]^=x;if(--count[j]==1)offer(val[j]);}}\n  \
    \      q.clear();for(int x=0;x<n;++x)if(seen[x])q.push_back(x);\n        return\
    \ q;\n    }\n};\n} // namespace eez::daily\n"
  dependsOn:
  - daily/algorithm/detail/TransportTree.hpp
  isVerificationFile: false
  path: daily/algorithm/LastGroupMemberDispatch.hpp
  requiredBy:
  - tests/sequence_transport/batch2_33.cpp
  - tests/sequence_transport/official2_33.cpp
  timestamp: '2026-12-27 18:35:28+09:00'
  verificationStatus: LIBRARY_NO_TESTS
  verifiedWith: []
documentation_of: daily/algorithm/LastGroupMemberDispatch.hpp
layout: document
title: "\u73ED\u306E\u6B8B\u308A\u4E00\u4EBA\u3082\u547C\u3076\u898F\u5247\u3067\u5FC5\
  \u8981\u306B\u306A\u308B\u6700\u5C0F\u306E\u62DB\u96C6\u96C6\u5408"
---

## 問題

複数の班と初期参加者が与えられる。班内で未参加が一人になればその人を招集する。全ての班で規則を満たす最小参加集合を求める。

## API

`members(n, groups, seed)` は最小集合を番号昇順で返す。班内の人は相異なる 0 始まりで、各班に二人以上必要。初期招集列の重複は許す。

## 計算量

名簿の記載総数を $L$、班数を $G$、初期列長を $S$ として時間 $O(N+G+L+S)$、空間 $O(N+G+L)$。

## なぜ正しいか

一人の追加で影響されるのは所属班だけである。各班の未招集数と未招集番号の XOR を持つと、人数が一になった瞬間に残る番号が分かる。新たに必要になった人だけをキューに入れる。取り込むのはいずれも規則により強制された人で、最後は規則を満たすため最小集合となる。

## 使用例

{% raw %}
~~~cpp
#include "daily/algorithm/LastGroupMemberDispatch.hpp"
#include <cassert>
int main() {
    using namespace eez::daily;
    std::vector<std::vector<int>> groups{{0,2},{2,3},{0,2,3,1}};std::vector<int> seed{0};
    assert(LastGroupMemberDispatch::members(5,groups,seed).size()==4);
}
~~~
{% endraw %}
