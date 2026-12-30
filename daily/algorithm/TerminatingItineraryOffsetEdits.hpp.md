---
data:
  _extendedDependsOn:
  - icon: ':warning:'
    path: daily/algorithm/detail/TransportTree.hpp
    title: daily/algorithm/detail/TransportTree.hpp
  _extendedRequiredBy:
  - icon: ':warning:'
    path: tests/sequence_transport/batch2_37.cpp
    title: tests/sequence_transport/batch2_37.cpp
  - icon: ':warning:'
    path: tests/sequence_transport/official2_37.cpp
    title: tests/sequence_transport/official2_37.cpp
  _extendedVerifiedWith: []
  _isVerificationFailed: false
  _pathExtension: hpp
  _verificationStatusIcon: ':warning:'
  attributes:
    links:
    - https://28q.github.io/eezCPLibrary/daily/algorithm/TerminatingItineraryOffsetEdits.hpp.html
    - https://github.com/28q/eezCPLibrary/blob/main/daily/algorithm/TerminatingItineraryOffsetEdits.hpp
  bundledCode: "#line 2 \"daily/algorithm/TerminatingItineraryOffsetEdits.hpp\"\n\
    // https://28q.github.io/eezCPLibrary/daily/algorithm/TerminatingItineraryOffsetEdits.hpp.html\n\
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
    \        }\n        check(order.size()==p.size());\n    }\n};\n}\n#line 4 \"daily/algorithm/TerminatingItineraryOffsetEdits.hpp\"\
    \n\nnamespace eez::daily {\nstruct TerminatingItineraryOffsetEdits {\n    static\
    \ std::uint64_t count(const std::vector<std::int32_t>& offset) {\n        using\
    \ namespace transport_detail;int n=size(offset.size());if(!n)return 0;std::vector<int>to(n,n);\n\
    \        std::vector<std::vector<int>>rev(std::size_t(n)+1);\n        for(int\
    \ v=0;v<n;++v){auto u=std::int64_t(v)+offset[v];if(u>=0&&u<n)to[v]=static_cast<int>(u);rev[to[v]].push_back(v);}\n\
    \        std::vector<int>q{n};std::vector<U>sub(std::size_t(n)+1);\n        for(std::size_t\
    \ k=0;k<q.size();++k)for(int v:rev[q[k]])q.push_back(v);\n        for(std::size_t\
    \ k=q.size();k-- >1;){int v=q[k];++sub[v];sub[to[v]]+=sub[v];}\n        std::vector<char>visited(n);int\
    \ v=0;U total=0,steps=0;\n        while(v<n&&!visited[v]){visited[v]=1;++steps;total+=U(n)+1+sub[n]-sub[v];v=to[v];}\n\
    \        if(v==n)total+=(U(n)-steps)*(2*U(n)+1);\n        return total;\n    }\n\
    };\n} // namespace eez::daily\n"
  code: "#pragma once  // eez CP Library: https://github.com/28q/eezCPLibrary/blob/main/daily/algorithm/TerminatingItineraryOffsetEdits.hpp\n\
    // https://28q.github.io/eezCPLibrary/daily/algorithm/TerminatingItineraryOffsetEdits.hpp.html\n\
    #include \"detail/TransportTree.hpp\"\n\nnamespace eez::daily {\nstruct TerminatingItineraryOffsetEdits\
    \ {\n    static std::uint64_t count(const std::vector<std::int32_t>& offset) {\n\
    \        using namespace transport_detail;int n=size(offset.size());if(!n)return\
    \ 0;std::vector<int>to(n,n);\n        std::vector<std::vector<int>>rev(std::size_t(n)+1);\n\
    \        for(int v=0;v<n;++v){auto u=std::int64_t(v)+offset[v];if(u>=0&&u<n)to[v]=static_cast<int>(u);rev[to[v]].push_back(v);}\n\
    \        std::vector<int>q{n};std::vector<U>sub(std::size_t(n)+1);\n        for(std::size_t\
    \ k=0;k<q.size();++k)for(int v:rev[q[k]])q.push_back(v);\n        for(std::size_t\
    \ k=q.size();k-- >1;){int v=q[k];++sub[v];sub[to[v]]+=sub[v];}\n        std::vector<char>visited(n);int\
    \ v=0;U total=0,steps=0;\n        while(v<n&&!visited[v]){visited[v]=1;++steps;total+=U(n)+1+sub[n]-sub[v];v=to[v];}\n\
    \        if(v==n)total+=(U(n)-steps)*(2*U(n)+1);\n        return total;\n    }\n\
    };\n} // namespace eez::daily\n"
  dependsOn:
  - daily/algorithm/detail/TransportTree.hpp
  isVerificationFile: false
  path: daily/algorithm/TerminatingItineraryOffsetEdits.hpp
  requiredBy:
  - tests/sequence_transport/batch2_37.cpp
  - tests/sequence_transport/official2_37.cpp
  timestamp: '2026-12-28 17:18:14+09:00'
  verificationStatus: LIBRARY_NO_TESTS
  verifiedWith: []
documentation_of: daily/algorithm/TerminatingItineraryOffsetEdits.hpp
layout: document
title: "\u6A5F\u80FD\u30B0\u30E9\u30D5\u306E\u4E00\u30AA\u30D5\u30BB\u30C3\u30C8\u5909\
  \u66F4\u3067\u7BC4\u56F2\u5916\u3078\u5230\u9054\u3059\u308B\u9078\u629E\u6570"
---

## 問題

位置ごとの固定オフセットが与えられる。位置と新しいオフセットを一つ選び書き換えた後、先頭発の反復移動が範囲外で終了する選択数を求める。

## API

`TerminatingItineraryOffsetEdits::count(offset)` は `uint64_t` を返す。位置は $[0,N)$、0 から開始し、現在位置に `offset[i]` を加える。変更値は $[-N,N]$ の整数から選ぶ。

## 計算量

時間・空間ともに $O(N)$。

## なぜ正しいか

全範囲外の移動先を一つの終端とし、その逆向き木で終わる頂点と各部分木サイズを求める。元の軌道を通らない位置の変更は結果を変えない。通る位置 $x$ の置換では、範囲外へ向かう値が常に $N+1$ 通り。内部への遷移は終端に至る頂点のうち、途中で再び $x$ を通らないものだけが成功し、該当する逆部分木を引けばよい。

## 使用例

{% raw %}
~~~cpp
#include "daily/algorithm/TerminatingItineraryOffsetEdits.hpp"
#include <cassert>
int main() {
    using namespace eez::daily;
    std::vector<std::int32_t> a{0};
    assert(TerminatingItineraryOffsetEdits::count(a)==2);
}
~~~
{% endraw %}
