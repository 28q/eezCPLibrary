---
data:
  _extendedDependsOn: []
  _extendedRequiredBy:
  - icon: ':warning:'
    path: tests/cut_forest_fold.cpp
    title: tests/cut_forest_fold.cpp
  _extendedVerifiedWith: []
  _isVerificationFailed: false
  _pathExtension: hpp
  _verificationStatusIcon: ':warning:'
  attributes:
    links:
    - https://28q.github.io/eezCPLibrary/daily/tree/cut_forest_fold.hpp.html
    - https://github.com/28q/eezCPLibrary/blob/main/daily/tree/cut_forest_fold.hpp
  bundledCode: "#line 2 \"daily/tree/cut_forest_fold.hpp\"\n// https://28q.github.io/eezCPLibrary/daily/tree/cut_forest_fold.hpp.html\n\
    #include <algorithm>\n#include <cstddef>\n#include <limits>\n#include <stdexcept>\n\
    #include <utility>\n#include <vector>\n\nnamespace eez::daily {\n// Nonempty undirected\
    \ tree. Fold order is DFS preorder from root, visiting\n// adjacency in input\
    \ edge order. op must be associative with identity e.\ntemplate<class T, class\
    \ Op>\nclass CutForestFold {\n    int n_, root_;\n    T e_;\n    Op op_;\n   \
    \ std::vector<int> tin_, tout_, child_;\n    std::vector<T> seg_;\n\n    T fold(int\
    \ first, int last) const {\n        auto l = std::size_t(n_) + first, r = std::size_t(n_)\
    \ + last;\n        T left = e_, right = e_;\n        for (; l < r; l /= 2, r /=\
    \ 2) {\n            if (l & 1) left = op_(left, seg_[l++]);\n            if (r\
    \ & 1) right = op_(seg_[--r], right);\n        }\n        return op_(left, right);\n\
    \    }\n\npublic:\n    CutForestFold(const std::vector<std::pair<int, int>>& edges,\n\
    \                  const std::vector<T>& values, T e, Op op, int root = 0)\n \
    \       : root_(root), e_(std::move(e)), op_(std::move(op)) {\n        if (values.empty()\
    \ || values.size() > std::size_t(std::numeric_limits<int>::max()) ||\n       \
    \     edges.size() != values.size() - 1)\n            throw std::invalid_argument(\"\
    expected nonempty tree with n-1 edges\");\n        n_ = static_cast<int>(values.size());\n\
    \        if (root < 0 || root >= n_) throw std::out_of_range(\"root vertex\");\n\
    \        std::vector<std::vector<std::pair<int, int>>> adj(n_);\n        for (int\
    \ id = 0; id < n_ - 1; ++id) {\n            auto [u, v] = edges[id];\n       \
    \     if (u < 0 || u >= n_ || v < 0 || v >= n_) throw std::out_of_range(\"edge\
    \ endpoint\");\n            adj[u].emplace_back(v, id);\n            adj[v].emplace_back(u,\
    \ id);\n        }\n        tin_.assign(n_, -1);\n        tout_.resize(n_);\n \
    \       child_.resize(n_ - 1);\n        seg_.assign(std::size_t(n_) * 2, e_);\n\
    \        struct Frame { int v, edge; std::size_t next; };\n        std::vector<Frame>\
    \ dfs{{root, -1, 0}};\n        int clock = 1;\n        tin_[root] = 0;\n     \
    \   seg_[n_] = values[root];\n        while (!dfs.empty()) {\n            auto&\
    \ f = dfs.back();\n            if (f.next == adj[f.v].size()) {\n            \
    \    tout_[f.v] = clock;\n                dfs.pop_back();\n                continue;\n\
    \            }\n            const auto [v, id] = adj[f.v][f.next++];\n       \
    \     if (id == f.edge) continue;\n            if (tin_[v] >= 0) throw std::invalid_argument(\"\
    cycle in tree\");\n            child_[id] = v;\n            tin_[v] = clock++;\n\
    \            seg_[std::size_t(n_) + tin_[v]] = values[v];\n            dfs.push_back({v,\
    \ id, 0});\n        }\n        if (clock != n_) throw std::invalid_argument(\"\
    disconnected tree\");\n        for (int i = n_; --i > 0;)\n            seg_[i]\
    \ = op_(seg_[std::size_t(i) * 2], seg_[std::size_t(i) * 2 + 1]);\n    }\n\n  \
    \  void set(int v, T value) {\n        if (v < 0 || v >= n_) throw std::out_of_range(\"\
    vertex index\");\n        auto i = std::size_t(n_) + tin_[v];\n        seg_[i]\
    \ = std::move(value);\n        while ((i /= 2) != 0) seg_[i] = op_(seg_[2*i],\
    \ seg_[2*i+1]);\n    }\n\n    // Return (rootmost vertex, preorder fold) for each\
    \ component, in preorder\n    // of those vertices. Cut IDs refer to the original\
    \ input order.\n    std::vector<std::pair<int, T>> fold_components(const std::vector<int>&\
    \ cut_edges) const {\n        std::vector<int> cuts;\n        cuts.reserve(cut_edges.size());\n\
    \        for (int id : cut_edges) {\n            if (id < 0 || id >= n_ - 1) throw\
    \ std::out_of_range(\"cut edge index\");\n            cuts.push_back(child_[id]);\n\
    \        }\n        std::sort(cuts.begin(), cuts.end(), [&](int x, int y) { return\
    \ tin_[x] < tin_[y]; });\n        cuts.erase(std::unique(cuts.begin(), cuts.end()),\
    \ cuts.end());\n\n        std::vector<std::pair<int, T>> answer;\n        answer.reserve(cuts.size()\
    \ + 1);\n        struct Frame { std::size_t component; int next; };\n        std::vector<Frame>\
    \ stack;\n        auto push = [&](int v) {\n            stack.push_back({answer.size(),\
    \ tin_[v]});\n            answer.emplace_back(v, e_);\n        };\n        auto\
    \ append_gap = [&](const Frame& f, int last) {\n            auto& value = answer[f.component].second;\n\
    \            if (f.next < last) value = op_(value, fold(f.next, last));\n    \
    \    };\n        auto finish = [&] {\n            const auto& f = stack.back();\n\
    \            append_gap(f, tout_[answer[f.component].first]);\n            stack.pop_back();\n\
    \        };\n\n        push(root_);\n        for (int v : cuts) {\n          \
    \  while (tout_[answer[stack.back().component].first] <= tin_[v]) finish();\n\
    \            auto& parent = stack.back();\n            append_gap(parent, tin_[v]);\n\
    \            parent.next = tout_[v];\n            push(v);\n        }\n      \
    \  while (!stack.empty()) finish();\n        return answer;\n    }\n};\n} // namespace\
    \ eez::daily\n"
  code: "#pragma once  // eez CP Library: https://github.com/28q/eezCPLibrary/blob/main/daily/tree/cut_forest_fold.hpp\n\
    // https://28q.github.io/eezCPLibrary/daily/tree/cut_forest_fold.hpp.html\n#include\
    \ <algorithm>\n#include <cstddef>\n#include <limits>\n#include <stdexcept>\n#include\
    \ <utility>\n#include <vector>\n\nnamespace eez::daily {\n// Nonempty undirected\
    \ tree. Fold order is DFS preorder from root, visiting\n// adjacency in input\
    \ edge order. op must be associative with identity e.\ntemplate<class T, class\
    \ Op>\nclass CutForestFold {\n    int n_, root_;\n    T e_;\n    Op op_;\n   \
    \ std::vector<int> tin_, tout_, child_;\n    std::vector<T> seg_;\n\n    T fold(int\
    \ first, int last) const {\n        auto l = std::size_t(n_) + first, r = std::size_t(n_)\
    \ + last;\n        T left = e_, right = e_;\n        for (; l < r; l /= 2, r /=\
    \ 2) {\n            if (l & 1) left = op_(left, seg_[l++]);\n            if (r\
    \ & 1) right = op_(seg_[--r], right);\n        }\n        return op_(left, right);\n\
    \    }\n\npublic:\n    CutForestFold(const std::vector<std::pair<int, int>>& edges,\n\
    \                  const std::vector<T>& values, T e, Op op, int root = 0)\n \
    \       : root_(root), e_(std::move(e)), op_(std::move(op)) {\n        if (values.empty()\
    \ || values.size() > std::size_t(std::numeric_limits<int>::max()) ||\n       \
    \     edges.size() != values.size() - 1)\n            throw std::invalid_argument(\"\
    expected nonempty tree with n-1 edges\");\n        n_ = static_cast<int>(values.size());\n\
    \        if (root < 0 || root >= n_) throw std::out_of_range(\"root vertex\");\n\
    \        std::vector<std::vector<std::pair<int, int>>> adj(n_);\n        for (int\
    \ id = 0; id < n_ - 1; ++id) {\n            auto [u, v] = edges[id];\n       \
    \     if (u < 0 || u >= n_ || v < 0 || v >= n_) throw std::out_of_range(\"edge\
    \ endpoint\");\n            adj[u].emplace_back(v, id);\n            adj[v].emplace_back(u,\
    \ id);\n        }\n        tin_.assign(n_, -1);\n        tout_.resize(n_);\n \
    \       child_.resize(n_ - 1);\n        seg_.assign(std::size_t(n_) * 2, e_);\n\
    \        struct Frame { int v, edge; std::size_t next; };\n        std::vector<Frame>\
    \ dfs{{root, -1, 0}};\n        int clock = 1;\n        tin_[root] = 0;\n     \
    \   seg_[n_] = values[root];\n        while (!dfs.empty()) {\n            auto&\
    \ f = dfs.back();\n            if (f.next == adj[f.v].size()) {\n            \
    \    tout_[f.v] = clock;\n                dfs.pop_back();\n                continue;\n\
    \            }\n            const auto [v, id] = adj[f.v][f.next++];\n       \
    \     if (id == f.edge) continue;\n            if (tin_[v] >= 0) throw std::invalid_argument(\"\
    cycle in tree\");\n            child_[id] = v;\n            tin_[v] = clock++;\n\
    \            seg_[std::size_t(n_) + tin_[v]] = values[v];\n            dfs.push_back({v,\
    \ id, 0});\n        }\n        if (clock != n_) throw std::invalid_argument(\"\
    disconnected tree\");\n        for (int i = n_; --i > 0;)\n            seg_[i]\
    \ = op_(seg_[std::size_t(i) * 2], seg_[std::size_t(i) * 2 + 1]);\n    }\n\n  \
    \  void set(int v, T value) {\n        if (v < 0 || v >= n_) throw std::out_of_range(\"\
    vertex index\");\n        auto i = std::size_t(n_) + tin_[v];\n        seg_[i]\
    \ = std::move(value);\n        while ((i /= 2) != 0) seg_[i] = op_(seg_[2*i],\
    \ seg_[2*i+1]);\n    }\n\n    // Return (rootmost vertex, preorder fold) for each\
    \ component, in preorder\n    // of those vertices. Cut IDs refer to the original\
    \ input order.\n    std::vector<std::pair<int, T>> fold_components(const std::vector<int>&\
    \ cut_edges) const {\n        std::vector<int> cuts;\n        cuts.reserve(cut_edges.size());\n\
    \        for (int id : cut_edges) {\n            if (id < 0 || id >= n_ - 1) throw\
    \ std::out_of_range(\"cut edge index\");\n            cuts.push_back(child_[id]);\n\
    \        }\n        std::sort(cuts.begin(), cuts.end(), [&](int x, int y) { return\
    \ tin_[x] < tin_[y]; });\n        cuts.erase(std::unique(cuts.begin(), cuts.end()),\
    \ cuts.end());\n\n        std::vector<std::pair<int, T>> answer;\n        answer.reserve(cuts.size()\
    \ + 1);\n        struct Frame { std::size_t component; int next; };\n        std::vector<Frame>\
    \ stack;\n        auto push = [&](int v) {\n            stack.push_back({answer.size(),\
    \ tin_[v]});\n            answer.emplace_back(v, e_);\n        };\n        auto\
    \ append_gap = [&](const Frame& f, int last) {\n            auto& value = answer[f.component].second;\n\
    \            if (f.next < last) value = op_(value, fold(f.next, last));\n    \
    \    };\n        auto finish = [&] {\n            const auto& f = stack.back();\n\
    \            append_gap(f, tout_[answer[f.component].first]);\n            stack.pop_back();\n\
    \        };\n\n        push(root_);\n        for (int v : cuts) {\n          \
    \  while (tout_[answer[stack.back().component].first] <= tin_[v]) finish();\n\
    \            auto& parent = stack.back();\n            append_gap(parent, tin_[v]);\n\
    \            parent.next = tout_[v];\n            push(v);\n        }\n      \
    \  while (!stack.empty()) finish();\n        return answer;\n    }\n};\n} // namespace\
    \ eez::daily\n"
  dependsOn: []
  isVerificationFile: false
  path: daily/tree/cut_forest_fold.hpp
  requiredBy:
  - tests/cut_forest_fold.cpp
  timestamp: '2026-12-21 16:47:17+09:00'
  verificationStatus: LIBRARY_NO_TESTS
  verifiedWith: []
