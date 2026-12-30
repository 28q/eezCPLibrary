---
data:
  _extendedDependsOn: []
  _extendedRequiredBy:
  - icon: ':warning:'
    path: tests/edge_cut_index.cpp
    title: tests/edge_cut_index.cpp
  _extendedVerifiedWith:
  - icon: ':heavy_check_mark:'
    path: verify/verify-yosupo-graph/yosupo-three-edge-connected-components.test.cpp
    title: verify/verify-yosupo-graph/yosupo-three-edge-connected-components.test.cpp
  _isVerificationFailed: false
  _pathExtension: hpp
  _verificationStatusIcon: ':heavy_check_mark:'
  attributes:
    links:
    - https://28q.github.io/eezCPLibrary/fast/graph/EdgeCutIndex.hpp.html
    - https://github.com/28q/eezCPLibrary/blob/main/fast/graph/EdgeCutIndex.hpp
  bundledCode: "#line 2 \"fast/graph/EdgeCutIndex.hpp\"\n// https://28q.github.io/eezCPLibrary/fast/graph/EdgeCutIndex.hpp.html\n\
    #include <climits>\n#include <numeric>\n#include <stdexcept>\n#include <utility>\n\
    #include <vector>\n\nnamespace eez::fast {\n\n// Static undirected multigraph.\
    \ A nonempty signature consists of the fundamental\n// cycles through an edge.\
    \ The algorithm compares these sets exactly, without hashing.\nclass EdgeCutIndex\
    \ {\n    struct DSU {\n        std::vector<int> p;\n        explicit DSU(int n)\
    \ : p(n,-1) {}\n        int find(int v) { return p[v] < 0 ? v : p[v] = find(p[v]);\
    \ }\n        int unite(int x, int y) {\n            x = find(x);\n           \
    \ y = find(y);\n            if (x == y) return x;\n            if (p[x] > p[y])\
    \ std::swap(x,y);\n            p[x] += p[y];\n            p[y] = x;\n        \
    \    return x;\n        }\n    };\n    std::vector<int> tin_, out_, root_, label_,\
    \ child_, key_;\n    std::vector<std::vector<int>> classes_;\n    int parts_ =\
    \ 0, groups_ = 0;\n\n    void vertex(int v) const {\n        if (v < 0 || v >=\
    \ int(tin_.size())) throw std::out_of_range(\"EdgeCutIndex vertex\");\n    }\n\
    \    void edge(int e) const {\n        if (e < 0 || e >= int(key_.size())) throw\
    \ std::out_of_range(\"EdgeCutIndex edge\");\n    }\n    bool inside(int v, int\
    \ u) const { return tin_[v] <= tin_[u] && tin_[u] < out_[v]; }\n    bool crosses(int\
    \ u, int v, int e) const {\n        int x = child_[e];\n        return x >= 0\
    \ && (inside(x,u) != inside(x,v));\n    }\n\npublic:\n    EdgeCutIndex(int n,\
    \ const std::vector<std::pair<int,int>>& edges) {\n        if (n < 0) throw std::invalid_argument(\"\
    EdgeCutIndex size\");\n        if (edges.size() >= INT_MAX) throw std::length_error(\"\
    EdgeCutIndex edges\");\n        int m = int(edges.size());\n        tin_.assign(n,-1);\n\
    \        out_.resize(n);\n        root_.resize(n);\n        child_.assign(m,-1);\n\
    \        key_.resize(m);\n        std::iota(key_.begin(),key_.end(),0);\n    \
    \    std::vector<int> par(n), up(n,-1), order, card(n), singleton(n), top(n,-1);\n\
    \        order.reserve(n);\n        {\n            std::vector<std::vector<int>>\
    \ adj(n), down(n);\n            for (int e=0; e<m; ++e) {\n                auto\
    \ [u,v] = edges[e];\n                vertex(u);\n                vertex(v);\n\
    \                if (u != v) {\n                    adj[u].push_back(e);\n   \
    \                 adj[v].push_back(e);\n                }\n            }\n   \
    \         // DFS differences: each back edge covers its path up to but not\n \
    \           // including its upper endpoint. XOR is used ONLY on singleton sets.\n\
    \            std::vector<int> stack, cursor(n);\n            for (int r=0; r<n;\
    \ ++r) if (tin_[r] < 0) {\n                ++parts_;\n                par[r] =\
    \ root_[r] = r;\n                tin_[r] = int(order.size());\n              \
    \  order.push_back(r);\n                stack.push_back(r);\n                while\
    \ (!stack.empty()) {\n                    int v = stack.back();\n            \
    \        if (cursor[v] == int(adj[v].size())) {\n                        out_[v]\
    \ = int(order.size());\n                        if (v != r) {\n              \
    \              card[par[v]] += card[v];\n                            singleton[par[v]]\
    \ ^= singleton[v];\n                        }\n                        stack.pop_back();\n\
    \                        continue;\n                    }\n                  \
    \  int e = adj[v][cursor[v]++];\n                    if (e == up[v]) continue;\n\
    \                    int w = edges[e].first ^ edges[e].second ^ v;\n         \
    \           if (tin_[w] < 0) {\n                        par[w] = v;\n        \
    \                up[w] = e;\n                        child_[e] = w;\n        \
    \                root_[w] = r;\n                        tin_[w] = int(order.size());\n\
    \                        order.push_back(w);\n                        stack.push_back(w);\n\
    \                    } else if (tin_[w] < tin_[v]) {\n                       \
    \ down[w].push_back(v);\n                        ++card[v];\n                \
    \        --card[w];\n                        singleton[v] ^= e;\n            \
    \            singleton[w] ^= e;\n                    }\n                }\n  \
    \          }\n            // Paint from deepest upper endpoints first. Each child\
    \ edge is\n            // painted once; the DSU skips runs already painted on\
    \ the way up.\n            DSU skip(n);\n            std::vector<int> next(n);\n\
    \            std::iota(next.begin(),next.end(),0);\n            for (int i=n-1;\
    \ i>=0; --i) {\n                int u = order[i];\n                for (int x\
    \ : down[u]) {\n                    int v = next[skip.find(x)];\n            \
    \        while (tin_[v] > i) {\n                        top[v] = i;\n        \
    \                int w = next[skip.find(par[v])];\n                        next[skip.unite(v,w)]\
    \ = w;\n                        v = w;\n                    }\n              \
    \  }\n            }\n        }\n\n        std::vector<int> head(m+1,-1), prev(n,-1),\
    \ bottom(m,-1);\n        for (int v : order) if (up[v] >= 0) {\n            int\
    \ e = up[v], c = card[v];\n            if (!c) key_[e] = -1;\n            else\
    \ if (c == 1) key_[e] = singleton[v];\n            else {\n                //\
    \ For the nearest ancestor w with equal cardinality, containment\n           \
    \     // S(v) subset S(w) is equivalent to top[v] < tin[w].\n                int&\
    \ w = head[c];\n                while (w >= 0 && !inside(w,v)) w = prev[w];\n\
    \                if (w >= 0 && top[v] < tin_[w]) key_[e] = key_[up[w]];\n    \
    \            bottom[key_[e]] = v;\n                prev[v] = w;\n            \
    \    w = v;\n            }\n        }\n        // Repeated tree edges of one class\
    \ are nested. Identify only the outer\n        // endpoints, NOT the interior\
    \ vertices of the chain between them.\n        DSU uf(n);\n        for (int e=0;\
    \ e<m; ++e) if (bottom[e] >= 0)\n            uf.unite(par[child_[e]],bottom[e]);\n\
    \        label_.resize(n);\n        std::vector<int> id(n,-1);\n        for (int\
    \ v=0; v<n; ++v) {\n            int& x = id[uf.find(v)];\n            if (x <\
    \ 0) x = groups_++;\n            label_[v] = x;\n        }\n\n        std::vector<int>\
    \ count(m), pos(m,-1);\n        for (int k : key_) if (k >= 0) ++count[k];\n \
    \       for (int e=0; e<m; ++e) {\n            int k = key_[e];\n            if\
    \ (k < 0 || count[k] < 2) continue;\n            if (pos[k] < 0) {\n         \
    \       pos[k] = int(classes_.size());\n                classes_.emplace_back();\n\
    \            }\n            classes_[pos[k]].push_back(e);\n        }\n    }\n\
    \n    int component_count() const { return groups_; }\n    int component(int v)\
    \ const { vertex(v); return label_[v]; }\n    const std::vector<std::vector<int>>&\
    \ cut_classes() const { return classes_; }\n\n    bool bridge(int e) const { edge(e);\
    \ return key_[e] < 0; }\n    bool cut_pair(int e, int f) const {\n        edge(e);\n\
    \        edge(f);\n        return e != f && key_[e] >= 0 && key_[e] == key_[f];\n\
    \    }\n    bool connected(int u, int v) const {\n        vertex(u);\n       \
    \ vertex(v);\n        return root_[u] == root_[v];\n    }\n    // Same ID twice\
    \ deletes only that edge.\n    int parts_after(int e, int f) const {\n       \
    \ edge(e);\n        edge(f);\n        return parts_+int(bridge(e))+int(e != f\
    \ && bridge(f))+int(cut_pair(e,f));\n    }\n    bool connected_after(int u, int\
    \ v, int e, int f) const {\n        edge(e);\n        edge(f);\n        if (!connected(u,v))\
    \ return false;\n        bool x = crosses(u,v,e), y = crosses(u,v,f);\n      \
    \  return !(x && bridge(e)) && !(y && bridge(f)) && !(x != y && cut_pair(e,f));\n\
    \    }\n};\n\n} // namespace eez::fast\n"
  code: "#pragma once  // eez CP Library: https://github.com/28q/eezCPLibrary/blob/main/fast/graph/EdgeCutIndex.hpp\n\
    // https://28q.github.io/eezCPLibrary/fast/graph/EdgeCutIndex.hpp.html\n#include\
    \ <climits>\n#include <numeric>\n#include <stdexcept>\n#include <utility>\n#include\
    \ <vector>\n\nnamespace eez::fast {\n\n// Static undirected multigraph. A nonempty\
    \ signature consists of the fundamental\n// cycles through an edge. The algorithm\
    \ compares these sets exactly, without hashing.\nclass EdgeCutIndex {\n    struct\
    \ DSU {\n        std::vector<int> p;\n        explicit DSU(int n) : p(n,-1) {}\n\
    \        int find(int v) { return p[v] < 0 ? v : p[v] = find(p[v]); }\n      \
    \  int unite(int x, int y) {\n            x = find(x);\n            y = find(y);\n\
    \            if (x == y) return x;\n            if (p[x] > p[y]) std::swap(x,y);\n\
    \            p[x] += p[y];\n            p[y] = x;\n            return x;\n   \
    \     }\n    };\n    std::vector<int> tin_, out_, root_, label_, child_, key_;\n\
    \    std::vector<std::vector<int>> classes_;\n    int parts_ = 0, groups_ = 0;\n\
    \n    void vertex(int v) const {\n        if (v < 0 || v >= int(tin_.size()))\
    \ throw std::out_of_range(\"EdgeCutIndex vertex\");\n    }\n    void edge(int\
    \ e) const {\n        if (e < 0 || e >= int(key_.size())) throw std::out_of_range(\"\
    EdgeCutIndex edge\");\n    }\n    bool inside(int v, int u) const { return tin_[v]\
    \ <= tin_[u] && tin_[u] < out_[v]; }\n    bool crosses(int u, int v, int e) const\
    \ {\n        int x = child_[e];\n        return x >= 0 && (inside(x,u) != inside(x,v));\n\
    \    }\n\npublic:\n    EdgeCutIndex(int n, const std::vector<std::pair<int,int>>&\
    \ edges) {\n        if (n < 0) throw std::invalid_argument(\"EdgeCutIndex size\"\
    );\n        if (edges.size() >= INT_MAX) throw std::length_error(\"EdgeCutIndex\
    \ edges\");\n        int m = int(edges.size());\n        tin_.assign(n,-1);\n\
    \        out_.resize(n);\n        root_.resize(n);\n        child_.assign(m,-1);\n\
    \        key_.resize(m);\n        std::iota(key_.begin(),key_.end(),0);\n    \
    \    std::vector<int> par(n), up(n,-1), order, card(n), singleton(n), top(n,-1);\n\
    \        order.reserve(n);\n        {\n            std::vector<std::vector<int>>\
    \ adj(n), down(n);\n            for (int e=0; e<m; ++e) {\n                auto\
    \ [u,v] = edges[e];\n                vertex(u);\n                vertex(v);\n\
    \                if (u != v) {\n                    adj[u].push_back(e);\n   \
    \                 adj[v].push_back(e);\n                }\n            }\n   \
    \         // DFS differences: each back edge covers its path up to but not\n \
    \           // including its upper endpoint. XOR is used ONLY on singleton sets.\n\
    \            std::vector<int> stack, cursor(n);\n            for (int r=0; r<n;\
    \ ++r) if (tin_[r] < 0) {\n                ++parts_;\n                par[r] =\
    \ root_[r] = r;\n                tin_[r] = int(order.size());\n              \
    \  order.push_back(r);\n                stack.push_back(r);\n                while\
    \ (!stack.empty()) {\n                    int v = stack.back();\n            \
    \        if (cursor[v] == int(adj[v].size())) {\n                        out_[v]\
    \ = int(order.size());\n                        if (v != r) {\n              \
    \              card[par[v]] += card[v];\n                            singleton[par[v]]\
    \ ^= singleton[v];\n                        }\n                        stack.pop_back();\n\
    \                        continue;\n                    }\n                  \
    \  int e = adj[v][cursor[v]++];\n                    if (e == up[v]) continue;\n\
    \                    int w = edges[e].first ^ edges[e].second ^ v;\n         \
    \           if (tin_[w] < 0) {\n                        par[w] = v;\n        \
    \                up[w] = e;\n                        child_[e] = w;\n        \
    \                root_[w] = r;\n                        tin_[w] = int(order.size());\n\
    \                        order.push_back(w);\n                        stack.push_back(w);\n\
    \                    } else if (tin_[w] < tin_[v]) {\n                       \
    \ down[w].push_back(v);\n                        ++card[v];\n                \
    \        --card[w];\n                        singleton[v] ^= e;\n            \
    \            singleton[w] ^= e;\n                    }\n                }\n  \
    \          }\n            // Paint from deepest upper endpoints first. Each child\
    \ edge is\n            // painted once; the DSU skips runs already painted on\
    \ the way up.\n            DSU skip(n);\n            std::vector<int> next(n);\n\
    \            std::iota(next.begin(),next.end(),0);\n            for (int i=n-1;\
    \ i>=0; --i) {\n                int u = order[i];\n                for (int x\
    \ : down[u]) {\n                    int v = next[skip.find(x)];\n            \
    \        while (tin_[v] > i) {\n                        top[v] = i;\n        \
    \                int w = next[skip.find(par[v])];\n                        next[skip.unite(v,w)]\
    \ = w;\n                        v = w;\n                    }\n              \
    \  }\n            }\n        }\n\n        std::vector<int> head(m+1,-1), prev(n,-1),\
    \ bottom(m,-1);\n        for (int v : order) if (up[v] >= 0) {\n            int\
    \ e = up[v], c = card[v];\n            if (!c) key_[e] = -1;\n            else\
    \ if (c == 1) key_[e] = singleton[v];\n            else {\n                //\
    \ For the nearest ancestor w with equal cardinality, containment\n           \
    \     // S(v) subset S(w) is equivalent to top[v] < tin[w].\n                int&\
    \ w = head[c];\n                while (w >= 0 && !inside(w,v)) w = prev[w];\n\
    \                if (w >= 0 && top[v] < tin_[w]) key_[e] = key_[up[w]];\n    \
    \            bottom[key_[e]] = v;\n                prev[v] = w;\n            \
    \    w = v;\n            }\n        }\n        // Repeated tree edges of one class\
    \ are nested. Identify only the outer\n        // endpoints, NOT the interior\
    \ vertices of the chain between them.\n        DSU uf(n);\n        for (int e=0;\
    \ e<m; ++e) if (bottom[e] >= 0)\n            uf.unite(par[child_[e]],bottom[e]);\n\
    \        label_.resize(n);\n        std::vector<int> id(n,-1);\n        for (int\
    \ v=0; v<n; ++v) {\n            int& x = id[uf.find(v)];\n            if (x <\
    \ 0) x = groups_++;\n            label_[v] = x;\n        }\n\n        std::vector<int>\
    \ count(m), pos(m,-1);\n        for (int k : key_) if (k >= 0) ++count[k];\n \
    \       for (int e=0; e<m; ++e) {\n            int k = key_[e];\n            if\
    \ (k < 0 || count[k] < 2) continue;\n            if (pos[k] < 0) {\n         \
    \       pos[k] = int(classes_.size());\n                classes_.emplace_back();\n\
    \            }\n            classes_[pos[k]].push_back(e);\n        }\n    }\n\
    \n    int component_count() const { return groups_; }\n    int component(int v)\
    \ const { vertex(v); return label_[v]; }\n    const std::vector<std::vector<int>>&\
    \ cut_classes() const { return classes_; }\n\n    bool bridge(int e) const { edge(e);\
    \ return key_[e] < 0; }\n    bool cut_pair(int e, int f) const {\n        edge(e);\n\
    \        edge(f);\n        return e != f && key_[e] >= 0 && key_[e] == key_[f];\n\
    \    }\n    bool connected(int u, int v) const {\n        vertex(u);\n       \
    \ vertex(v);\n        return root_[u] == root_[v];\n    }\n    // Same ID twice\
    \ deletes only that edge.\n    int parts_after(int e, int f) const {\n       \
    \ edge(e);\n        edge(f);\n        return parts_+int(bridge(e))+int(e != f\
    \ && bridge(f))+int(cut_pair(e,f));\n    }\n    bool connected_after(int u, int\
    \ v, int e, int f) const {\n        edge(e);\n        edge(f);\n        if (!connected(u,v))\
    \ return false;\n        bool x = crosses(u,v,e), y = crosses(u,v,f);\n      \
    \  return !(x && bridge(e)) && !(y && bridge(f)) && !(x != y && cut_pair(e,f));\n\
    \    }\n};\n\n} // namespace eez::fast\n"
  dependsOn: []
  isVerificationFile: false
  path: fast/graph/EdgeCutIndex.hpp
  requiredBy:
  - tests/edge_cut_index.cpp
  timestamp: '2026-12-21 16:47:17+09:00'
  verificationStatus: LIBRARY_ALL_AC
  verifiedWith:
  - verify/verify-yosupo-graph/yosupo-three-edge-connected-components.test.cpp
