---
data:
  _extendedDependsOn: []
  _extendedRequiredBy:
  - icon: ':warning:'
    path: tests/forest_types.cpp
    title: tests/forest_types.cpp
  _extendedVerifiedWith:
  - icon: ':heavy_check_mark:'
    path: verify/verify-yosupo-tree/yosupo-rooted-tree-isomorphism-classification.test.cpp
    title: verify/verify-yosupo-tree/yosupo-rooted-tree-isomorphism-classification.test.cpp
  _isVerificationFailed: false
  _pathExtension: hpp
  _verificationStatusIcon: ':heavy_check_mark:'
  attributes:
    links:
    - https://28q.github.io/eezCPLibrary/fast/tree/ForestTypes.hpp.html
    - https://github.com/28q/eezCPLibrary/blob/main/fast/tree/ForestTypes.hpp
  bundledCode: "#line 2 \"fast/tree/ForestTypes.hpp\"\n// https://28q.github.io/eezCPLibrary/fast/tree/ForestTypes.hpp.html\n\
    #include <algorithm>\n#include <climits>\n#include <cstdint>\n#include <map>\n\
    #include <optional>\n#include <stdexcept>\n#include <tuple>\n#include <utility>\n\
    #include <vector>\n\nnamespace eez::fast {\n\n// Compare type IDs only for one\
    \ method on the same instance.\n// Counts are automorphism group sizes modulo\
    \ mod (including composite mod).\nclass ForestTypes {\npublic:\n    struct Info\
    \ { int type; std::uint32_t count; };\nprivate:\n    using U = std::uint32_t;\n\
    \    using Label = std::pair<int,int>;\n    using List = std::vector<int>;\n \
    \   int n_, types_;\n    U mod_;\n    List parent_;\n    std::vector<List> children_;\n\
    \    std::vector<Info> sub_, pinned_, free_;\n\n    U mul(U x, U y) const { return\
    \ std::uint64_t(x) * y % mod_; }\n    void check(int x) const {\n        if (x\
    \ < 0 || x >= n_) throw std::out_of_range(\"ForestTypes: vertex\");\n    }\n\n\
    \    List orient() {\n        int m = int(parent_.size());\n        List order;\n\
    \        order.reserve(m);\n        children_.clear();\n        children_.resize(m);\n\
    \        for (int i = 0; i < m; ++i) {\n            if (parent_[i] < 0) order.push_back(i);\n\
    \            else children_[parent_[i]].push_back(i);\n        }\n        for\
    \ (int i = 0; i < int(order.size()); ++i)\n            for (int u : children_[order[i]])\
    \ order.push_back(u);\n        if (int(order.size()) != m) throw std::invalid_argument(\"\
    ForestTypes: cycle\");\n        return order;\n    }\n\n    // For two centroids\
    \ the virtual root records the original edge color.\n    int classify(const List&\
    \ order, const List& color, const List& edge,\n                 std::vector<Info>&\
    \ info) {\n        using Key = std::tuple<bool,int,std::vector<Label>>;\n    \
    \    std::map<Key,int> classes;\n        info.resize(order.size());\n        auto\
    \ label = [&](int x) { return Label{edge[x], info[x].type}; };\n        for (auto\
    \ it = order.rbegin(); it != order.rend(); ++it) {\n            int v = *it;\n\
    \            List& c = children_[v];\n            std::sort(c.begin(), c.end(),\
    \ [&](int a, int b) {\n                return std::pair{label(a), a} < std::pair{label(b),\
    \ b};\n            });\n            std::vector<Label> parts;\n            parts.reserve(c.size());\n\
    \            U ways = 1 % mod_, same = 0;\n            for (int u : c) {\n   \
    \             if (parts.empty() || parts.back() != label(u)) same = 0;\n     \
    \           ways = mul(ways, mul(++same, info[u].count));\n                parts.push_back(label(u));\n\
    \            }\n            auto pos = classes.try_emplace(Key{v >= n_, color[v],\
    \ std::move(parts)},\n                                           int(classes.size())).first;\n\
    \            info[v] = {pos->second, ways};\n        }\n        return int(classes.size());\n\
    \    }\n\n    void center(const List& order, List& color, List& edge) {\n    \
    \    List size(n_, 1), roots;\n        for (auto i = order.rbegin(); i != order.rend();\
    \ ++i) {\n            if (parent_[*i] >= 0) size[parent_[*i]] += size[*i];\n \
    \           else roots.push_back(*i);\n        }\n        // Walk down the unique\
    \ strictly-heavy side from each given root.\n        for (int root : roots) {\n\
    \            int v = root, twin = -1;\n            for (;;) {\n              \
    \  int next = -1;\n                for (int x : children_[v]) {\n            \
    \        if (2 * size[x] > size[root]) next = x;\n                    if (2 *\
    \ size[x] == size[root]) twin = x;\n                }\n                if (next\
    \ < 0) break;\n                v = next;\n            }\n            int p = -1,\
    \ w = 0, x = v;\n            while (x >= 0) {\n                int y = parent_[x];\n\
    \                std::swap(w, edge[x]);\n                parent_[x] = p;\n   \
    \             p = x;\n                x = y;\n            }\n            if (twin\
    \ >= 0) {\n                parent_[v] = parent_[twin] = int(parent_.size());\n\
    \                color.push_back(edge[twin]);\n                edge[twin] = 0;\n\
    \                parent_.push_back(-1);\n                edge.push_back(0);\n\
    \            }\n        }\n    }\n\n    // Pinned types follow the unique path\
    \ from a centroid root. Compute\n    // stabilizers without dividing by the possibly\
    \ nonunit orbit size.\n    void pin(const List& order, const List& edge, const\
    \ std::vector<Info>& shape) {\n        std::map<std::tuple<int,int,int>,int> orbit;\n\
    \        pinned_.resize(order.size());\n        free_.resize(order.size());\n\
    \        U one = 1 % mod_;\n        std::vector<U> outside(order.size(), one),\
    \ prefix;\n        for (int v : order) {\n            int p = parent_[v];\n  \
    \          free_[v] = p < 0 ? shape[v] : free_[p];\n            auto key = std::tuple{p\
    \ < 0 ? -1 : pinned_[p].type, edge[v], shape[v].type};\n            int id = orbit.try_emplace(key,\
    \ int(orbit.size())).first->second;\n            pinned_[v] = {id, mul(outside[v],\
    \ shape[v].count)};\n            const List& c = children_[v];\n            auto\
    \ same = [&](int a, int b) {\n                return edge[a] == edge[b] && shape[a].type\
    \ == shape[b].type;\n            };\n            int d = int(c.size());\n    \
    \        prefix.resize(d + 1);\n            prefix[0] = outside[v];\n        \
    \    U rank = 0;\n            for (int i = 0; i < d; ++i) {\n                if\
    \ (i == 0 || !same(c[i - 1], c[i])) rank = 0;\n                prefix[i + 1] =\
    \ mul(prefix[i], mul(++rank, shape[c[i]].count));\n            }\n           \
    \ // Omitting the last factor of a group of k leaves (k-1)!.\n            U suffix\
    \ = one;\n            for (int r = d; r > 0;) {\n                int l = r - 1;\n\
    \                while (l && same(c[l - 1], c[r - 1])) --l;\n                U\
    \ out = mul(prefix[r - 1], suffix);\n                for (int i = l; i < r; ++i)\
    \ {\n                    outside[c[i]] = out;\n                    suffix = mul(suffix,\
    \ mul(U(i - l + 1), shape[c[i]].count));\n                }\n                r\
    \ = l;\n            }\n        }\n    }\n\npublic:\n    // parent[v] = -1 at roots;\
    \ their incoming edge colors are ignored.\n    ForestTypes(List parent, List color,\
    \ List edge, U mod)\n        : mod_(mod), parent_(std::move(parent)) {\n     \
    \   if (parent_.size() != color.size() || color.size() != edge.size() || !mod)\n\
    \            throw std::invalid_argument(\"ForestTypes: shape or modulus\");\n\
    \        if (color.size() > INT_MAX / 2) throw std::length_error(\"ForestTypes:\
    \ size\");\n        n_ = int(color.size());\n        for (int p : parent_) if\
    \ (p != -1) check(p);\n        List order = orient();\n        types_ = classify(order,\
    \ color, edge, sub_);\n        center(order, color, edge);\n        order = orient();\n\
    \        std::vector<Info> shape;\n        classify(order, color, edge, shape);\n\
    \        pin(order, edge, shape);\n    }\n\n    int subtree_types() const { return\
    \ types_; }\n    Info subtree(int v) const { check(v); return sub_[v]; }\n   \
    \ Info rooted(int v) const { check(v); return pinned_[v]; }\n    Info component(int\
    \ v) const { check(v); return free_[v]; }\n\n    // Witness for isomorphism of\
    \ entire components, mapping u to v.\n    // All positions outside the source\
    \ component are -1.\n    std::optional<List> mapping(int u, int v) const {\n \
    \       if (rooted(u).type != rooted(v).type) return std::nullopt;\n        List\
    \ ans(n_, -1), a(parent_.size(), -1), b(parent_.size(), -1);\n        auto mark\
    \ = [&](int x, List& next) {\n            while (parent_[x] >= 0) {\n        \
    \        next[parent_[x]] = x;\n                x = parent_[x];\n            }\n\
    \            return x;\n        };\n        std::vector<Label> jobs;\n       \
    \ jobs.emplace_back(mark(u, a), mark(v, b));\n        while (!jobs.empty()) {\n\
    \            auto [x,y] = jobs.back();\n            jobs.pop_back();\n       \
    \     if (x < n_) ans[x] = y;\n            const List& l = children_[x];\n   \
    \         const List& r = children_[y];\n            int d = int(l.size()), s\
    \ = -1, t = -1;\n            if (a[x] >= 0) {\n                for (int i = 0;\
    \ i < d; ++i) {\n                    if (l[i] == a[x]) s = i;\n              \
    \      if (r[i] == b[y]) t = i;\n                }\n            }\n          \
    \  for (int i = 0; i < d; ++i)\n                jobs.emplace_back(l[i], r[i ==\
    \ s ? t : i == t ? s : i]);\n        }\n        return ans;\n    }\n};\n} // namespace\
    \ eez::fast\n"
  code: "#pragma once  // eez CP Library: https://github.com/28q/eezCPLibrary/blob/main/fast/tree/ForestTypes.hpp\n\
    // https://28q.github.io/eezCPLibrary/fast/tree/ForestTypes.hpp.html\n#include\
    \ <algorithm>\n#include <climits>\n#include <cstdint>\n#include <map>\n#include\
    \ <optional>\n#include <stdexcept>\n#include <tuple>\n#include <utility>\n#include\
    \ <vector>\n\nnamespace eez::fast {\n\n// Compare type IDs only for one method\
    \ on the same instance.\n// Counts are automorphism group sizes modulo mod (including\
    \ composite mod).\nclass ForestTypes {\npublic:\n    struct Info { int type; std::uint32_t\
    \ count; };\nprivate:\n    using U = std::uint32_t;\n    using Label = std::pair<int,int>;\n\
    \    using List = std::vector<int>;\n    int n_, types_;\n    U mod_;\n    List\
    \ parent_;\n    std::vector<List> children_;\n    std::vector<Info> sub_, pinned_,\
    \ free_;\n\n    U mul(U x, U y) const { return std::uint64_t(x) * y % mod_; }\n\
    \    void check(int x) const {\n        if (x < 0 || x >= n_) throw std::out_of_range(\"\
    ForestTypes: vertex\");\n    }\n\n    List orient() {\n        int m = int(parent_.size());\n\
    \        List order;\n        order.reserve(m);\n        children_.clear();\n\
    \        children_.resize(m);\n        for (int i = 0; i < m; ++i) {\n       \
    \     if (parent_[i] < 0) order.push_back(i);\n            else children_[parent_[i]].push_back(i);\n\
    \        }\n        for (int i = 0; i < int(order.size()); ++i)\n            for\
    \ (int u : children_[order[i]]) order.push_back(u);\n        if (int(order.size())\
    \ != m) throw std::invalid_argument(\"ForestTypes: cycle\");\n        return order;\n\
    \    }\n\n    // For two centroids the virtual root records the original edge\
    \ color.\n    int classify(const List& order, const List& color, const List& edge,\n\
    \                 std::vector<Info>& info) {\n        using Key = std::tuple<bool,int,std::vector<Label>>;\n\
    \        std::map<Key,int> classes;\n        info.resize(order.size());\n    \
    \    auto label = [&](int x) { return Label{edge[x], info[x].type}; };\n     \
    \   for (auto it = order.rbegin(); it != order.rend(); ++it) {\n            int\
    \ v = *it;\n            List& c = children_[v];\n            std::sort(c.begin(),\
    \ c.end(), [&](int a, int b) {\n                return std::pair{label(a), a}\
    \ < std::pair{label(b), b};\n            });\n            std::vector<Label> parts;\n\
    \            parts.reserve(c.size());\n            U ways = 1 % mod_, same = 0;\n\
    \            for (int u : c) {\n                if (parts.empty() || parts.back()\
    \ != label(u)) same = 0;\n                ways = mul(ways, mul(++same, info[u].count));\n\
    \                parts.push_back(label(u));\n            }\n            auto pos\
    \ = classes.try_emplace(Key{v >= n_, color[v], std::move(parts)},\n          \
    \                                 int(classes.size())).first;\n            info[v]\
    \ = {pos->second, ways};\n        }\n        return int(classes.size());\n   \
    \ }\n\n    void center(const List& order, List& color, List& edge) {\n       \
    \ List size(n_, 1), roots;\n        for (auto i = order.rbegin(); i != order.rend();\
    \ ++i) {\n            if (parent_[*i] >= 0) size[parent_[*i]] += size[*i];\n \
    \           else roots.push_back(*i);\n        }\n        // Walk down the unique\
    \ strictly-heavy side from each given root.\n        for (int root : roots) {\n\
    \            int v = root, twin = -1;\n            for (;;) {\n              \
    \  int next = -1;\n                for (int x : children_[v]) {\n            \
    \        if (2 * size[x] > size[root]) next = x;\n                    if (2 *\
    \ size[x] == size[root]) twin = x;\n                }\n                if (next\
    \ < 0) break;\n                v = next;\n            }\n            int p = -1,\
    \ w = 0, x = v;\n            while (x >= 0) {\n                int y = parent_[x];\n\
    \                std::swap(w, edge[x]);\n                parent_[x] = p;\n   \
    \             p = x;\n                x = y;\n            }\n            if (twin\
    \ >= 0) {\n                parent_[v] = parent_[twin] = int(parent_.size());\n\
    \                color.push_back(edge[twin]);\n                edge[twin] = 0;\n\
    \                parent_.push_back(-1);\n                edge.push_back(0);\n\
    \            }\n        }\n    }\n\n    // Pinned types follow the unique path\
    \ from a centroid root. Compute\n    // stabilizers without dividing by the possibly\
    \ nonunit orbit size.\n    void pin(const List& order, const List& edge, const\
    \ std::vector<Info>& shape) {\n        std::map<std::tuple<int,int,int>,int> orbit;\n\
    \        pinned_.resize(order.size());\n        free_.resize(order.size());\n\
    \        U one = 1 % mod_;\n        std::vector<U> outside(order.size(), one),\
    \ prefix;\n        for (int v : order) {\n            int p = parent_[v];\n  \
    \          free_[v] = p < 0 ? shape[v] : free_[p];\n            auto key = std::tuple{p\
    \ < 0 ? -1 : pinned_[p].type, edge[v], shape[v].type};\n            int id = orbit.try_emplace(key,\
    \ int(orbit.size())).first->second;\n            pinned_[v] = {id, mul(outside[v],\
    \ shape[v].count)};\n            const List& c = children_[v];\n            auto\
    \ same = [&](int a, int b) {\n                return edge[a] == edge[b] && shape[a].type\
    \ == shape[b].type;\n            };\n            int d = int(c.size());\n    \
    \        prefix.resize(d + 1);\n            prefix[0] = outside[v];\n        \
    \    U rank = 0;\n            for (int i = 0; i < d; ++i) {\n                if\
    \ (i == 0 || !same(c[i - 1], c[i])) rank = 0;\n                prefix[i + 1] =\
    \ mul(prefix[i], mul(++rank, shape[c[i]].count));\n            }\n           \
    \ // Omitting the last factor of a group of k leaves (k-1)!.\n            U suffix\
    \ = one;\n            for (int r = d; r > 0;) {\n                int l = r - 1;\n\
    \                while (l && same(c[l - 1], c[r - 1])) --l;\n                U\
    \ out = mul(prefix[r - 1], suffix);\n                for (int i = l; i < r; ++i)\
    \ {\n                    outside[c[i]] = out;\n                    suffix = mul(suffix,\
    \ mul(U(i - l + 1), shape[c[i]].count));\n                }\n                r\
    \ = l;\n            }\n        }\n    }\n\npublic:\n    // parent[v] = -1 at roots;\
    \ their incoming edge colors are ignored.\n    ForestTypes(List parent, List color,\
    \ List edge, U mod)\n        : mod_(mod), parent_(std::move(parent)) {\n     \
    \   if (parent_.size() != color.size() || color.size() != edge.size() || !mod)\n\
    \            throw std::invalid_argument(\"ForestTypes: shape or modulus\");\n\
    \        if (color.size() > INT_MAX / 2) throw std::length_error(\"ForestTypes:\
    \ size\");\n        n_ = int(color.size());\n        for (int p : parent_) if\
    \ (p != -1) check(p);\n        List order = orient();\n        types_ = classify(order,\
    \ color, edge, sub_);\n        center(order, color, edge);\n        order = orient();\n\
    \        std::vector<Info> shape;\n        classify(order, color, edge, shape);\n\
    \        pin(order, edge, shape);\n    }\n\n    int subtree_types() const { return\
    \ types_; }\n    Info subtree(int v) const { check(v); return sub_[v]; }\n   \
    \ Info rooted(int v) const { check(v); return pinned_[v]; }\n    Info component(int\
    \ v) const { check(v); return free_[v]; }\n\n    // Witness for isomorphism of\
    \ entire components, mapping u to v.\n    // All positions outside the source\
    \ component are -1.\n    std::optional<List> mapping(int u, int v) const {\n \
    \       if (rooted(u).type != rooted(v).type) return std::nullopt;\n        List\
    \ ans(n_, -1), a(parent_.size(), -1), b(parent_.size(), -1);\n        auto mark\
    \ = [&](int x, List& next) {\n            while (parent_[x] >= 0) {\n        \
    \        next[parent_[x]] = x;\n                x = parent_[x];\n            }\n\
    \            return x;\n        };\n        std::vector<Label> jobs;\n       \
    \ jobs.emplace_back(mark(u, a), mark(v, b));\n        while (!jobs.empty()) {\n\
    \            auto [x,y] = jobs.back();\n            jobs.pop_back();\n       \
    \     if (x < n_) ans[x] = y;\n            const List& l = children_[x];\n   \
    \         const List& r = children_[y];\n            int d = int(l.size()), s\
    \ = -1, t = -1;\n            if (a[x] >= 0) {\n                for (int i = 0;\
    \ i < d; ++i) {\n                    if (l[i] == a[x]) s = i;\n              \
    \      if (r[i] == b[y]) t = i;\n                }\n            }\n          \
    \  for (int i = 0; i < d; ++i)\n                jobs.emplace_back(l[i], r[i ==\
    \ s ? t : i == t ? s : i]);\n        }\n        return ans;\n    }\n};\n} // namespace\
    \ eez::fast\n"
  dependsOn: []
  isVerificationFile: false
  path: fast/tree/ForestTypes.hpp
  requiredBy:
  - tests/forest_types.cpp
  timestamp: '2026-12-21 16:47:17+09:00'
  verificationStatus: LIBRARY_ALL_AC
  verifiedWith:
  - verify/verify-yosupo-tree/yosupo-rooted-tree-isomorphism-classification.test.cpp