documentation_of: daily/tree/cut_forest_fold.hpp
layout: document
title: "\u6307\u5B9A\u8FBA\u3092\u5207\u3063\u305F\u6728\u306E\u6210\u5206\u96C6\u7D04"
---

頂点値を持つ固定木と、照会ごとの削除辺集合に対し、残る各連結成分の頂点値を、元の DFS 順のまま集約する。
頂点値の点更新は次の照会に反映するが、辺削除は照会同士で累積しない。

## API

- `CutForestFold f(edges, values, e, op, root = 0)`：空でない無向木を作る。
  `edges` は端点の組の `std::vector`、`values[v]` は頂点 `v` の初期値。
  頂点・辺番号は 0 始まり。辺番号は入力順。
  `op` は単位元 `e` を持つ結合的な演算で、const 呼び出し可能であること。
- `f.set(v, value)`：頂点値を置き換える。
- `f.fold_components(cut_edges)`：切る辺番号を `std::vector<int>` で渡す。
  重複は無視する。異なる辺を $C$ 本切ると、`(代表, 集約)` の組を $C+1$ 個返す。
  切らない照会でも元の木全体を 1 組返す。
  代表は元の根に最も近い頂点。

集約の順番は、各頂点の隣接辺を入力順にたどった**元の木の DFS 行きがけ順**。
成分内に属する頂点だけを残した順で演算する。
戻り値の成分も、その代表の行きがけ順に並ぶ。
根・端点・更新頂点・切る辺番号が範囲外なら `std::out_of_range`。
辺数や木の構造が不正なら `std::invalid_argument`。