documentation_of: fast/graph/EdgeCutIndex.hpp
layout: document
title: "\u9AD8\u30052\u8FBA\u524A\u9664\u5F8C\u306E\u9023\u7D50\u6027\u30FB\u4E09\u8FBA\
  \u9023\u7D50\u6210\u5206"
---

静的な無向多重グラフを前処理し、二辺以下の独立な削除後の連結性と成分数を求める。橋と極小二辺カットも求められる。元のグラフは非連結でもよく、ループはカットに寄与せず、平行辺は入力 ID で区別する。

## API

`eez::fast::EdgeCutIndex(n, edges)`。頂点 ID は 0-index、辺 ID は入力順。頂点数は非負、辺数は `INT_MAX` 未満。

- `connected(u,v)`: 元のグラフで連結か。
- `bridge(e)`: 橋か。`cut_pair(e,f)`: 異なる非橋二辺の同時削除で成分が増えるか。橋を含むペアや同一 ID は false。
- `cut_classes()`: 極小二辺カットのクラスへの参照。各クラスの任意の異なる二辺が極小カットで、それ以外の組は極小でない。サイズ 2 以上のクラスのみ。各辺リストは ID 昇順。
- `parts_after(e,f)`: 削除後のグラフ全体の連結成分数。`connected_after(u,v,e,f)`: その削除後に二頂点が連結か。同一 ID を二回指定すると一辺だけ削除する。削除は問い合わせのみで、他の問い合わせに影響しない。
- `component_count()`, `component(v)`: 三辺連結成分の個数と 0-index ラベル。任意の二辺以下を除いても連結を保つ頂点が同じラベル。成分の誘導部分グラフ自体が三辺連結とは限らない。

