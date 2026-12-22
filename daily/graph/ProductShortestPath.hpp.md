---
data:
  _extendedDependsOn:
  - icon: ':warning:'
    path: daily/data-structure/IndexedPriorityQueue.hpp
    title: "\u6DFB\u5B57\u4ED8\u304D\u512A\u5148\u5EA6\u4ED8\u304D\u30AD\u30E5\u30FC"
  _extendedRequiredBy:
  - icon: ':warning:'
    path: tests/daily_graph_batch_and_dynamic.cpp
    title: tests/daily_graph_batch_and_dynamic.cpp
  _extendedVerifiedWith: []
  _isVerificationFailed: false
  _pathExtension: hpp
  _verificationStatusIcon: ':warning:'
  attributes:
    links:
    - https://28q.github.io/eezCPLibrary/daily/graph/ProductShortestPath.hpp.html
    - https://github.com/28q/eezCPLibrary/blob/main/daily/graph/ProductShortestPath.hpp
  bundledCode: "#line 2 \"daily/graph/ProductShortestPath.hpp\"\n// https://28q.github.io/eezCPLibrary/daily/graph/ProductShortestPath.hpp.html\n\
    #line 2 \"daily/data-structure/IndexedPriorityQueue.hpp\"\n// https://28q.github.io/eezCPLibrary/daily/data-structure/IndexedPriorityQueue.hpp.html\n\
    #include <cassert>\n#include <cstddef>\n#include <functional>\n#include <optional>\n\
    #include <utility>\n#include <vector>\n\nnamespace eez::daily {\n\ntemplate<class\
    \ T, class Compare = std::less<T>>\nclass IndexedPriorityQueue {\n    static constexpr\
    \ auto missing = std::size_t(-1);\n    std::vector<std::optional<T>> key_;\n \
    \   std::vector<std::size_t> heap_, pos_;\n    [[no_unique_address]] Compare less_;\n\
    \n    bool earlier(std::size_t a, std::size_t b) const {\n        a = heap_[a];\
    \ b = heap_[b];\n        if (less_(*key_[a], *key_[b])) return true;\n       \
    \ return !less_(*key_[b], *key_[a]) && a < b;\n    }\n\n    void swap_at(std::size_t\
    \ a, std::size_t b) {\n        std::swap(heap_[a], heap_[b]);\n        pos_[heap_[a]]\
    \ = a;\n        pos_[heap_[b]] = b;\n    }\n\n    void fix(std::size_t i) {\n\
    \        if (i && earlier(i, (i - 1) / 2)) {\n            do {\n             \
    \   auto p = (i - 1) / 2;\n                swap_at(p, i);\n                i =\
    \ p;\n            } while (i && earlier(i, (i - 1) / 2));\n        } else {\n\
    \            while (i < heap_.size() / 2) {\n                auto c = 2 * i +\
    \ 1;\n                if (c + 1 < heap_.size() && earlier(c + 1, c)) ++c;\n  \
    \              if (!earlier(c, i)) break;\n                swap_at(i, c);\n  \
    \              i = c;\n            }\n        }\n    }\n\npublic:\n    explicit\
    \ IndexedPriorityQueue(std::size_t n, Compare cmp = Compare{})\n        : key_(n),\
    \ pos_(n, missing), less_(std::move(cmp)) { heap_.reserve(n); }\n\n    std::size_t\
    \ size() const { return heap_.size(); }\n    bool empty() const { return heap_.empty();\
    \ }\n    const std::optional<T>& get(std::size_t id) const { return key_.at(id);\
    \ }\n    bool contains(std::size_t id) const { return get(id).has_value(); }\n\
    \n    void set(std::size_t id, T value) {\n        key_.at(id) = std::move(value);\n\
    \        if (pos_[id] == missing) {\n            pos_[id] = heap_.size();\n  \
    \          heap_.push_back(id);\n        }\n        fix(pos_[id]);\n    }\n\n\
    \    bool erase(std::size_t id) {\n        if (!contains(id)) return false;\n\
    \        auto i = pos_[id];\n        swap_at(i, heap_.size() - 1);\n        heap_.pop_back();\n\
    \        pos_[id] = missing;\n        key_[id].reset();\n        if (i < heap_.size())\
    \ fix(i);\n        return true;\n    }\n\n    std::size_t top_id() const {\n \
    \       assert(!empty());\n        return heap_.front();\n    }\n\n    std::pair<std::size_t,\
    \ T> pop() {\n        const auto id = top_id();\n        T value = std::move(*key_[id]);\n\
    \        erase(id);\n        return {id, std::move(value)};\n    }\n};\n\n} //\
    \ namespace eez::daily\n#line 4 \"daily/graph/ProductShortestPath.hpp\"\n#include\
    \ <algorithm>\n#line 6 \"daily/graph/ProductShortestPath.hpp\"\n#include <cstdint>\n\
    #include <limits>\n#line 9 \"daily/graph/ProductShortestPath.hpp\"\n#include <stdexcept>\n\
    #line 12 \"daily/graph/ProductShortestPath.hpp\"\n\nnamespace eez::daily {\nstruct\
    \ ProductPathArc { int to; std::int64_t weight; int label; };\nstruct ProductPath\
    \ {\n    std::int64_t distance;\n    std::vector<int> vertices,states;\n    std::vector<std::size_t>\
    \ edge_slots;  // Local adjacency index at each departure.\n};\n\n// transition(state,label)\
    \ returns a state in [0,state_count), or -1 to forbid an arc.\ntemplate<class\
    \ Transition,class Accept>\nstd::optional<ProductPath> product_shortest_path(\n\
    \    const std::vector<std::vector<ProductPathArc>>& graph,int state_count,\n\
    \    int source,int initial,int target,Transition transition,Accept accept) {\n\
    \    using Id=std::size_t;\n    using W=std::int64_t;\n    if (state_count<=0\
    \ || initial<0 || initial>=state_count) throw std::invalid_argument(\"product\
    \ path state\");\n    const auto check=[&](int v) {\n        if (v<0 || static_cast<Id>(v)>=graph.size())\
    \ throw std::out_of_range(\"product path vertex\");\n    };\n    check(source);\
    \ check(target);\n    for (const auto& adj:graph) for (auto [v,w,label]:adj) {\n\
    \        (void)label; check(v);\n        if (w<0) throw std::invalid_argument(\"\
    negative product path edge\");\n    }\n    const Id k=static_cast<Id>(state_count);\n\
    \    if (graph.size()>std::vector<Id>{}.max_size()/k ||\n        graph.size()>std::vector<W>{}.max_size()/k)\n\
    \        throw std::length_error(\"product graph too large\");\n    const Id total=graph.size()*k,\
    \ start=static_cast<Id>(source)*k+initial;\n    std::vector<Id> prev(total,total),slot(total);\n\
    \    std::vector<W> dist(total);\n    std::vector<bool> reached(total);\n    IndexedPriorityQueue<W>\
    \ queue(total);\n    reached[start]=true; queue.set(start,0);\n    while (!queue.empty())\
    \ {\n        const auto [id,d]=queue.pop();\n        const auto u=id/k;\n    \
    \    const auto state=static_cast<int>(id%k);\n        if (u==static_cast<Id>(target)\
    \ && accept(state)) {\n            ProductPath out{d,{},{},{}};\n            for\
    \ (Id x=id;;x=prev[x]) {\n                // Appended vertices were all provided\
    \ as int endpoints of input arcs.\n                out.vertices.push_back(static_cast<int>(x/k));\n\
    \                out.states.push_back(static_cast<int>(x%k));\n              \
    \  if (x==start) break;\n                out.edge_slots.push_back(slot[x]);\n\
    \            }\n            std::reverse(out.vertices.begin(),out.vertices.end());\n\
    \            std::reverse(out.states.begin(),out.states.end());\n            std::reverse(out.edge_slots.begin(),out.edge_slots.end());\n\
    \            return out;\n        }\n        for (Id i=0;i<graph[u].size();++i)\
    \ {\n            const auto [v,w,label]=graph[u][i];\n            const int to=transition(state,label);\n\
    \            if (to==-1) continue;\n            if (to<0 || to>=state_count) throw\
    \ std::out_of_range(\"product transition state\");\n            if (w>std::numeric_limits<W>::max()-d)\
    \ continue;\n            const Id next=static_cast<Id>(v)*k+to;\n            if\
    \ (!reached[next] || d+w<dist[next]) {\n                reached[next]=true; dist[next]=d+w;\
    \ prev[next]=id; slot[next]=i; queue.set(next,d+w);\n            }\n        }\n\
    \    }\n    return std::nullopt;\n}\n}  // namespace eez::daily\n"
  code: "#pragma once  // eez CP Library: https://github.com/28q/eezCPLibrary/blob/main/daily/graph/ProductShortestPath.hpp\n\
    // https://28q.github.io/eezCPLibrary/daily/graph/ProductShortestPath.hpp.html\n\
    #include \"../data-structure/IndexedPriorityQueue.hpp\"\n#include <algorithm>\n\
    #include <cstddef>\n#include <cstdint>\n#include <limits>\n#include <optional>\n\
    #include <stdexcept>\n#include <utility>\n#include <vector>\n\nnamespace eez::daily\
    \ {\nstruct ProductPathArc { int to; std::int64_t weight; int label; };\nstruct\
    \ ProductPath {\n    std::int64_t distance;\n    std::vector<int> vertices,states;\n\
    \    std::vector<std::size_t> edge_slots;  // Local adjacency index at each departure.\n\
    };\n\n// transition(state,label) returns a state in [0,state_count), or -1 to\
    \ forbid an arc.\ntemplate<class Transition,class Accept>\nstd::optional<ProductPath>\
    \ product_shortest_path(\n    const std::vector<std::vector<ProductPathArc>>&\
    \ graph,int state_count,\n    int source,int initial,int target,Transition transition,Accept\
    \ accept) {\n    using Id=std::size_t;\n    using W=std::int64_t;\n    if (state_count<=0\
    \ || initial<0 || initial>=state_count) throw std::invalid_argument(\"product\
    \ path state\");\n    const auto check=[&](int v) {\n        if (v<0 || static_cast<Id>(v)>=graph.size())\
    \ throw std::out_of_range(\"product path vertex\");\n    };\n    check(source);\
    \ check(target);\n    for (const auto& adj:graph) for (auto [v,w,label]:adj) {\n\
    \        (void)label; check(v);\n        if (w<0) throw std::invalid_argument(\"\
    negative product path edge\");\n    }\n    const Id k=static_cast<Id>(state_count);\n\
    \    if (graph.size()>std::vector<Id>{}.max_size()/k ||\n        graph.size()>std::vector<W>{}.max_size()/k)\n\
    \        throw std::length_error(\"product graph too large\");\n    const Id total=graph.size()*k,\
    \ start=static_cast<Id>(source)*k+initial;\n    std::vector<Id> prev(total,total),slot(total);\n\
    \    std::vector<W> dist(total);\n    std::vector<bool> reached(total);\n    IndexedPriorityQueue<W>\
    \ queue(total);\n    reached[start]=true; queue.set(start,0);\n    while (!queue.empty())\
    \ {\n        const auto [id,d]=queue.pop();\n        const auto u=id/k;\n    \
    \    const auto state=static_cast<int>(id%k);\n        if (u==static_cast<Id>(target)\
    \ && accept(state)) {\n            ProductPath out{d,{},{},{}};\n            for\
    \ (Id x=id;;x=prev[x]) {\n                // Appended vertices were all provided\
    \ as int endpoints of input arcs.\n                out.vertices.push_back(static_cast<int>(x/k));\n\
    \                out.states.push_back(static_cast<int>(x%k));\n              \
    \  if (x==start) break;\n                out.edge_slots.push_back(slot[x]);\n\
    \            }\n            std::reverse(out.vertices.begin(),out.vertices.end());\n\
    \            std::reverse(out.states.begin(),out.states.end());\n            std::reverse(out.edge_slots.begin(),out.edge_slots.end());\n\
    \            return out;\n        }\n        for (Id i=0;i<graph[u].size();++i)\
    \ {\n            const auto [v,w,label]=graph[u][i];\n            const int to=transition(state,label);\n\
    \            if (to==-1) continue;\n            if (to<0 || to>=state_count) throw\
    \ std::out_of_range(\"product transition state\");\n            if (w>std::numeric_limits<W>::max()-d)\
    \ continue;\n            const Id next=static_cast<Id>(v)*k+to;\n            if\
    \ (!reached[next] || d+w<dist[next]) {\n                reached[next]=true; dist[next]=d+w;\
    \ prev[next]=id; slot[next]=i; queue.set(next,d+w);\n            }\n        }\n\
    \    }\n    return std::nullopt;\n}\n}  // namespace eez::daily\n"
  dependsOn:
  - daily/data-structure/IndexedPriorityQueue.hpp
  isVerificationFile: false
  path: daily/graph/ProductShortestPath.hpp
  requiredBy:
  - tests/daily_graph_batch_and_dynamic.cpp
  timestamp: '2026-12-21 16:47:17+09:00'
  verificationStatus: LIBRARY_NO_TESTS
  verifiedWith: []