documentation_of: fast/tree/ForestTypes.hpp
layout: document
title: "\u8272\u4ED8\u304D\u68EE\u306E\u540C\u578B\u5206\u985E\u30FB\u81EA\u5DF1\u540C\
  \u578B\u6570\u3068\u5BFE\u5FDC\u5199\u50CF"
---

頂点と辺に色の付いた静的な森を、元の根の部分木・任意頂点を根とした成分・根を区別しない成分の 3 通りで分類する。同型判定にハッシュ衝突はなく、自己同型数も任意の正の法で得られる。

## API

`eez::fast::ForestTypes(parent, vertex_color, edge_color, modulus)`。各配列は同長の `std::vector<int>`。ID は 0 始まりで根の親は −1、他の頂点は親 ID。親は子の前に並んでいなくてよい。辺色は子の位置に置き、根位置の辺色は無視する。ラベルは任意の `int`。法は正の `std::uint32_t`（合成数・1 を含む）。空の森も可。

- `subtree(v)`：入力の向きにおける、$v$ を根とした部分木。
- `rooted(v)`：$v$ を新しい根とした、$v$ の属する成分全体。
- `component(v)`：根を区別しない、$v$ の属する成分全体。
- 上記は `Info{type,count}` を返す。 `type` は **同じインスタンスの同じメソッド内**に限り比較でき、等しいことが色を保つ同型と同値。 `count` はその条件を保つ自己同型の個数を法で割った余り。法で割れるかどうかは型 ID に影響しない。
- `subtree_types()`：元の根付けで現れる部分木の型数。
- `mapping(u,v)`：$u$ 側の成分から $v$ 側へ、$u$ を $v$ に移す色付き同型を 1 つ返す。 `std::optional<std::vector<int>>`、不可能なら `std::nullopt`。成功時の配列は $n$ 要素で、元成分に含まれない ID には −1。元の根への対応を要求しない。
- 親・問い合わせ頂点の範囲外は `std::out_of_range`。配列形状、法 0、親の閉路は `std::invalid_argument`、頂点数が `INT_MAX/2` を超えると `std::length_error`。

