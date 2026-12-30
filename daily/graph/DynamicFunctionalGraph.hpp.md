---
data:
  _extendedDependsOn: []
  _extendedRequiredBy:
  - icon: ':warning:'
    path: benchmarks/dynamic_functional_graph_fold.cpp
    title: benchmarks/dynamic_functional_graph_fold.cpp
  - icon: ':warning:'
    path: fast/graph/DynamicFunctionalGraphFold.hpp
    title: "\u52D5\u7684\u95A2\u6570\u30B0\u30E9\u30D5\u306E k \u30B9\u30C6\u30C3\u30D7\
      \u5148\u30FB\u7D4C\u8DEF\u30E2\u30CE\u30A4\u30C9\u7A4D"
  - icon: ':warning:'
    path: tests/daily_dynamic_functional_graph.cpp
    title: tests/daily_dynamic_functional_graph.cpp
  - icon: ':warning:'
    path: tests/fast_dynamic_functional_graph_fold.cpp
    title: tests/fast_dynamic_functional_graph_fold.cpp
  _extendedVerifiedWith: []
  _isVerificationFailed: false
  _pathExtension: hpp
  _verificationStatusIcon: ':warning:'
  attributes:
    links:
    - https://28q.github.io/eezCPLibrary/daily/graph/DynamicFunctionalGraph.hpp.html
    - https://github.com/28q/eezCPLibrary/blob/main/daily/graph/DynamicFunctionalGraph.hpp
  bundledCode: "#line 2 \"daily/graph/DynamicFunctionalGraph.hpp\"\n// https://28q.github.io/eezCPLibrary/daily/graph/DynamicFunctionalGraph.hpp.html\n\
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
    \ namespace eez::daily\n"
  code: "#pragma once  // eez CP Library: https://github.com/28q/eezCPLibrary/blob/main/daily/graph/DynamicFunctionalGraph.hpp\n\
    // https://28q.github.io/eezCPLibrary/daily/graph/DynamicFunctionalGraph.hpp.html\n\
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
    \ namespace eez::daily\n"
  dependsOn: []
  isVerificationFile: false
  path: daily/graph/DynamicFunctionalGraph.hpp
  requiredBy:
  - fast/graph/DynamicFunctionalGraphFold.hpp
  - benchmarks/dynamic_functional_graph_fold.cpp
  - tests/daily_dynamic_functional_graph.cpp
  - tests/fast_dynamic_functional_graph_fold.cpp
  timestamp: '2026-12-22 14:21:42+09:00'
  verificationStatus: LIBRARY_NO_TESTS
  verifiedWith: []
documentation_of: daily/graph/DynamicFunctionalGraph.hpp
layout: document
title: "\u884C\u304D\u5148\u3092\u66F4\u65B0\u3067\u304D\u308B\u95A2\u6570\u30B0\u30E9\
  \u30D5 (DynamicFunctionalGraph)"
---

各頂点の行き先を一つずつ持つ有向グラフが与えられる。一頂点の行き先を変更しながら、指定頂点から $K$ 回移動した先や、最初に入る閉路を求める。

## 問題例

各頂点の後続頂点が一つに定まる有向グラフで、後続頂点の点更新、k ステップ後の頂点と閉路に関する照会を処理する。

## API

- `DynamicFunctionalGraph(next)`: 頂点 `v` の行き先を `next[v]` に設定して構築する。自己ループ・空のグラフも可。`size()` は頂点数。頂点は $0$ 始まりで、範囲外の行き先や照会頂点は `std::out_of_range`、頂点数が `INT_MAX` を超えると `std::length_error`。
- `set_next(u,v)`: 頂点 `u` の行き先だけを `v` に置き換える。`next(u)` で現在の行き先を取得。同じ行き先への設定は補助木を変更しない。
- `jump(v,k)`: `k` 回移動した頂点。`k` は `uint64_t`、0 回なら `v`。
- `orbit(v)`: 閉路に初めて入る頂点 `entry`、そこまでの移動回数 `tail_length`、閉路長 `cycle_length`。`jump` と `orbit` は論理的な辺集合を変えないが、補助木を変更するため `const` では呼べない。

## 計算量

頂点数 $N$ として、全構築は $O(N\log N)$、行き先の変更と `jump`・`orbit` は償却 $O(\log N)$、領域 $O(N)$。空グラフの構築・領域は定数。`next(u)`、`size()`、同じ行き先への設定は定数時間。`jump(v,0)` も補助木の操作を行う。

頂点数 $1$ 以下では、構築と有効な各操作の時間・領域は定数。

各成分の閉路から一辺を外し、残りを根付き link-cut tree で持つ。行き先の変更で閉路が壊れたときは、外していた辺を木へ戻す。

```cpp
#include "daily/graph/DynamicFunctionalGraph.hpp"
#include <cassert>

int main() {
    using namespace eez::daily;
        const std::vector<int> next{1,2,1};
        DynamicFunctionalGraph g(next);
        assert(g.orbit(0).tail_length == 1 && g.orbit(0).cycle_length == 2);
        g.set_next(2,0);
        assert(g.orbit(0).cycle_length == 3 && g.jump(0,4) == 1);
}
```
