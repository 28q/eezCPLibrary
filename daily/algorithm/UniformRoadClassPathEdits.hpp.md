---
data:
  _extendedDependsOn:
  - icon: ':warning:'
    path: daily/algorithm/detail/TransportTree.hpp
    title: daily/algorithm/detail/TransportTree.hpp
  _extendedRequiredBy:
  - icon: ':warning:'
    path: tests/sequence_transport/batch2_18.cpp
    title: tests/sequence_transport/batch2_18.cpp
  - icon: ':warning:'
    path: tests/sequence_transport/official2_18.cpp
    title: tests/sequence_transport/official2_18.cpp
  _extendedVerifiedWith: []
  _isVerificationFailed: false
  _pathExtension: hpp
  _verificationStatusIcon: ':warning:'
  attributes:
    links:
    - https://28q.github.io/eezCPLibrary/daily/algorithm/UniformRoadClassPathEdits.hpp.html
    - https://github.com/28q/eezCPLibrary/blob/main/daily/algorithm/UniformRoadClassPathEdits.hpp
  bundledCode: "#line 2 \"daily/algorithm/UniformRoadClassPathEdits.hpp\"\n// https://28q.github.io/eezCPLibrary/daily/algorithm/UniformRoadClassPathEdits.hpp.html\n\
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
    \        }\n        check(order.size()==p.size());\n    }\n};\n}\n#line 4 \"daily/algorithm/UniformRoadClassPathEdits.hpp\"\
    \n#include <array>\n#include <bit>\n#include <utility>\n\nnamespace eez::daily\
    \ {\nclass UniformRoadClassPathEdits{\n    transport_detail::Tree tree_;std::vector<std::array<int,26>>\
    \ prefix_;std::vector<std::vector<int>> up_;\npublic:\n    UniformRoadClassPathEdits(const\
    \ std::vector<int>& p,const std::vector<int>& label):tree_(p),prefix_(p.size()){\n\
    \        using namespace transport_detail;check(label.size()==p.size() && label[tree_.root]==0);int\
    \ n=tree_.n,L=int(std::bit_width(unsigned(n)));\n        up_.assign(L,std::vector<int>(n));\n\
    \        for(int v:tree_.order){up_[0][v]=v==tree_.root?v:p[v];if(v!=tree_.root){check(label[v]>=1\
    \ && label[v]<=26);prefix_[v]=prefix_[p[v]];++prefix_[v][label[v]-1];}}\n    \
    \    for(int j=1;j<L;++j)for(int i=0;i<n;++i)up_[j][i]=up_[j-1][up_[j-1][i]];\n\
    \    }\n    std::pair<int,int> query(int a,int b)const{\n        int n=tree_.n;transport_detail::check(a>=0\
    \ && a<n && b>=0 && b<n);if(a==b)return {0,0};\n        int x=a,y=b;if(tree_.depth[x]<tree_.depth[y])std::swap(x,y);int\
    \ z=tree_.depth[x]-tree_.depth[y];\n        for(int i=0;z;++i,z/=2)if(z%2)x=up_[i][x];\n\
    \        if(x!=y){for(int j=int(up_.size())-1;j>=0;--j)if(up_[j][x]!=up_[j][y]){x=up_[j][x];y=up_[j][y];}x=up_[0][x];}\n\
    \        int total=0,most=0,color=0;\n        for(int i=0;i<26;++i){int c=(prefix_[a][i]-prefix_[x][i])+(prefix_[b][i]-prefix_[x][i]);total+=c;if(c>most){most=c;color=i+1;}}\n\
    \        return {total-most,color};\n    }\n};\n} // namespace eez::daily\n"
  code: "#pragma once  // eez CP Library: https://github.com/28q/eezCPLibrary/blob/main/daily/algorithm/UniformRoadClassPathEdits.hpp\n\
    // https://28q.github.io/eezCPLibrary/daily/algorithm/UniformRoadClassPathEdits.hpp.html\n\
    #include \"detail/TransportTree.hpp\"\n#include <array>\n#include <bit>\n#include\
    \ <utility>\n\nnamespace eez::daily {\nclass UniformRoadClassPathEdits{\n    transport_detail::Tree\
    \ tree_;std::vector<std::array<int,26>> prefix_;std::vector<std::vector<int>>\
    \ up_;\npublic:\n    UniformRoadClassPathEdits(const std::vector<int>& p,const\
    \ std::vector<int>& label):tree_(p),prefix_(p.size()){\n        using namespace\
    \ transport_detail;check(label.size()==p.size() && label[tree_.root]==0);int n=tree_.n,L=int(std::bit_width(unsigned(n)));\n\
    \        up_.assign(L,std::vector<int>(n));\n        for(int v:tree_.order){up_[0][v]=v==tree_.root?v:p[v];if(v!=tree_.root){check(label[v]>=1\
    \ && label[v]<=26);prefix_[v]=prefix_[p[v]];++prefix_[v][label[v]-1];}}\n    \
    \    for(int j=1;j<L;++j)for(int i=0;i<n;++i)up_[j][i]=up_[j-1][up_[j-1][i]];\n\
    \    }\n    std::pair<int,int> query(int a,int b)const{\n        int n=tree_.n;transport_detail::check(a>=0\
    \ && a<n && b>=0 && b<n);if(a==b)return {0,0};\n        int x=a,y=b;if(tree_.depth[x]<tree_.depth[y])std::swap(x,y);int\
    \ z=tree_.depth[x]-tree_.depth[y];\n        for(int i=0;z;++i,z/=2)if(z%2)x=up_[i][x];\n\
    \        if(x!=y){for(int j=int(up_.size())-1;j>=0;--j)if(up_[j][x]!=up_[j][y]){x=up_[j][x];y=up_[j][y];}x=up_[0][x];}\n\
    \        int total=0,most=0,color=0;\n        for(int i=0;i<26;++i){int c=(prefix_[a][i]-prefix_[x][i])+(prefix_[b][i]-prefix_[x][i]);total+=c;if(c>most){most=c;color=i+1;}}\n\
    \        return {total-most,color};\n    }\n};\n} // namespace eez::daily\n"
  dependsOn:
  - daily/algorithm/detail/TransportTree.hpp
  isVerificationFile: false
  path: daily/algorithm/UniformRoadClassPathEdits.hpp
  requiredBy:
  - tests/sequence_transport/batch2_18.cpp
  - tests/sequence_transport/official2_18.cpp
  timestamp: '2026-12-27 03:32:43+09:00'
  verificationStatus: LIBRARY_NO_TESTS
  verifiedWith: []
