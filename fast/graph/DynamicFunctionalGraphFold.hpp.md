---
data:
  _extendedDependsOn:
  - icon: ':warning:'
    path: daily/graph/DynamicFunctionalGraph.hpp
    title: "\u884C\u304D\u5148\u3092\u66F4\u65B0\u3067\u304D\u308B\u95A2\u6570\u30B0\
      \u30E9\u30D5 (DynamicFunctionalGraph)"
  _extendedRequiredBy:
  - icon: ':warning:'
    path: benchmarks/dynamic_functional_graph_fold.cpp
    title: benchmarks/dynamic_functional_graph_fold.cpp
  - icon: ':warning:'
    path: tests/fast_dynamic_functional_graph_fold.cpp
    title: tests/fast_dynamic_functional_graph_fold.cpp
  _extendedVerifiedWith: []
  _isVerificationFailed: false
  _pathExtension: hpp
  _verificationStatusIcon: ':warning:'
  attributes:
    links:
    - https://28q.github.io/eezCPLibrary/fast/graph/DynamicFunctionalGraphFold.hpp.html
    - https://github.com/28q/eezCPLibrary/blob/main/fast/graph/DynamicFunctionalGraphFold.hpp
  bundledCode: "#line 2 \"fast/graph/DynamicFunctionalGraphFold.hpp\"\n// https://28q.github.io/eezCPLibrary/fast/graph/DynamicFunctionalGraphFold.hpp.html\n\
    #line 2 \"daily/graph/DynamicFunctionalGraph.hpp\"\n// https://28q.github.io/eezCPLibrary/daily/graph/DynamicFunctionalGraph.hpp.html\n\
    #include <cstddef>\n#include <cstdint>\n#include <limits>\n#include <span>\n#include\
    \ <stdexcept>\n#include <type_traits>\n#include <utility>\n#include <vector>\n\
    \nnamespace eez::daily {\n\nstruct DynamicFunctionalOrbit { int entry,tail_length,cycle_length;\
    \ };\n\nnamespace detail {\n\nstruct EmptyFunctionalGraphFold {};\n\n// A rooted\
    \ forest with one omitted outgoing edge per functional cycle.\n// Augmentation\
    \ sees only the two auxiliary children, never virtual children.\ntemplate<class\
    \ Augmentation>\nclass DynamicFunctionalGraphCore {\nprotected:\n    [[no_unique_address]]\
    \ Augmentation augmentation_;\n    struct Node { int child[2]{},parent = 0,size\
    \ = 1; };\n    std::vector<Node> node;\n    std::vector<int> extra, successor;\
    \ // internal IDs start at 1; zero is absent.\n\n    static std::size_t checked(std::size_t\
    \ n) {\n        if (n > static_cast<std::size_t>(std::numeric_limits<int>::max()))\n\
    \            throw std::length_error(\"functional graph too large\");\n      \
    \  return n+1;\n    }\n    int index(int v) const {\n        if (v < 0 || static_cast<std::size_t>(v)\
    \ >= successor.size())\n            throw std::out_of_range(\"dynamic functional\
    \ graph vertex\");\n        return v+1;\n    }\n    bool aux_root(int x) const\
    \ {\n        const int p = node[x].parent;\n        return !p || (node[p].child[0]\
    \ != x && node[p].child[1] != x);\n    }\n    void pull(int x) {\n        node[x].size\
    \ = 1+node[node[x].child[0]].size+node[node[x].child[1]].size;\n        if constexpr\
    \ (!std::is_same_v<Augmentation,EmptyFunctionalGraphFold>)\n            augmentation_.pull(x,node[x].child[0],node[x].child[1]);\n\
    \    }\n    void rotate(int x) {\n        const int p = node[x].parent,g = node[p].parent,d\
    \ = node[p].child[1] == x;\n        const int b = node[x].child[1-d];\n      \
    \  if (!aux_root(p)) node[g].child[node[g].child[1] == p] = x;\n        node[x].parent\
    \ = g;\n        node[x].child[1-d] = p; node[p].parent = x;\n        node[p].child[d]\
    \ = b;\n        if (b) node[b].parent = p;\n        pull(p); pull(x);\n    }\n\
    \    void splay(int x) {\n        while (!aux_root(x)) {\n            const int\
    \ p = node[x].parent,g = node[p].parent;\n            if (!aux_root(p)) {\n  \
    \              const bool zigzig = (node[p].child[1] == x) == (node[g].child[1]\
    \ == p);\n                rotate(zigzig ? p : x);\n            }\n           \
    \ rotate(x);\n        }\n    }\n    int access(int x) {\n        int last = 0;\n\
    \        for (int y = x; y; y = node[y].parent) {\n            splay(y);\n   \
    \         node[y].child[1] = last;\n            if (last) node[last].parent =\
    \ y;\n            pull(y); last = y;\n        }\n        splay(x);\n        return\
    \ last;\n    }\n    int select(int x,int k) {\n        for (;;) {\n          \
    \  const int l = node[x].child[0], m = node[l].size;\n            if (k < m) x\
    \ = l;\n            else if (k > m) { k -= m+1; x = node[x].child[1]; }\n    \
    \        else { splay(x); return x; }\n        }\n    }\n    int root(int x) {\
    \ access(x); return select(x,0); }\n    int depth(int x) const { return node[node[x].child[0]].size;\
    \ } // after access(x)\n    void link_root(int x,int y) { access(x); node[x].parent\
    \ = y; }\n    void cut_parent(int x) {\n        access(x);\n        node[node[x].child[0]].parent\
    \ = 0;\n        node[x].child[0] = 0;\n        pull(x);\n    }\n    void attach(int\
    \ x,int y) {\n        if (root(y) == x) extra[x] = y;\n        else link_root(x,y);\n\
    \    }\n\npublic:\n    explicit DynamicFunctionalGraphCore(std::span<const int>\
    \ next,Augmentation augmentation)\n        : augmentation_(std::move(augmentation)),\n\
    \          node(checked(next.size())),extra(node.size()),successor(next.begin(),next.end())\
    \ {\n        node[0].size = 0;\n        for (int v : next) index(v);\n       \
    \ for (std::size_t u = 0; u < next.size(); ++u) attach(static_cast<int>(u)+1,index(next[u]));\n\
    \    }\n    int size() const { return static_cast<int>(successor.size()); }\n\
    \    int next(int u) const { return successor[index(u)-1]; }\n    void set_next(int\
    \ u,int v) {\n        const int x = index(u), y = index(v);\n        if (successor[u]\
    \ == v) return;\n        const int r = root(x), cycle_head = extra[r];\n     \
    \   if (x == r) {\n            extra[r] = 0;\n        } else {\n            cut_parent(x);\n\
    \            if (root(cycle_head) == x) {\n                // The cut opened the\
    \ old cycle. Its omitted edge is now a tree edge.\n                extra[r] =\
    \ 0;\n                link_root(r,cycle_head);\n            }\n        }\n   \
    \     attach(x,y);\n        successor[u] = v;\n    }\n    int jump(int v,std::uint64_t\
    \ steps) {\n        const int x = index(v);\n        access(x);\n        const\
    \ int d = depth(x);\n        if (steps <= static_cast<std::uint64_t>(d)) return\
    \ select(x,d-static_cast<int>(steps))-1;\n        const int r = select(x,0), h\
    \ = extra[r];\n        access(h);\n        const int cycle = depth(h)+1;\n   \
    \     const int step = static_cast<int>((steps-static_cast<std::uint64_t>(d))%cycle);\n\
    \        return (step ? select(h,cycle-step) : r)-1;\n    }\n    DynamicFunctionalOrbit\
    \ orbit(int v) {\n        const int x = index(v), h = extra[root(x)];\n      \
    \  access(x);\n        const int d = depth(x);\n        const int entry = access(h);\n\
    \        const int cycle = depth(h)+1;\n        access(entry);\n        return\
    \ {entry-1,d-depth(entry),cycle};\n    }\n};\n\n} // namespace detail\n\nclass\
    \ DynamicFunctionalGraph : private detail::DynamicFunctionalGraphCore<detail::EmptyFunctionalGraphFold>\
    \ {\n    using Core=detail::DynamicFunctionalGraphCore<detail::EmptyFunctionalGraphFold>;\n\
    public:\n    explicit DynamicFunctionalGraph(std::span<const int> next) : Core(next,{})\
    \ {}\n\n    int size() const { return Core::size(); }\n    int next(int u) const\
    \ { return Core::next(u); }\n    void set_next(int u,int v) { Core::set_next(u,v);\
    \ }\n    int jump(int v,std::uint64_t steps) { return Core::jump(v,steps); }\n\
    \    DynamicFunctionalOrbit orbit(int v) { return Core::orbit(v); }\n};\n\n} //\
    \ namespace eez::daily\n#line 4 \"fast/graph/DynamicFunctionalGraphFold.hpp\"\n\
    #include <algorithm>\n#line 13 \"fast/graph/DynamicFunctionalGraphFold.hpp\"\n\
    \nnamespace eez::fast {\n\nnamespace detail {\n\ntemplate<class T,class Combine>\n\
    struct DynamicFunctionalLabels {\n    T identity;\n    [[no_unique_address]] Combine\
    \ combine;\n    std::vector<T> value,reverse;\n\n    static std::size_t checked(std::size_t\
    \ n,std::size_t labels) {\n        if (n!=labels) throw std::invalid_argument(\"\
    functional graph needs one label per vertex\");\n        if (n>static_cast<std::size_t>(std::numeric_limits<int>::max()))\n\
    \            throw std::length_error(\"functional graph too large\");\n      \
    \  return n+1;\n    }\n\n    DynamicFunctionalLabels(std::size_t n,std::span<const\
    \ T> labels,T id,Combine operation)\n        : identity(std::move(id)),combine(std::move(operation)),\n\
    \          value(checked(n,labels.size()),identity),reverse(value) {\n       \
    \ std::copy(labels.begin(),labels.end(),value.begin()+1);\n        std::copy(labels.begin(),labels.end(),reverse.begin()+1);\n\
    \    }\n\n    static decltype(auto) read(std::vector<T>& data,int x) {\n     \
    \   // vector<bool> stores bits, but a generic Combine must see bool,\n      \
    \  // not its storage proxy. Keep direct references for ordinary T.\n        if\
    \ constexpr (std::is_same_v<T,bool>) return static_cast<bool>(data[x]);\n    \
    \    else return (data[x]);\n    }\n\n    decltype(auto) edge(int x) { return\
    \ read(value,x); }\n    decltype(auto) aggregate(int x) { return read(reverse,x);\
    \ }\n\n    void pull(int x,int l,int r) {\n        // The auxiliary in-order path\
    \ points from the root toward x.\n        // A functional walk goes in the opposite\
    \ order.\n        reverse[x]=combine(combine(aggregate(r),edge(x)),aggregate(l));\n\
    \    }\n};\n\n} // namespace detail\n\ntemplate<class T,class Combine>\nclass\
    \ DynamicFunctionalGraphFold\n    : private eez::daily::detail::DynamicFunctionalGraphCore<detail::DynamicFunctionalLabels<T,Combine>>\
    \ {\n    using Labels=detail::DynamicFunctionalLabels<T,Combine>;\n    using Core=eez::daily::detail::DynamicFunctionalGraphCore<Labels>;\n\
    \    using U=std::uint64_t;\n\n    T repeat(T base,U count) {\n        auto& f=this->augmentation_;\n\
    \        T ans=f.identity;\n        while (count) {\n            if (count&1)\
    \ ans=f.combine(ans,base);\n            count>>=1;\n            if (count) base=f.combine(base,base);\n\
    \        }\n        return ans;\n    }\n\npublic:\n    struct Walk { int endpoint;\
    \ T aggregate; };\n\n    DynamicFunctionalGraphFold(std::span<const int> successor,std::span<const\
    \ T> labels,\n                               T identity,Combine combine)\n   \
    \     : Core(successor,Labels(successor.size(),labels,std::move(identity),std::move(combine)))\
    \ {}\n\n    int size() const { return Core::size(); }\n    int next(int u) const\
    \ { return Core::next(u); }\n    void set_next(int u,int v) { Core::set_next(u,v);\
    \ }\n    int jump(int v,U steps) { return Core::jump(v,steps); }\n    eez::daily::DynamicFunctionalOrbit\
    \ orbit(int v) { return Core::orbit(v); }\n\n    T label(int v) const { return\
    \ this->augmentation_.value[this->index(v)]; }\n\n    void set_label(int v,T x)\
    \ {\n        const int i=this->index(v);\n        this->access(i);\n        this->augmentation_.value[i]=std::move(x);\n\
    \        this->pull(i);\n    }\n\n    Walk fold_and_jump(int v,U steps) {\n  \
    \      const int x=this->index(v);\n        auto& f=this->augmentation_;\n   \
    \     auto& node=this->node;\n        if (!steps) return {v,f.identity};\n   \
    \     this->access(x);\n        const int d=this->depth(x);\n        if (steps<=static_cast<U>(d))\
    \ {\n            const int y=this->select(x,d-static_cast<int>(steps));\n    \
    \        return {y-1,f.aggregate(node[y].child[1])};\n        }\n\n        const\
    \ int r=this->select(x,0),h=this->extra[r];\n        // The tail stops at r: its\
    \ omitted outgoing edge is not in ans.\n        T ans=f.aggregate(node[r].child[1]);\n\
    \        steps-=static_cast<U>(d);\n        this->access(h);\n        const int\
    \ cycle=this->depth(h)+1;\n        const U laps=steps/static_cast<U>(cycle);\n\
    \        const int rem=static_cast<int>(steps%static_cast<U>(cycle));\n      \
    \  int auxiliary_root=h;\n        if (laps) {\n            auxiliary_root=this->select(h,0);\n\
    \            T one=f.combine(f.edge(r),f.aggregate(node[auxiliary_root].child[1]));\n\
    \            ans=f.combine(ans,repeat(std::move(one),laps));\n        }\n    \
    \    if (!rem) return {r-1,std::move(ans)};\n        const int y=this->select(auxiliary_root,cycle-rem);\n\
    \        return {y-1,f.combine(ans,f.combine(f.edge(r),f.aggregate(node[y].child[1])))};\n\
    \    }\n\n    T fold(int v,U steps) { return fold_and_jump(v,steps).aggregate;\
    \ }\n};\n\n} // namespace eez::fast\n"
  code: "#pragma once  // eez CP Library: https://github.com/28q/eezCPLibrary/blob/main/fast/graph/DynamicFunctionalGraphFold.hpp\n\
    // https://28q.github.io/eezCPLibrary/fast/graph/DynamicFunctionalGraphFold.hpp.html\n\
    #include \"../../daily/graph/DynamicFunctionalGraph.hpp\"\n#include <algorithm>\n\
    #include <cstddef>\n#include <cstdint>\n#include <limits>\n#include <span>\n#include\
    \ <stdexcept>\n#include <type_traits>\n#include <utility>\n#include <vector>\n\
    \nnamespace eez::fast {\n\nnamespace detail {\n\ntemplate<class T,class Combine>\n\
    struct DynamicFunctionalLabels {\n    T identity;\n    [[no_unique_address]] Combine\
    \ combine;\n    std::vector<T> value,reverse;\n\n    static std::size_t checked(std::size_t\
    \ n,std::size_t labels) {\n        if (n!=labels) throw std::invalid_argument(\"\
    functional graph needs one label per vertex\");\n        if (n>static_cast<std::size_t>(std::numeric_limits<int>::max()))\n\
    \            throw std::length_error(\"functional graph too large\");\n      \
    \  return n+1;\n    }\n\n    DynamicFunctionalLabels(std::size_t n,std::span<const\
    \ T> labels,T id,Combine operation)\n        : identity(std::move(id)),combine(std::move(operation)),\n\
    \          value(checked(n,labels.size()),identity),reverse(value) {\n       \
    \ std::copy(labels.begin(),labels.end(),value.begin()+1);\n        std::copy(labels.begin(),labels.end(),reverse.begin()+1);\n\
    \    }\n\n    static decltype(auto) read(std::vector<T>& data,int x) {\n     \
    \   // vector<bool> stores bits, but a generic Combine must see bool,\n      \
    \  // not its storage proxy. Keep direct references for ordinary T.\n        if\
    \ constexpr (std::is_same_v<T,bool>) return static_cast<bool>(data[x]);\n    \
    \    else return (data[x]);\n    }\n\n    decltype(auto) edge(int x) { return\
    \ read(value,x); }\n    decltype(auto) aggregate(int x) { return read(reverse,x);\
    \ }\n\n    void pull(int x,int l,int r) {\n        // The auxiliary in-order path\
    \ points from the root toward x.\n        // A functional walk goes in the opposite\
    \ order.\n        reverse[x]=combine(combine(aggregate(r),edge(x)),aggregate(l));\n\
    \    }\n};\n\n} // namespace detail\n\ntemplate<class T,class Combine>\nclass\
    \ DynamicFunctionalGraphFold\n    : private eez::daily::detail::DynamicFunctionalGraphCore<detail::DynamicFunctionalLabels<T,Combine>>\
    \ {\n    using Labels=detail::DynamicFunctionalLabels<T,Combine>;\n    using Core=eez::daily::detail::DynamicFunctionalGraphCore<Labels>;\n\
    \    using U=std::uint64_t;\n\n    T repeat(T base,U count) {\n        auto& f=this->augmentation_;\n\
    \        T ans=f.identity;\n        while (count) {\n            if (count&1)\
    \ ans=f.combine(ans,base);\n            count>>=1;\n            if (count) base=f.combine(base,base);\n\
    \        }\n        return ans;\n    }\n\npublic:\n    struct Walk { int endpoint;\
    \ T aggregate; };\n\n    DynamicFunctionalGraphFold(std::span<const int> successor,std::span<const\
    \ T> labels,\n                               T identity,Combine combine)\n   \
    \     : Core(successor,Labels(successor.size(),labels,std::move(identity),std::move(combine)))\
    \ {}\n\n    int size() const { return Core::size(); }\n    int next(int u) const\
    \ { return Core::next(u); }\n    void set_next(int u,int v) { Core::set_next(u,v);\
    \ }\n    int jump(int v,U steps) { return Core::jump(v,steps); }\n    eez::daily::DynamicFunctionalOrbit\
    \ orbit(int v) { return Core::orbit(v); }\n\n    T label(int v) const { return\
    \ this->augmentation_.value[this->index(v)]; }\n\n    void set_label(int v,T x)\
    \ {\n        const int i=this->index(v);\n        this->access(i);\n        this->augmentation_.value[i]=std::move(x);\n\
    \        this->pull(i);\n    }\n\n    Walk fold_and_jump(int v,U steps) {\n  \
    \      const int x=this->index(v);\n        auto& f=this->augmentation_;\n   \
    \     auto& node=this->node;\n        if (!steps) return {v,f.identity};\n   \
    \     this->access(x);\n        const int d=this->depth(x);\n        if (steps<=static_cast<U>(d))\
    \ {\n            const int y=this->select(x,d-static_cast<int>(steps));\n    \
    \        return {y-1,f.aggregate(node[y].child[1])};\n        }\n\n        const\
    \ int r=this->select(x,0),h=this->extra[r];\n        // The tail stops at r: its\
    \ omitted outgoing edge is not in ans.\n        T ans=f.aggregate(node[r].child[1]);\n\
    \        steps-=static_cast<U>(d);\n        this->access(h);\n        const int\
    \ cycle=this->depth(h)+1;\n        const U laps=steps/static_cast<U>(cycle);\n\
    \        const int rem=static_cast<int>(steps%static_cast<U>(cycle));\n      \
    \  int auxiliary_root=h;\n        if (laps) {\n            auxiliary_root=this->select(h,0);\n\
    \            T one=f.combine(f.edge(r),f.aggregate(node[auxiliary_root].child[1]));\n\
    \            ans=f.combine(ans,repeat(std::move(one),laps));\n        }\n    \
    \    if (!rem) return {r-1,std::move(ans)};\n        const int y=this->select(auxiliary_root,cycle-rem);\n\
    \        return {y-1,f.combine(ans,f.combine(f.edge(r),f.aggregate(node[y].child[1])))};\n\
    \    }\n\n    T fold(int v,U steps) { return fold_and_jump(v,steps).aggregate;\
    \ }\n};\n\n} // namespace eez::fast\n"
  dependsOn:
  - daily/graph/DynamicFunctionalGraph.hpp
  isVerificationFile: false
  path: fast/graph/DynamicFunctionalGraphFold.hpp
  requiredBy:
  - benchmarks/dynamic_functional_graph_fold.cpp
  - tests/fast_dynamic_functional_graph_fold.cpp
  timestamp: '2026-12-22 14:21:42+09:00'
  verificationStatus: LIBRARY_NO_TESTS
  verifiedWith: []