```cpp
#include "daily/tree/cut_forest_fold.hpp"
#include <string>

int main() {
    std::vector<std::pair<int, int>> edges{ {0, 1}, {0, 2}, {1, 3} };
    std::vector<std::string> values{"a", "b", "c", "d"};
    eez::daily::CutForestFold f(edges, values, std::string{},
        [](const auto& l, const auto& r) { return l + r; });
    f.set(3, "D");
    const auto ans = f.fold_components({0});
    return ans.size() == 2 && ans[0].second == "ac"
           && ans[1].first == 1 && ans[1].second == "bD" ? 0 : 1;
}
```

### 原理と計算量

辺を切ることは、その子を根とする部分木区間を親側から切り離すことに対応。
部分木区間は互いに離れるか包含し合うため、開始時刻順に並べて
スタックで包含を処理する。残った区間の集約値はセグメント木から得る。

頂点数を $n$、切る辺の入力数を $k$ とする。構築 $O(n)$、更新 $O(\log n)$、
切断辺があるなら、異なる切断辺数を $C$ として照会 $O(k\log k+C\log n)$。切断辺を指定しない照会は $O(\log n)$（$n=1$ では定数）。
常駐領域は $O(n)$、問い合わせ中の追加領域は出力を含め $O(k)$（切断辺がなければ定数）。
値の保存と演算・コピーを定数時間として数える。
