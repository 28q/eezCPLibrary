---
data:
  _extendedDependsOn: []
  _extendedRequiredBy:
  - icon: ':warning:'
    path: tests/dynamic_antichain.cpp
    title: tests/dynamic_antichain.cpp
  _extendedVerifiedWith: []
  _isVerificationFailed: false
  _pathExtension: hpp
  _verificationStatusIcon: ':warning:'
  attributes:
    links:
    - https://28q.github.io/eezCPLibrary/daily/data-structure/DynamicAntichain.hpp.html
    - https://github.com/28q/eezCPLibrary/blob/main/daily/data-structure/DynamicAntichain.hpp
  bundledCode: "#line 2 \"daily/data-structure/DynamicAntichain.hpp\"\n// https://28q.github.io/eezCPLibrary/daily/data-structure/DynamicAntichain.hpp.html\n\
    #include <algorithm>\n#include <cassert>\n#include <cstddef>\n#include <limits>\n\
    #include <stdexcept>\n#include <vector>\n\nnamespace eez::daily {\n\n// Maximum-weight\
    \ antichain in a rooted forest (the empty set is allowed).\nclass DynamicMaximumWeightAntichain\
    \ {\n    using Weight = long long;\n    struct Map { Weight a = 0, b = 0; };\n\
    \    static Map compose(Map f, Map g) {\n        return {std::max(f.a, f.b + g.a),\
    \ f.b + g.b};\n    }\n    std::vector<int> parent, head, pos, end;\n    std::vector<Weight>\
    \ weight, light;\n    std::size_t size = 1;\n    std::vector<Map> tree;\n    std::vector<int>\
    \ chain;\n    Weight total = 0;\n\n    Map node(int v) const {\n        return\
    \ {std::max(weight[v], light[v]), light[v]};\n    }\n    Weight query(std::size_t\
    \ l, std::size_t r) const {\n        Map left, right;\n        for (l += size,\
    \ r += size; l < r; l /= 2, r /= 2) {\n            if (l % 2) left = compose(left,\
    \ tree[l++]);\n            if (r % 2) right = compose(tree[--r], right);\n   \
    \     }\n        return compose(left, right).a;\n    }\n    void pull(std::size_t\
    \ i) {\n        // Maps of different chains can represent overlapping subtrees.\n\
    \        // Never compose them; no chain query uses a mixed segment.\n       \
    \ if (chain[2*i] == chain[2*i+1] && chain[2*i] >= 0) {\n            chain[i] =\
    \ chain[2*i];\n            tree[i] = compose(tree[2*i], tree[2*i+1]);\n      \
    \  }\n    }\n    void write(int v) {\n        std::size_t i = size + pos[v];\n\
    \        tree[i] = node(v);\n        for (i /= 2; i; i /= 2)\n            pull(i);\n\
    \    }\npublic:\n    // parent[v] == -1 for roots. Sum of positive weights must\
    \ fit in Weight.\n    DynamicMaximumWeightAntichain(const std::vector<int>& parents,\n\
    \                                  const std::vector<Weight>& weights)\n     \
    \   : parent(parents), head(parent.size()), pos(parent.size()),\n          end(parent.size()),\
    \ weight(weights), light(parent.size()) {\n        if (parent.size() > std::size_t(std::numeric_limits<int>::max()))\n\
    \            throw std::length_error(\"too many vertices\");\n        const int\
    \ n = int(parent.size());\n        if (weight.size() != parent.size())\n     \
    \       throw std::invalid_argument(\"parent and weight sizes differ\");\n   \
    \     std::vector<std::vector<int>> children(n);\n        std::vector<int> order;\n\
    \        for (int v = 0; v < n; ++v) {\n            int p = parent[v];\n     \
    \       if (p == -1) order.push_back(v);\n            else if (0 <= p && p < n)\
    \ children[p].push_back(v);\n            else throw std::invalid_argument(\"invalid\
    \ parent\");\n        }\n        int roots = int(order.size());\n        for (int\
    \ i = 0; i < int(order.size()); ++i)\n            for (int c : children[order[i]])\
    \ order.push_back(c);\n        if (int(order.size()) != n)\n            throw\
    \ std::invalid_argument(\"parent cycle\");\n        std::vector<int> sub(n, 1),\
    \ heavy(n, -1);\n        std::vector<Weight> dp(n);\n        for (int i = n; i--\
    \ > 0;) {\n            int v = order[i];\n            for (int c : children[v])\
    \ {\n                sub[v] += sub[c];\n                light[v] += dp[c];\n \
    \               if (heavy[v] == -1 || sub[heavy[v]] < sub[c])\n              \
    \      heavy[v] = c;\n            }\n            dp[v] = std::max(weight[v], light[v]);\n\
    \            if (heavy[v] != -1) light[v] -= dp[heavy[v]];\n        }\n      \
    \  for (int i = 0; i < roots; ++i) total += dp[order[i]];\n        int cur = 0;\n\
    \        for (int v : order) {\n            if (parent[v] != -1 && heavy[parent[v]]\
    \ == v) continue;\n            for (int x = v; x != -1; x = heavy[x]) {\n    \
    \            head[x] = v;\n                pos[x] = cur++;\n            }\n  \
    \          end[v] = cur;\n        }\n        while (size < parent.size()) size\
    \ *= 2;\n        tree.resize(2 * size);\n        chain.assign(2 * size, -1);\n\
    \        for (int v = 0; v < n; ++v) {\n            tree[size + pos[v]] = node(v);\n\
    \            chain[size + pos[v]] = head[v];\n        }\n        for (std::size_t\
    \ i = size - 1; i; --i) pull(i);\n    }\n\n    void set_weight(int v, Weight w)\
    \ {\n        assert(0 <= v && v < int(parent.size()));\n        weight[v] = w;\n\
    \        while (v != -1) {\n            int h = head[v];\n            Weight old\
    \ = best_subtree(h);\n            write(v);\n            Weight delta = best_subtree(h)\
    \ - old;\n            if (delta == 0) break;\n            v = parent[h];\n   \
    \         if (v == -1) total += delta;\n            else light[v] += delta;\n\
    \        }\n    }\n    Weight best_subtree(int v) const {\n        assert(0 <=\
    \ v && v < int(parent.size()));\n        return query(pos[v], end[head[v]]);\n\
    \    }\n    Weight best_all() const { return total; }\n};\n\n} // namespace eez::daily\n"
  code: "#pragma once  // eez CP Library: https://github.com/28q/eezCPLibrary/blob/main/daily/data-structure/DynamicAntichain.hpp\n\
    // https://28q.github.io/eezCPLibrary/daily/data-structure/DynamicAntichain.hpp.html\n\
    #include <algorithm>\n#include <cassert>\n#include <cstddef>\n#include <limits>\n\
    #include <stdexcept>\n#include <vector>\n\nnamespace eez::daily {\n\n// Maximum-weight\
    \ antichain in a rooted forest (the empty set is allowed).\nclass DynamicMaximumWeightAntichain\
    \ {\n    using Weight = long long;\n    struct Map { Weight a = 0, b = 0; };\n\
    \    static Map compose(Map f, Map g) {\n        return {std::max(f.a, f.b + g.a),\
    \ f.b + g.b};\n    }\n    std::vector<int> parent, head, pos, end;\n    std::vector<Weight>\
    \ weight, light;\n    std::size_t size = 1;\n    std::vector<Map> tree;\n    std::vector<int>\
    \ chain;\n    Weight total = 0;\n\n    Map node(int v) const {\n        return\
    \ {std::max(weight[v], light[v]), light[v]};\n    }\n    Weight query(std::size_t\
    \ l, std::size_t r) const {\n        Map left, right;\n        for (l += size,\
    \ r += size; l < r; l /= 2, r /= 2) {\n            if (l % 2) left = compose(left,\
    \ tree[l++]);\n            if (r % 2) right = compose(tree[--r], right);\n   \
    \     }\n        return compose(left, right).a;\n    }\n    void pull(std::size_t\
    \ i) {\n        // Maps of different chains can represent overlapping subtrees.\n\
    \        // Never compose them; no chain query uses a mixed segment.\n       \
    \ if (chain[2*i] == chain[2*i+1] && chain[2*i] >= 0) {\n            chain[i] =\
    \ chain[2*i];\n            tree[i] = compose(tree[2*i], tree[2*i+1]);\n      \
    \  }\n    }\n    void write(int v) {\n        std::size_t i = size + pos[v];\n\
    \        tree[i] = node(v);\n        for (i /= 2; i; i /= 2)\n            pull(i);\n\
    \    }\npublic:\n    // parent[v] == -1 for roots. Sum of positive weights must\
    \ fit in Weight.\n    DynamicMaximumWeightAntichain(const std::vector<int>& parents,\n\
    \                                  const std::vector<Weight>& weights)\n     \
    \   : parent(parents), head(parent.size()), pos(parent.size()),\n          end(parent.size()),\
    \ weight(weights), light(parent.size()) {\n        if (parent.size() > std::size_t(std::numeric_limits<int>::max()))\n\
    \            throw std::length_error(\"too many vertices\");\n        const int\
    \ n = int(parent.size());\n        if (weight.size() != parent.size())\n     \
    \       throw std::invalid_argument(\"parent and weight sizes differ\");\n   \
    \     std::vector<std::vector<int>> children(n);\n        std::vector<int> order;\n\
    \        for (int v = 0; v < n; ++v) {\n            int p = parent[v];\n     \
    \       if (p == -1) order.push_back(v);\n            else if (0 <= p && p < n)\
    \ children[p].push_back(v);\n            else throw std::invalid_argument(\"invalid\
    \ parent\");\n        }\n        int roots = int(order.size());\n        for (int\
    \ i = 0; i < int(order.size()); ++i)\n            for (int c : children[order[i]])\
    \ order.push_back(c);\n        if (int(order.size()) != n)\n            throw\
    \ std::invalid_argument(\"parent cycle\");\n        std::vector<int> sub(n, 1),\
    \ heavy(n, -1);\n        std::vector<Weight> dp(n);\n        for (int i = n; i--\
    \ > 0;) {\n            int v = order[i];\n            for (int c : children[v])\
    \ {\n                sub[v] += sub[c];\n                light[v] += dp[c];\n \
    \               if (heavy[v] == -1 || sub[heavy[v]] < sub[c])\n              \
    \      heavy[v] = c;\n            }\n            dp[v] = std::max(weight[v], light[v]);\n\
    \            if (heavy[v] != -1) light[v] -= dp[heavy[v]];\n        }\n      \
    \  for (int i = 0; i < roots; ++i) total += dp[order[i]];\n        int cur = 0;\n\
    \        for (int v : order) {\n            if (parent[v] != -1 && heavy[parent[v]]\
    \ == v) continue;\n            for (int x = v; x != -1; x = heavy[x]) {\n    \
    \            head[x] = v;\n                pos[x] = cur++;\n            }\n  \
    \          end[v] = cur;\n        }\n        while (size < parent.size()) size\
    \ *= 2;\n        tree.resize(2 * size);\n        chain.assign(2 * size, -1);\n\
    \        for (int v = 0; v < n; ++v) {\n            tree[size + pos[v]] = node(v);\n\
    \            chain[size + pos[v]] = head[v];\n        }\n        for (std::size_t\
    \ i = size - 1; i; --i) pull(i);\n    }\n\n    void set_weight(int v, Weight w)\
    \ {\n        assert(0 <= v && v < int(parent.size()));\n        weight[v] = w;\n\
    \        while (v != -1) {\n            int h = head[v];\n            Weight old\
    \ = best_subtree(h);\n            write(v);\n            Weight delta = best_subtree(h)\
    \ - old;\n            if (delta == 0) break;\n            v = parent[h];\n   \
    \         if (v == -1) total += delta;\n            else light[v] += delta;\n\
    \        }\n    }\n    Weight best_subtree(int v) const {\n        assert(0 <=\
    \ v && v < int(parent.size()));\n        return query(pos[v], end[head[v]]);\n\
    \    }\n    Weight best_all() const { return total; }\n};\n\n} // namespace eez::daily\n"
  dependsOn: []
  isVerificationFile: false
  path: daily/data-structure/DynamicAntichain.hpp
  requiredBy:
  - tests/dynamic_antichain.cpp
  timestamp: '2026-12-21 16:47:17+09:00'
  verificationStatus: LIBRARY_NO_TESTS
  verifiedWith: []