documentation_of: fast/graph/DynamicFunctionalGraphFold.hpp
layout: document
title: "\u52D5\u7684\u95A2\u6570\u30B0\u30E9\u30D5\u306E k \u30B9\u30C6\u30C3\u30D7\
  \u5148\u30FB\u7D4C\u8DEF\u30E2\u30CE\u30A4\u30C9\u7A4D"
---

## 問題

各頂点から出る辺の行き先と値が一つずつ与えられる。
辺の行き先や値を更新しながら、指定頂点から $k$ 辺進んだ先と、通った辺の値を通過順に結合した結果を求める。

例えば、各頂点からの移動時に関数を一つ適用する場合、途中で行き先や関数が変わっても、
$k$ 回移動した先と適用順を保った合成を求められる。

## API

名前空間は `eez::fast`。頂点番号は $0$ 始まり。

- `DynamicFunctionalGraphFold(next, labels, identity, combine)`：行き先列と辺値列をコピーする。
  長さが異なる場合は `invalid_argument`。空・自己ループを許す。結合は結合律と単位元を持てばよく、
  可換である必要はない。`combine(a,b)` は区間 a の後に区間 b を続ける順序。
- `set_next(v,u)`：頂点 v の行き先だけを u に更新する。v の辺値は変えない。
- `set_label(v,x)`：頂点 v の出辺の値だけを x に更新する。閉路を木として表すために補助的に外した辺にも、その出発頂点の値がある。
- `fold_and_jump(v,k)`：`{endpoint,aggregate}` を返す。歩数 k は `uint64_t`。
  0 歩では `{v,identity}`、1 歩の集約は **出発頂点** v の辺値。