構築 $O(n\log n)$ 時間・$O(n)$ 領域。分類の取得は $O(1)$。対応写像は失敗 $O(1)$、成功 $O(n)$ 時間・領域（全長の配列を返す）。

```cpp
#include "fast/tree/ForestTypes.hpp"
#include <cassert>

int main() {
    // 2 頂点の同色な木が 2 成分。入力での根は 0 と 3。
    eez::fast::ForestTypes d({-1,0,3,-1}, {7,7,7,7}, {0,4,4,0}, 6);
    assert(d.component(0).count == 2);
    assert(d.rooted(0).count == 1);
    assert(d.subtree(0).type != d.subtree(2).type);
    auto p = d.mapping(0, 2);
    assert(p && (*p)[0] == 2 && (*p)[1] == 3 && (*p)[2] == -1);
}
```

## 原理

各頂点を、自分の色と、子ごとの「辺色・子の型」のソート済み列で識別する。辞書の比較は完全な辞書式比較で、1 回の挿入中の各比較が見る列長は挿入する頂点の子数以下。列長の総和は $O(n)$、各辞書探索は $O(\log n)$ 比較。子ソートの総時間も $O(n\log n)$。同型な子が $k$ 個なら $k!$ 通りに並べ替えられ、掛け合わせた各部分木の自己同型数が追加の自由度になる。

