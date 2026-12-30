---
data:
  _extendedDependsOn:
  - icon: ':warning:'
    path: daily/algorithm/detail/TransportTree.hpp
    title: daily/algorithm/detail/TransportTree.hpp
  - icon: ':warning:'
    path: daily/tree/LinkCutPathFold.hpp
    title: "\u8FBA\u306E\u8FFD\u52A0\u30FB\u524A\u9664\u304C\u3067\u304D\u308B\u68EE\
      \u306E\u30D1\u30B9\u96C6\u7D04 (LinkCutPathFold)"
  _extendedRequiredBy:
  - icon: ':warning:'
    path: tests/sequence_transport/batch2_24.cpp
    title: tests/sequence_transport/batch2_24.cpp
  - icon: ':warning:'
    path: tests/sequence_transport/official2_24.cpp
    title: tests/sequence_transport/official2_24.cpp
  _extendedVerifiedWith: []
  _isVerificationFailed: false
  _pathExtension: hpp
  _verificationStatusIcon: ':warning:'
  attributes:
    links:
    - https://28q.github.io/eezCPLibrary/daily/algorithm/OrderedTrainCouplingYard.hpp.html
    - https://github.com/28q/eezCPLibrary/blob/main/daily/algorithm/OrderedTrainCouplingYard.hpp
  bundledCode: "#line 2 \"daily/algorithm/OrderedTrainCouplingYard.hpp\"\n// https://28q.github.io/eezCPLibrary/daily/algorithm/OrderedTrainCouplingYard.hpp.html\n\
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
    \        }\n        check(order.size()==p.size());\n    }\n};\n}\n#line 2 \"daily/tree/LinkCutPathFold.hpp\"\
    \n// https://28q.github.io/eezCPLibrary/daily/tree/LinkCutPathFold.hpp.html\n\
    #line 4 \"daily/tree/LinkCutPathFold.hpp\"\n#include <cstddef>\n#line 6 \"daily/tree/LinkCutPathFold.hpp\"\
    \n#include <optional>\n#line 9 \"daily/tree/LinkCutPathFold.hpp\"\n#include <utility>\n\
    #line 11 \"daily/tree/LinkCutPathFold.hpp\"\n\nnamespace eez::daily {\n\n// The\
    \ represented graph is an undirected forest. Op combines the left word\n// with\
    \ the right word and is associative with the supplied identity.\ntemplate<class\
    \ T,class Op>\nclass LinkCutPathFold {\n    struct Node {\n        T value,forward,backward;\n\
    \        int child[2]{},parent = 0,size = 1;\n        bool reversed = false;\n\
    \    };\n    Op op;\n    std::vector<Node> node;\n    std::vector<int> stack;\n\
    \n    int id(int v) const {\n        if (v < 0 || static_cast<std::size_t>(v)\
    \ >= node.size()-1)\n            throw std::out_of_range(\"link-cut vertex\");\n\
    \        return v+1;\n    }\n    bool aux_root(int x) const {\n        const int\
    \ p = node[x].parent;\n        return !p || (node[p].child[0] != x && node[p].child[1]\
    \ != x);\n    }\n    void pull(int x) {\n        auto& v = node[x];\n        const\
    \ auto& l = node[v.child[0]];\n        const auto& r = node[v.child[1]];\n   \
    \     v.size = 1+l.size+r.size;\n        v.forward = op(op(l.forward,v.value),r.forward);\n\
    \        v.backward = op(op(r.backward,v.value),l.backward);\n    }\n    void\
    \ flip(int x) {\n        if (!x) return;\n        auto& v = node[x];\n       \
    \ std::swap(v.child[0],v.child[1]);\n        std::swap(v.forward,v.backward);\n\
    \        v.reversed = !v.reversed;\n    }\n    void push(int x) {\n        auto&\
    \ v = node[x];\n        if (v.reversed) {\n            flip(v.child[0]); flip(v.child[1]);\n\
    \            v.reversed = false;\n        }\n    }\n    void rotate(int x) {\n\
    \        const int p = node[x].parent,g = node[p].parent,d = node[p].child[1]\
    \ == x;\n        const int b = node[x].child[1-d];\n        if (!aux_root(p))\
    \ node[g].child[node[g].child[1] == p] = x;\n        node[x].parent = g;\n   \
    \     node[x].child[1-d] = p; node[p].parent = x;\n        node[p].child[d] =\
    \ b;\n        if (b) node[b].parent = p;\n        pull(p); pull(x);\n    }\n \
    \   void splay(int x) {\n        stack.clear(); stack.push_back(x);\n        for\
    \ (int u = x; !aux_root(u);) { u = node[u].parent; stack.push_back(u); }\n   \
    \     for (auto i = stack.rbegin(); i != stack.rend(); ++i) push(*i);\n      \
    \  while (!aux_root(x)) {\n            const int p = node[x].parent,g = node[p].parent;\n\
    \            if (!aux_root(p)) {\n                const bool zigzig = (node[p].child[1]\
    \ == x) == (node[g].child[1] == p);\n                rotate(zigzig ? p : x);\n\
    \            }\n            rotate(x);\n        }\n    }\n    void access(int\
    \ x) {\n        int last = 0;\n        for (int y = x; y; y = node[y].parent)\
    \ {\n            splay(y);\n            node[y].child[1] = last;\n           \
    \ if (last) node[last].parent = y;\n            pull(y); last = y;\n        }\n\
    \        splay(x);\n    }\n    void make_root(int x) { access(x); flip(x); }\n\
    \    int find_root(int x) {\n        access(x);\n        while (node[x].child[0])\
    \ {\n            push(x);\n            x = node[x].child[0];\n        }\n    \
    \    splay(x);\n        return x;\n    }\n    bool expose(int x,int y) {\n   \
    \     make_root(x);\n        if (find_root(y) != x) return false;\n        access(y);\n\
    \        return true;\n    }\n    int select(int x,int k) {\n        for (;;)\
    \ {\n            push(x);\n            const int l = node[x].child[0],m = node[l].size;\n\
    \            if (k < m) x = l;\n            else if (k > m) { k -= m+1; x = node[x].child[1];\
    \ }\n            else { splay(x); return x; }\n        }\n    }\n\npublic:\n \
    \   LinkCutPathFold(std::span<const T> values,T identity,Op combine) : op(std::move(combine))\
    \ {\n        if (values.size() > static_cast<std::size_t>(std::numeric_limits<int>::max()))\n\
    \            throw std::length_error(\"link-cut forest size\");\n        node.reserve(values.size()+1);\n\
    \        node.push_back({identity,identity,identity,{},0,0,false});\n        for\
    \ (const auto& x : values) node.push_back({x,x,x});\n    }\n    int size() const\
    \ { return static_cast<int>(node.size()-1); }\n    bool connected(int u,int v)\
    \ {\n        const int x = id(u),y = id(v);\n        return x == y || find_root(x)\
    \ == find_root(y);\n    }\n    bool link(int u,int v) {\n        const int x =\
    \ id(u),y = id(v);\n        if (x == y) return false;\n        make_root(x);\n\
    \        if (find_root(y) == x) return false;\n        node[x].parent = y;\n \
    \       return true;\n    }\n    bool cut(int u,int v) {\n        const int x\
    \ = id(u),y = id(v);\n        if (x == y) return false;\n        make_root(x);\
    \ access(y);\n        if (node[y].child[0] != x || node[x].child[1]) return false;\n\
    \        node[y].child[0] = 0; node[x].parent = 0;\n        pull(y);\n       \
    \ return true;\n    }\n    void set(int v,T x) {\n        const int u = id(v);\n\
    \        access(u);\n        node[u].value = std::move(x);\n        pull(u);\n\
    \    }\n    std::optional<T> fold(int u,int v) {\n        const int x = id(u),y\
    \ = id(v);\n        if (!expose(x,y)) return std::nullopt;\n        return node[y].forward;\n\
    \    }\n    std::optional<int> path_size(int u,int v) {\n        const int x =\
    \ id(u),y = id(v);\n        if (!expose(x,y)) return std::nullopt;\n        return\
    \ node[y].size;\n    }\n    std::optional<int> kth_on_path(int u,int v,int k)\
    \ {\n        const int x = id(u),y = id(v);\n        if (k < 0 || !expose(x,y)\
    \ || k >= node[y].size) return std::nullopt;\n        return select(y,k)-1;\n\
    \    }\n};\n\n} // namespace eez::daily\n#line 5 \"daily/algorithm/OrderedTrainCouplingYard.hpp\"\
    \n#include <functional>\n\nnamespace eez::daily {\nclass OrderedTrainCouplingYard{\n\
    \    std::vector<int> prev_,next_;LinkCutPathFold<int,std::plus<int>> forest_;\n\
    \    static std::size_t count(int n){transport_detail::check(n>=0);return static_cast<std::size_t>(n);}\n\
    \    void check_car(int v) const{transport_detail::check(v>=0 && static_cast<std::size_t>(v)<prev_.size());}\n\
    public:\n    explicit OrderedTrainCouplingYard(int n):prev_(count(n),-1),next_(count(n),-1),forest_(std::vector<int>(count(n)),0,std::plus<int>{}){}\n\
    \    bool couple(int tail,int head){check_car(tail);check_car(head);if(next_[tail]>=0\
    \ || prev_[head]>=0 || !forest_.link(tail,head))return false;next_[tail]=head;prev_[head]=tail;return\
    \ true;}\n    bool uncouple(int front,int back){check_car(front);check_car(back);if(next_[front]!=back\
    \ || !forest_.cut(front,back))return false;next_[front]=prev_[back]=-1;return\
    \ true;}\n    std::vector<int> train(int v) const{check_car(v);while(prev_[v]>=0)v=prev_[v];std::vector<int>\
    \ out;for(;v>=0;v=next_[v])out.push_back(v);return out;}\n};\n} // namespace eez::daily\n"
  code: "#pragma once  // eez CP Library: https://github.com/28q/eezCPLibrary/blob/main/daily/algorithm/OrderedTrainCouplingYard.hpp\n\
    // https://28q.github.io/eezCPLibrary/daily/algorithm/OrderedTrainCouplingYard.hpp.html\n\
    #include \"detail/TransportTree.hpp\"\n#include \"../tree/LinkCutPathFold.hpp\"\
    \n#include <functional>\n\nnamespace eez::daily {\nclass OrderedTrainCouplingYard{\n\
    \    std::vector<int> prev_,next_;LinkCutPathFold<int,std::plus<int>> forest_;\n\
    \    static std::size_t count(int n){transport_detail::check(n>=0);return static_cast<std::size_t>(n);}\n\
    \    void check_car(int v) const{transport_detail::check(v>=0 && static_cast<std::size_t>(v)<prev_.size());}\n\
    public:\n    explicit OrderedTrainCouplingYard(int n):prev_(count(n),-1),next_(count(n),-1),forest_(std::vector<int>(count(n)),0,std::plus<int>{}){}\n\
    \    bool couple(int tail,int head){check_car(tail);check_car(head);if(next_[tail]>=0\
    \ || prev_[head]>=0 || !forest_.link(tail,head))return false;next_[tail]=head;prev_[head]=tail;return\
    \ true;}\n    bool uncouple(int front,int back){check_car(front);check_car(back);if(next_[front]!=back\
    \ || !forest_.cut(front,back))return false;next_[front]=prev_[back]=-1;return\
    \ true;}\n    std::vector<int> train(int v) const{check_car(v);while(prev_[v]>=0)v=prev_[v];std::vector<int>\
    \ out;for(;v>=0;v=next_[v])out.push_back(v);return out;}\n};\n} // namespace eez::daily\n"
  dependsOn:
  - daily/algorithm/detail/TransportTree.hpp
  - daily/tree/LinkCutPathFold.hpp
  isVerificationFile: false
  path: daily/algorithm/OrderedTrainCouplingYard.hpp
  requiredBy:
  - tests/sequence_transport/batch2_24.cpp
  - tests/sequence_transport/official2_24.cpp
  timestamp: '2026-12-27 17:29:11+09:00'
  verificationStatus: LIBRARY_NO_TESTS
  verifiedWith: []
documentation_of: daily/algorithm/OrderedTrainCouplingYard.hpp
layout: document
title: "\u9023\u7D50\u5217\u306E\u672B\u5C3E\u30FB\u5148\u982D\u9023\u7D50\u3068\u96A3\
  \u63A5\u7B87\u6240\u5206\u5272\u30FB\u6240\u5C5E\u5217\u7167\u4F1A"
---

## 問題

初めは単独の車両を、指定された前編成の末尾と後編成の先頭で連結し、指定した隣接二両で切り離す。ある車両が属する全編成を先頭順に取得する。

## API

`OrderedTrainCouplingYard(n)`、`couple(tail,head)`、`uncouple(front,back)`、`train(v)`。端でない・同一編成の連結等は変更せず `false`。切離しの順序も確認する。

## 計算量

構築 $O(N)$、連結・切離しは償却 $O(\log N)$。長さ $L$ の編成出力は $O(L)$。記憶 $O(N)$。

## なぜ正しいか

各車両の直前・直後を持てば、連結・切離しは端の参照二つを書き換えるだけ。循環編成を防ぐため、動的森で同じ編成への連結を拒否する。出力は先頭まで戻ってから後続を列挙する。

## 使用例

{% raw %}
~~~cpp
#include "daily/algorithm/OrderedTrainCouplingYard.hpp"
#include <cassert>
int main() {
    using namespace eez::daily;
    OrderedTrainCouplingYard y(3);
    assert(y.couple(2,1) && y.couple(0,2) && !y.couple(1,0));
    assert((y.train(2)==std::vector<int>{0,2,1}) && y.uncouple(2,1));
}
~~~
{% endraw %}