- `fold(v,k)` は集約だけ、`jump(v,k)` は到着頂点だけを返す。
- `orbit(v)`：最初に入る閉路頂点 `entry`、そこまでの `tail_length` と `cycle_length` を返す。
  `size()`、`next(v)`、`label(v)` で現在の構成を取得できる。

範囲外の頂点番号は `out_of_range`、`INT_MAX` を超える頂点数は `length_error`。
値はコピー・ムーブ・代入が可能で、それらの操作と結合は例外を送出しないものとする。
結合は入力値を書き換えず、必要な算術範囲を満たすものとする。
`jump`・`orbit`・集約照会は補助木を変更し、その際に結合を呼ぶことがあるため、`const` では呼べない。

~~~cpp
#include "fast/graph/DynamicFunctionalGraphFold.hpp"
#include <cassert>
#include <cstdint>
#include <functional>
#include <span>

int main() {
    const int next[]{1, 2, 1};
    const std::uint64_t costs[]{4, 7, 1};
    eez::fast::DynamicFunctionalGraphFold graph(
        std::span<const int>(next), std::span<const std::uint64_t>(costs),
        std::uint64_t(0), std::plus<>());
    const auto first = graph.fold_and_jump(0, 3);
    assert(first.endpoint == 1 && first.aggregate == 12);
    graph.set_next(2, 0);
    graph.set_label(1, 10);
    const auto second = graph.fold_and_jump(0, 4);
    assert(second.endpoint == 1 && second.aggregate == 19);
}
~~~