成分全体は重心を根にする。重心が 2 つなら、その間に実頂点と区別した仮想根を置き、元の中央辺の色を仮想根の色に記録する。重心は同型で保存されるので、根なしの分類がこの根付き分類に帰着する。

頂点を固定する分類は、重心からその頂点への経路に沿い、親の固定型・辺色・自身の下側の型を順に辞書へ登録すればよい。固定経路沿いの子 1 個を選ぶと、同型な子 $k$ 個の群の階乗は $(k-1)!$ になる。昇順の階乗積の最後の因子 $k$ と、その子 1 個分の内側自己同型数を**積に入れず**、前後の積を合わせる。これを経路上で繰り返すため、割り算は不要。対応写像の構成では等しい子の型をソート順で対応させる。ただし両方の固定経路上の子だけは互いに割り当てるよう、同じ型の群内で必要な 2 要素を交換する。仮想根は返す配列に入れない。

## 検証・計測

Library Checker の Rooted Tree Isomorphism Classification 17 件をローカル照合。元の根での部分木分類だけを検証するもので、根なし・全根・自己同型数・対応写像は独立な小規模列挙や色付き木の再分類で照合。オンライン提出はしていない。

Linux GCC 14・C++20・`-O3 -mno-avx -mno-avx2`、3 シード中央値。色付き 900 頂点のランダム木では全根を約 0.42 ms で準備・取得、根ごとに厳密な色付き部分木分類を作り直すと 54.6 ms。元の根の部分木分類だけなら専用法が 0.13 ms で速い。20 万頂点の構築は色付きランダム 0.265 s、単色のパス 0.131 s、単色の星 0.023 s、頂点と辺を色分けした星 0.117 s。最大約 75 MiB は比較用入力・検証を含む。単色パスで端同士の写像を返し、端と内点の固定対応を拒否する 2 操作は合計約 1.85 ms。大規模ランダムの任意根は標本照合。