不正な頂点・辺 ID は `std::out_of_range`、負の頂点数は `std::invalid_argument`、辺数上限超過は `std::length_error`。

```cpp
#include "fast/graph/EdgeCutIndex.hpp"
#include <cassert>
int main() {
    std::vector<std::pair<int,int>> e = { {0,1},{1,2},{0,2},{0,2} };
    eez::fast::EdgeCutIndex idx(3,e);
    assert(idx.cut_pair(0,1) && idx.parts_after(0,1)==2);
    assert(idx.connected_after(0,2,0,1) && !idx.connected_after(0,1,0,1));
    assert(idx.component(0)==idx.component(2) && idx.component(0)!=idx.component(1));
}
```

## 仕組み

DFS 森で、各辺のシグネチャを「その辺を含む基礎閉路の集合」とする。基礎閉路は非木辺一つと両端を結ぶ木パスででき、閉路空間の基底。橋は集合が空。異なる非橋二辺をまとめて削除するとき、どの閉路でも両方含むか両方含まないこと、つまりシグネチャが同じことが極小カットの必要十分条件。実際、カットは全閉路と偶数本で交差し、逆に全基礎閉路と偶数で交差する辺集合はカット空間にある。新しい分離面は二辺カット一つにつき一つ。元の木パスが橋を通るか、削除ペアと奇数本交わるかで二点の分離を判定する。元から非連結なら常に非連結。