documentation_of: daily/data-structure/DynamicAntichain.hpp
layout: document
title: "\u6839\u4ED8\u304D\u68EE\u306E\u52D5\u7684\u6700\u5927\u91CD\u307F\u53CD\u9396\
  \ (DynamicMaximumWeightAntichain)"
---

根付き森と頂点の点更新に対し、森全体または指定の部分木に含まれる反鎖の重みの最大合計を求める。
反鎖では祖先と子孫を同時に選べないが、兄弟や異なる木の頂点は同時に選べる。

たとえば、入れ子または互いに素な区間を包含関係の森に変換すると、
価値を更新しつつ、重ならない区間の最大価値を問い合わせられます。
交差する区間にはこの変換を使えません。

```cpp
#include "daily/data-structure/DynamicAntichain.hpp"

int main() {
    eez::daily::DynamicMaximumWeightAntichain d({-1, 0, 0, -1}, {5, 2, 4, -3});
    if (d.best_all() != 6) return 1;     // 子 1, 2 を選ぶ
    d.set_weight(1, -4);
    if (d.best_subtree(0) != 5) return 1; // 根 0 を選ぶ
    return d.best_subtree(3) != 0;       // 何も選ばない
}
```

## API

名前空間は `eez::daily` です。頂点 ID は 0 始まりです。