## 計算量

値のコピー・代入と結合を定数時間とする。頂点数 $N\ge2$ で構築 $O(N\log N)$、領域 $O(N)$。行き先と辺値の更新、ジャンプ、閉路情報は償却 $O(\log N)$。
$k\ge2$ 歩の集約は、補助木の操作と周回部分の累乗に償却 $O(\log N+\log k)$。1歩は償却 $O(\log N)$、0歩は補助木を操作せず定数時間。頂点が1つなら補助木の費用は定数で、$k\ge2$ 歩の集約は $O(\log k)$。空グラフの構築は定数時間。

各閉路から1辺だけを外して、残りを根つき link-cut tree で持つ。補助木の経路順と反対向きの積を保持する。
木を上る部分は到着頂点の辺値を除いて集約する。閉路では外した出辺から1周分を取り、二乗法で必要な周回数を結合する。

行き先・辺値に更新がなければ [FunctionalGraphFold](https://28q.github.io/eezCPLibrary/daily/graph/FunctionalGraphFold.hpp.html) を、
集約が不要なら [DynamicFunctionalGraph](https://28q.github.io/eezCPLibrary/daily/graph/DynamicFunctionalGraph.hpp.html) を使える。
少数歩だけ進む場合は、直接移動する方法のほうが速いこともある。

## 実測

`benchmarks/dynamic_functional_graph_fold.cpp`。GCC 14、`-O3 -mno-avx -mno-avx2`、固定シード。
5 状態の非可換な写像を結合し、集約と到着先を比較した。時間は前処理・更新も含む交互実行の中央値。
静的再構築は更新後に初めて照会されたときだけ再構築する。

| 頂点数・照会数・条件 | 直接たどる | 動的集約 | 静的版（必要時は再構築） |
| --- | ---: | ---: | ---: |
| 24,000・3,300・長い経路、更新あり | 477.8 ms | 12.1 ms | 736.6 ms |
| 24,000・15,000・0〜3歩、更新あり | 1.05 ms | 18.3 ms | 3,390 ms |
| 80,000・42,000・更新なし | 211.6 ms | 98.5 ms | 32.2 ms |

重みなしの既存版も、変更前の実装と同じ出力を比較した。この環境でのオブジェクトの大きさは両者とも72バイト。
同一 CPU に固定した最後の比較（55,000 頂点・75,000 操作）では、長い経路が 38.31 → 39.13 ms、
乱数グラフが 56.40 → 56.11 ms。反復間で数％のばらつきがあり、既存版自体の高速化は主張しない。

検索例：動的関数グラフ、辺ラベル、関数合成、閉路の周回、dynamic functional graph monoid fold。