無向 DFS の非木辺は祖先と子孫を結ぶ。木辺に対して上下端の差分を根へ集めれば、通る非木辺の個数が分かる。個数 1 のときだけ差分 XOR で実際の非木辺 ID を復元する。一般集合の一致判定に XOR や乱択ハッシュは使わない。互いに祖先関係にない木辺のシグネチャは交わらない。祖先側の木辺 $$w$$ と子孫側 $$v$$ について、$$v$$ 側を通る閉路の上端が**すべて** $$w$$ 側の子頂点より上なら、$$v$$ の集合は $$w$$ の集合に含まれる。よって最も深い上端だけを記録すればよい。上端が深い順にパスを塗り、すでに塗った区間を DSU で飛ばすと各木辺は一度だけ塗られる。

同じ個数を持つ最も近い祖先で包含が成立すれば同一集合。近い祖先で成立しなければ、さらに上へ行っても包含は成立しない。同じ集合の二辺の間では、その集合が途中のすべての集合に含まれるから、この比較から同一クラスを漏らさない。個数別の祖先スタックで候補を保つ。

三辺連結成分では橋および個数 1 の木辺をまたげない。個数 2 以上のクラスは木辺だけからなり、同じクラスの全木辺が同じ枝上に並ぶ。そのクラスの木辺を一部だけ通るパスは、二辺カットで分離できる。最上辺と最下辺を結ぶ区間の内側をまたいで、別クラスの区間が部分的に外へ出ることはない。その場合、閉路パスの連続性から両クラスの集合が互いに包含され、同じクラスになってしまう。よって各クラスについて区間の**外側の二端だけ**を縮約すればよい。一辺だけのクラスなら通常の辺縮約。複数辺のクラスでは内側頂点を一緒にしてはいけない（上の例では 0 と 2 だけが同じ成分）。