- `DynamicMaximumWeightAntichain(parents, weights)`:
  `parents` は `std::vector<int>`、`weights` は `std::vector<long long>`。
  `parents[v]` は頂点 `v` の親の ID で、根は `-1`。
  頂点を親から先に並べる必要はありません。
  配列長の不一致、不正な親 ID、閉路には `std::invalid_argument` を送出します。
- `void set_weight(int v, long long w)`:
  頂点 `v` の重みを `w` に置き換えます。
- `long long best_subtree(int v) const`:
  `v` とその子孫の中だけで選ぶ場合の最大合計です。
- `long long best_all() const`:
  森全体での最大合計です。空の森は 0 です。

重みは負でも構いません。空集合を選べるので、答えは常に 0 以上です。
正の重みの総和は構築時および各更新後に `long long` の範囲内である必要があります。
この条件は実行時に検査しない。更新・照会には有効な頂点 ID が必要で、範囲外を例外にする API ではない。
部分木照会はその部分木の外にある点を選ばず、森全体での最適な選択に条件を追加する照会ではない。
親子関係の更新や、選んだ頂点の復元には対応しません。

## 仕組みと計算量

頂点 `v` を選ぶと子孫は選べません。選ばなければ各子の部分木は独立です。
したがって部分木の答えは `max(weight[v], 子の答えの総和)` です。
葉の「子の答えの総和」は 0 です。

Heavy-Light 分解を使い、重い子の答えを受け取る関数
`f(x) = max(a, b + x)` を各頂点に持たせます。
`b` は軽い子の答えの総和で、`a = max(weight[v], b)` です。
同じ鎖の関数をセグメント木で合成します。
更新は鎖の先頭の答えが変わる場合だけ、その親に伝わります。

頂点数を N とします。C++20 で動作し、AVX2 は不要です。

| 操作 | 時間計算量 |
| --- | --- |
| 構築 | O(N) |
| set_weight | O(log² N) |
| best_subtree | O(log N) |
| best_all | O(1) |

保持するデータは O(N) 領域です。