documentation_of: daily/graph/ProductShortestPath.hpp
layout: document
title: "\u72B6\u614B\u5236\u7D04\u4ED8\u304D\u6700\u77ED\u7D4C\u8DEF"
---

非負重みとラベルの付いた有向グラフ、有限状態機械、始点・終点に対し、終点で受理される最小費用の移動を求める。

状態番号は 0 始まり。辺を通るたびにラベルで状態を一回更新する。元の頂点を複数回通れる。符号付き64ビットに収まる費用だけを扱う。

## API

`product_shortest_path(graph, K, source, initial, target, transition, accept)`。
- 辺型は `ProductPathArc{to,weight,label}`。
- `transition(state,label)` は $0$ 以上 $K$ 未満の遷移後状態、または遷移禁止を表す `-1`。
  実際に呼ばれた遷移がそれ以外を返すと `std::out_of_range`。
- `accept(state)` は終点で受理するかを返す。両関数は同じ入力に同じ結果を返すこと。`accept` は終点の状態にだけ呼ぶ。探索しない状態の遷移結果は検査しない。
- 結果は `distance, vertices, states, edge_slots` を含む `optional`。
  `states[i]` は `vertices[i]` に到着した時点の状態。`edge_slots[i]` は `graph[vertices[i]]` 内での辺の位置です。
  頂点列と状態列の長さは同じで、辺の位置列はそれより一つ短い。表現可能な受理経路がなければ `nullopt`。始点が終点で初期状態を受理する場合、移動しない費用 $0$ の経路も候補です。

## 計算量

頂点数 $N$、入力辺数 $M$、状態数 $K$、探索中に遷移を実際に評価した辺の延べ数 $A$ とする。コールバックを定数時間とすると、時間 $O(KN+M+A\log(KN))$（$A\le KM$、$KN=1$ なら $O(M+1)$）、追加領域 $O(KN)$。
早期に受理する場合でも入力の全辺を検査し、状態配列を確保する。状態付き頂点を添字とする Dijkstra 法を用い、辺を適宜展開する。優先度付きキューは状態付き頂点につき一要素だけ保持する。

```cpp
#include "daily/graph/ProductShortestPath.hpp"
int main() {
    using A=eez::daily::ProductPathArc;
    std::vector<std::vector<A>> g={ { {1,1,0},{1,2,1} },{} };
    auto p=eez::daily::product_shortest_path(g,2,0,0,1,
        [](int s,int label){return s^label;},[](int s){return s==1;});
    return !(p && p->distance==2 && p->edge_slots.front()==1);
}
```