documentation_of: daily/algorithm/UniformRoadClassPathEdits.hpp
layout: document
title: "\u6728\u306E\u7D4C\u8DEF\u4E0A\u306E\u8FBA\u30E9\u30D9\u30EB\u3092\u540C\u5024\
  \u5316\u3059\u308B\u6700\u5C11\u70B9\u5909\u66F4"
---

## 問題

道路規格付き木の各二駅クエリに対し、その経路上の道路全てを同じ規格にするため個別に変更する最少本数を求める。

## API

`UniformRoadClassPathEdits(parent, label)` に根は 0、親辺の規格は 1～26。`query(a,b)` は `(変更本数, 規格)`。同率なら小さい規格、空路では `(0,0)`。各問は独立。

## 計算量

構築 $O(N(26+\log N))$ 時間・空間、各問 $O(26+\log N)$ 時間。

## なぜ正しいか

両端の根までの規格別本数から最浅共通祖先までの共通部分を二回除けば経路上の頻度になる。最頻規格だけを残して他を変える方法が最適である。

## 使用例

{% raw %}
~~~cpp
#include "daily/algorithm/UniformRoadClassPathEdits.hpp"
#include <cassert>
int main() {
    using namespace eez::daily;
    UniformRoadClassPathEdits e({-1,0,1,1},{0,2,3,2});
    assert(e.query(0,2)==std::make_pair(1,2));
}
~~~
{% endraw %}