## 計算量と実測

頂点 $$n$$、辺 $$m$$。前処理 $$O((n+m)\alpha(n))$$、構築時・保持メモリ $$O(n+m)$$。各照会は $$O(1)$$、クラスの全列挙は出力数に比例する。DFS は反復的で、深いパスによる再帰はない（DSU の再帰はサイズ併合で深さ $$O(\log n)$$ 以下）。

Linux / GCC / C++20 `-O3 -mno-avx -mno-avx2`、3 回の中央値。1.2 万頂点・12,240 辺の低サイクルランクで 2,000 問（成分数と二点連結性を毎回照合）は構築 1.71 ms＋照会 0.368 ms、毎回 DSU を再構築すると 71.8 ms。2.5 万頂点・49,999 辺の三つのハブに辺が偏る例では 5.64 ms＋0.761 ms 対 404 ms。12 頂点・一問では索引の構築 5.03 µs に対し直接法 0.170 µs で、直接法が有利。

20 万頂点・約 40 万辺・20 万問では、ループ付きサイクルで構築 32.3 ms＋照会 21.1 ms、二重辺で 5 万個の K4 を鎖状に接続した例で 56.8 ms＋18.0 ms。両者は全問を解析的に照合。ハブ偏りの乱数例では 94.9 ms＋49.2 ms、各試行で抜き取った 100 問を直接再構築と照合した（ピーク RSS 約 36 MiB）。

[Library Checker: Three-Edge-Connected Components](https://judge.yosupo.jp/problem/three_edge_connected_components) の 20 公式ケースをローカル照合。公式が検証するのは三辺連結成分の分割のみ。カットペアと削除後の結果は独立テストで検証する。
