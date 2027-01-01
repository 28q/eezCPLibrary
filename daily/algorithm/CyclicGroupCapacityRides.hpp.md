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
    - https://28q.github.io/eezCPLibrary/daily/algorithm/CyclicGroupCapacityRides.hpp.html
    - https://github.com/28q/eezCPLibrary/blob/main/daily/algorithm/CyclicGroupCapacityRides.hpp
  bundledCode: "#line 2 \"daily/algorithm/CyclicGroupCapacityRides.hpp\"\n// https://28q.github.io/eezCPLibrary/daily/algorithm/CyclicGroupCapacityRides.hpp.html\n\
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
    \        }\n        check(order.size()==p.size());\n    }\n};\n}\n#line 4 \"daily/algorithm/CyclicGroupCapacityRides.hpp\"\
    \n\nnamespace eez::daily {\nstruct CyclicGroupCapacityRides {\n    using U=std::uint64_t;struct\
    \ Result{U boardings;int next;};\n    static Result run(std::span<const std::uint32_t>\
    \ a,U cap,U rides){\n        using namespace transport_detail;int n=size(a.size());check(n>0);for(auto\
    \ v:a)check(v>0&&v<=cap);\n        std::vector<int> next(n);std::vector<U> load(n),seen(n),before(n);std::vector<bool>\
    \ done(n);\n        std::size_t r=0;U sum=0;for(std::size_t l=0;l<a.size();++l){while(r-l<a.size()&&a[r%a.size()]<=cap-sum){sum+=a[r%a.size()];++r;}\n\
    \            load[l]=sum;next[l]=int(r%a.size());sum-=a[l];}\n        int h=0;U\
    \ count=0,total=0;while(count<rides&&!done[h]){done[h]=true;seen[h]=count;before[h]=total;total=add(total,load[h]);h=next[h];++count;}\n\
    \        if(count<rides){U len=count-seen[h],gain=total-before[h],q=(rides-count)/len;\n\
    \            if(q&&gain>(std::numeric_limits<U>::max()-total)/q)throw std::overflow_error(\"\
    cumulative boardings\");\n            total+=q*gain;count+=q*len;while(count<rides){total=add(total,load[h]);h=next[h];++count;}}\n\
    \        return {total,h};\n    }\n};\n} // namespace eez::daily\n"
  code: "#pragma once  // eez CP Library: https://github.com/28q/eezCPLibrary/blob/main/daily/algorithm/CyclicGroupCapacityRides.hpp\n\
    // https://28q.github.io/eezCPLibrary/daily/algorithm/CyclicGroupCapacityRides.hpp.html\n\
    #include \"detail/TransportTree.hpp\"\n\nnamespace eez::daily {\nstruct CyclicGroupCapacityRides\
    \ {\n    using U=std::uint64_t;struct Result{U boardings;int next;};\n    static\
    \ Result run(std::span<const std::uint32_t> a,U cap,U rides){\n        using namespace\
    \ transport_detail;int n=size(a.size());check(n>0);for(auto v:a)check(v>0&&v<=cap);\n\
    \        std::vector<int> next(n);std::vector<U> load(n),seen(n),before(n);std::vector<bool>\
    \ done(n);\n        std::size_t r=0;U sum=0;for(std::size_t l=0;l<a.size();++l){while(r-l<a.size()&&a[r%a.size()]<=cap-sum){sum+=a[r%a.size()];++r;}\n\
    \            load[l]=sum;next[l]=int(r%a.size());sum-=a[l];}\n        int h=0;U\
    \ count=0,total=0;while(count<rides&&!done[h]){done[h]=true;seen[h]=count;before[h]=total;total=add(total,load[h]);h=next[h];++count;}\n\
    \        if(count<rides){U len=count-seen[h],gain=total-before[h],q=(rides-count)/len;\n\
    \            if(q&&gain>(std::numeric_limits<U>::max()-total)/q)throw std::overflow_error(\"\
    cumulative boardings\");\n            total+=q*gain;count+=q*len;while(count<rides){total=add(total,load[h]);h=next[h];++count;}}\n\
    \        return {total,h};\n    }\n};\n} // namespace eez::daily\n"
  dependsOn:
  - daily/algorithm/detail/TransportTree.hpp
  isVerificationFile: false
  path: daily/algorithm/CyclicGroupCapacityRides.hpp
  requiredBy:
  - tests/sequence_transport/batch2_31.cpp
  - tests/sequence_transport/official2_31.cpp
  timestamp: '2026-12-27 18:35:28+09:00'
  verificationStatus: LIBRARY_NO_TESTS
  verifiedWith: []
documentation_of: daily/algorithm/CyclicGroupCapacityRides.hpp
layout: document
title: "\u5BB9\u91CF\u4E0A\u9650\u4ED8\u304D\u5DE1\u56DE\u63A5\u982D\u8F9E\u79FB\u52D5\
  \u306E\u7D2F\u8A08\u9078\u629E\u8981\u7D20\u91CD\u307F"
---

## 問題

正の団体人数の列、定員、運行回数が与えられる。毎回、先頭から乗れるだけの団体を載せ、降車後に同順で列の末尾に戻す。途中で団体を分割しない場合の延べ輸送人数を求める。

## API

`run(group, capacity, rides)` は `{boardings, next}` を返す。非空列の正の団体サイズは定員以下。0 便にも対応。累計が `uint64_t` に収まらなければ `overflow_error`。

## 計算量

団体数を $N$ として時間・空間 $O(N)$。便数の大きさに依存しない。

## なぜ正しいか

各先頭から入る連続団体の最大範囲と次の先頭は、正の人数を使って尺取りでまとめて求められる。運行状態は先頭だけで決まるので、一度出た先頭に戻ったら周回一回の人数と便数を使ってまとめて進め、最後の端数だけを走査する。

## 使用例

{% raw %}
~~~cpp
#include "daily/algorithm/CyclicGroupCapacityRides.hpp"
#include <cassert>
int main() {
    using namespace eez::daily;
    std::vector<std::uint32_t> a{1,4,2,1};auto v=CyclicGroupCapacityRides::run(a,6,4);
    assert(v.boardings==21 && v.next==2);
}
~~~
{% endraw %}
