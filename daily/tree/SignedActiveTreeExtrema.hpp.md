---
data:
  _extendedDependsOn:
  - icon: ':warning:'
    path: daily/tree/CentroidDecomposition.hpp
    title: "\u91CD\u5FC3\u5206\u89E3\uFF08\u91CD\u5FC3\u6728\u30FB\u91CD\u5FC3\u7956\
      \u5148\u307E\u3067\u306E\u8DDD\u96E2\uFF09"
  _extendedRequiredBy:
  - icon: ':warning:'
    path: tests/daily_signed_active_tree_extrema.cpp
    title: tests/daily_signed_active_tree_extrema.cpp
  _extendedVerifiedWith: []
  _isVerificationFailed: false
  _pathExtension: hpp
  _verificationStatusIcon: ':warning:'
  attributes:
    links:
    - https://28q.github.io/eezCPLibrary/daily/tree/SignedActiveTreeExtrema.hpp.html
    - https://github.com/28q/eezCPLibrary/blob/main/daily/tree/SignedActiveTreeExtrema.hpp
  bundledCode: "#line 2 \"daily/tree/SignedActiveTreeExtrema.hpp\"\n// https://28q.github.io/eezCPLibrary/daily/tree/SignedActiveTreeExtrema.hpp.html\n\
    #line 2 \"daily/tree/CentroidDecomposition.hpp\"\n// https://28q.github.io/eezCPLibrary/daily/tree/CentroidDecomposition.hpp.html\n\
    #include <algorithm>\n#include <span>\n#include <stdexcept>\n#include <utility>\n\
    #include <vector>\n\nnamespace eez::daily {\n\n// Unweighted forest. dist[v][i]\
    \ is the original-tree distance to the\n// centroid ancestor at depth i (if distances\
    \ were requested).\nstruct CentroidDecomposition {\n    std::vector<int> parent,\
    \ level;\n    std::vector<std::vector<int>> dist;\n\n    CentroidDecomposition(int\
    \ n, std::span<const std::pair<int,int>> edges,\n                          bool\
    \ store_distances = false) {\n        if (n < 0 || edges.size() > (n ? std::size_t(n\
    \ - 1) : 0))\n            throw std::invalid_argument(\"expected a forest\");\n\
    \        std::vector<std::vector<int>> adj(n);\n        for (auto [u, v] : edges)\
    \ {\n            if (u < 0 || v < 0 || u >= n || v >= n) throw std::out_of_range(\"\
    forest endpoint\");\n            adj[u].push_back(v); adj[v].push_back(u);\n \
    \       }\n        parent.assign(n, -1); level.assign(n, -1);\n        if (store_distances)\
    \ dist.resize(n);\n        std::vector<int> tree_parent(n), sub(n), seen(n, -1),\
    \ order;\n        std::vector<std::pair<int,int>> todo;\n        int epoch = 0;\n\
    \        for (int root = 0; root < n; ++root) if (level[root] < 0) {\n       \
    \     todo.emplace_back(root, -1);\n            while (!todo.empty()) {\n    \
    \            auto [s, p] = todo.back(); todo.pop_back();\n                order.assign(1,\
    \ s); tree_parent[s] = -1; seen[s] = epoch;\n                for (std::size_t\
    \ k = 0; k < order.size(); ++k) {\n                    int u = order[k]; sub[u]\
    \ = 1;\n                    for (int v : adj[u]) if (level[v] < 0 && v != tree_parent[u])\
    \ {\n                        if (seen[v] == epoch) throw std::invalid_argument(\"\
    forest has a cycle\");\n                        seen[v] = epoch; tree_parent[v]\
    \ = u; order.push_back(v);\n                    }\n                }\n       \
    \         ++epoch;\n                const int count = int(order.size());\n   \
    \             // Follow the only child whose subtree exceeds half, if it exists.\n\
    \                int c = s;\n                for (auto it = order.rbegin(); it\
    \ != order.rend(); ++it) {\n                    int u = *it;\n               \
    \     if (tree_parent[u] >= 0) sub[tree_parent[u]] += sub[u];\n              \
    \      if (sub[u] > count / 2 && c == s) c = u;\n                }\n         \
    \       parent[c] = p; level[c] = p == -1 ? 0 : level[p] + 1;\n              \
    \  if (store_distances) {\n                    order.assign(1, c); tree_parent[c]\
    \ = -1; dist[c].push_back(0);\n                    for (std::size_t k = 0; k <\
    \ order.size(); ++k) {\n                        int u = order[k];\n          \
    \              for (int v : adj[u]) if (level[v] < 0 && v != tree_parent[u]) {\n\
    \                            tree_parent[v] = u; dist[v].push_back(dist[u].back()\
    \ + 1);\n                            order.push_back(v);\n                   \
    \     }\n                    }\n                }\n                for (int v\
    \ : adj[c]) if (level[v] < 0) todo.emplace_back(v, c);\n            }\n      \
    \  }\n    }\n};\n\n} // namespace eez::daily\n#line 4 \"daily/tree/SignedActiveTreeExtrema.hpp\"\
    \n#include <array>\n#include <cstddef>\n#include <limits>\n#include <optional>\n\
    #include <set>\n#line 11 \"daily/tree/SignedActiveTreeExtrema.hpp\"\n#include\
    \ <tuple>\n#line 14 \"daily/tree/SignedActiveTreeExtrema.hpp\"\n\nnamespace eez::daily\
    \ {\n\nstruct SignedActiveTreeEdge { int u,v; long long weight; };\nstruct SignedActiveTreeHit\
    \ { int vertex; long long weight; };\nstruct SignedActiveExtrema { SignedActiveTreeHit\
    \ minimum,maximum; };\n\nclass SignedActiveTreeExtrema {\n    using I = long long;\n\
    \    using U = unsigned long long;\n    using Id = std::size_t;\n    using Pick\
    \ = std::tuple<I,int,Id>;\n    using Two = std::array<std::optional<Pick>,2>;\n\
    \    struct Step { int centroid; Id branch; I weight; };\n    struct Center {\
    \ std::set<Pick> low,high; Two low_two{},high_two{}; };\n    std::vector<std::vector<Step>>\
    \ steps;\n    std::vector<std::set<std::pair<I,int>>> branches;\n    std::vector<Center>\
    \ centers;\n    std::vector<bool> active_;\n\n    static std::size_t checked(int\
    \ n) {\n        if (n < 0) throw std::invalid_argument(\"negative signed active\
    \ forest size\");\n        return n;\n    }\n    void check(int v) const {\n \
    \       if (v < 0 || static_cast<Id>(v) >= active_.size())\n            throw\
    \ std::out_of_range(\"signed active forest vertex\");\n    }\n    template<class\
    \ It>\n    static Two two(It first,It last) {\n        Two answer{};\n       \
    \ for (int i = 0; i < 2 && first != last; ++i,++first) answer[i] = *first;\n \
    \       return answer;\n    }\n    void change(const Step& s,int v,bool enabled)\
    \ {\n        auto& branch = branches[s.branch];\n        auto& center = centers[s.centroid];\n\
    \        auto low = [&] { return Pick{branch.begin()->first,branch.begin()->second,s.branch};\
    \ };\n        auto high = [&] { return Pick{branch.rbegin()->first,branch.rbegin()->second,s.branch};\
    \ };\n        if (!branch.empty()) { center.low.erase(low()); center.high.erase(high());\
    \ }\n        if (enabled) branch.insert({s.weight,v});\n        else branch.erase({s.weight,v});\n\
    \        if (!branch.empty()) { center.low.insert(low()); center.high.insert(high());\
    \ }\n        center.low_two = two(center.low.begin(),center.low.end());\n    \
    \    center.high_two = two(center.high.rbegin(),center.high.rend());\n    }\n\n\
    public:\n    SignedActiveTreeExtrema(int n,std::span<const SignedActiveTreeEdge>\
    \ edges)\n        : steps(checked(n)),centers(n),active_(n) {\n        constexpr\
    \ U bound = static_cast<U>(std::numeric_limits<I>::max());\n        U absolute\
    \ = 0;\n        std::vector<std::pair<int,int>> pairs;\n        std::vector<std::vector<std::pair<int,I>>>\
    \ adj(n);\n        pairs.reserve(edges.size());\n        for (auto [u,v,w] : edges)\
    \ {\n            check(u); check(v);\n            const U mag = w < 0 ? U{0}-static_cast<U>(w)\
    \ : static_cast<U>(w);\n            if (mag > bound-absolute) throw std::overflow_error(\"\
    sum of absolute forest edge weights\");\n            absolute += mag;\n      \
    \      pairs.emplace_back(u,v);\n            adj[u].emplace_back(v,w); adj[v].emplace_back(u,w);\n\
    \        }\n        const CentroidDecomposition tree(n,pairs);\n        if (edges.size()\
    \ > branches.max_size() || steps.size() > branches.max_size()-edges.size())\n\
    \            throw std::length_error(\"too many signed active forest branches\"\
    );\n        branches.reserve(steps.size()+edges.size());\n        struct Visit\
    \ { int v,parent; I w; };\n        std::vector<Visit> queue;\n        for (int\
    \ c = 0; c < n; ++c) {\n            steps[c].push_back({c,branches.size(),0});\n\
    \            branches.emplace_back();\n            for (auto [first,edge] : adj[c])\
    \ if (tree.level[first] > tree.level[c]) {\n                const Id branch =\
    \ branches.size();\n                branches.emplace_back();\n               \
    \ queue.assign(1,Visit{first,c,edge});\n                for (Id i = 0; i < queue.size();\
    \ ++i) {\n                    const auto [u,p,w] = queue[i];\n               \
    \     steps[u].push_back({c,branch,w});\n                    for (auto [v,x] :\
    \ adj[u]) if (v != p && tree.level[v] > tree.level[c])\n                     \
    \   queue.push_back({v,u,w+x});\n                }\n            }\n        }\n\
    \    }\n    bool active(int v) const { check(v); return active_[v]; }\n    bool\
    \ set_active(int v,bool enabled = true) {\n        if (active(v) == enabled) return\
    \ false;\n        for (const auto& s : steps[v]) change(s,v,enabled);\n      \
    \  active_[v] = enabled;\n        return true;\n    }\n    std::optional<SignedActiveExtrema>\
    \ query(int v,bool exclude_self = false) const {\n        check(v);\n        std::optional<SignedActiveExtrema>\
    \ result;\n        for (const auto& s : steps[v]) {\n            const auto& center\
    \ = centers[s.centroid];\n            const auto pick = [&](const Two& a) -> const\
    \ std::optional<Pick>& {\n                const bool exclude = s.centroid != v\
    \ || exclude_self;\n                return a[exclude && a[0] && std::get<2>(*a[0])\
    \ == s.branch];\n            };\n            const auto& a = pick(center.low_two);\n\
    \            const auto& b = pick(center.high_two);\n            if (!a || !b)\
    \ continue;\n            const SignedActiveTreeHit lo{std::get<1>(*a),s.weight+std::get<0>(*a)};\n\
    \            const SignedActiveTreeHit hi{std::get<1>(*b),s.weight+std::get<0>(*b)};\n\
    \            if (!result) result = SignedActiveExtrema{lo,hi};\n            else\
    \ {\n                if (lo.weight < result->minimum.weight) result->minimum =\
    \ lo;\n                if (hi.weight > result->maximum.weight) result->maximum\
    \ = hi;\n            }\n        }\n        return result;\n    }\n};\n\n} // namespace\
    \ eez::daily\n"
  code: "#pragma once  // eez CP Library: https://github.com/28q/eezCPLibrary/blob/main/daily/tree/SignedActiveTreeExtrema.hpp\n\
    // https://28q.github.io/eezCPLibrary/daily/tree/SignedActiveTreeExtrema.hpp.html\n\
    #include \"CentroidDecomposition.hpp\"\n#include <array>\n#include <cstddef>\n\
    #include <limits>\n#include <optional>\n#include <set>\n#include <span>\n#include\
    \ <stdexcept>\n#include <tuple>\n#include <utility>\n#include <vector>\n\nnamespace\
    \ eez::daily {\n\nstruct SignedActiveTreeEdge { int u,v; long long weight; };\n\
    struct SignedActiveTreeHit { int vertex; long long weight; };\nstruct SignedActiveExtrema\
    \ { SignedActiveTreeHit minimum,maximum; };\n\nclass SignedActiveTreeExtrema {\n\
    \    using I = long long;\n    using U = unsigned long long;\n    using Id = std::size_t;\n\
    \    using Pick = std::tuple<I,int,Id>;\n    using Two = std::array<std::optional<Pick>,2>;\n\
    \    struct Step { int centroid; Id branch; I weight; };\n    struct Center {\
    \ std::set<Pick> low,high; Two low_two{},high_two{}; };\n    std::vector<std::vector<Step>>\
    \ steps;\n    std::vector<std::set<std::pair<I,int>>> branches;\n    std::vector<Center>\
    \ centers;\n    std::vector<bool> active_;\n\n    static std::size_t checked(int\
    \ n) {\n        if (n < 0) throw std::invalid_argument(\"negative signed active\
    \ forest size\");\n        return n;\n    }\n    void check(int v) const {\n \
    \       if (v < 0 || static_cast<Id>(v) >= active_.size())\n            throw\
    \ std::out_of_range(\"signed active forest vertex\");\n    }\n    template<class\
    \ It>\n    static Two two(It first,It last) {\n        Two answer{};\n       \
    \ for (int i = 0; i < 2 && first != last; ++i,++first) answer[i] = *first;\n \
    \       return answer;\n    }\n    void change(const Step& s,int v,bool enabled)\
    \ {\n        auto& branch = branches[s.branch];\n        auto& center = centers[s.centroid];\n\
    \        auto low = [&] { return Pick{branch.begin()->first,branch.begin()->second,s.branch};\
    \ };\n        auto high = [&] { return Pick{branch.rbegin()->first,branch.rbegin()->second,s.branch};\
    \ };\n        if (!branch.empty()) { center.low.erase(low()); center.high.erase(high());\
    \ }\n        if (enabled) branch.insert({s.weight,v});\n        else branch.erase({s.weight,v});\n\
    \        if (!branch.empty()) { center.low.insert(low()); center.high.insert(high());\
    \ }\n        center.low_two = two(center.low.begin(),center.low.end());\n    \
    \    center.high_two = two(center.high.rbegin(),center.high.rend());\n    }\n\n\
    public:\n    SignedActiveTreeExtrema(int n,std::span<const SignedActiveTreeEdge>\
    \ edges)\n        : steps(checked(n)),centers(n),active_(n) {\n        constexpr\
    \ U bound = static_cast<U>(std::numeric_limits<I>::max());\n        U absolute\
    \ = 0;\n        std::vector<std::pair<int,int>> pairs;\n        std::vector<std::vector<std::pair<int,I>>>\
    \ adj(n);\n        pairs.reserve(edges.size());\n        for (auto [u,v,w] : edges)\
    \ {\n            check(u); check(v);\n            const U mag = w < 0 ? U{0}-static_cast<U>(w)\
    \ : static_cast<U>(w);\n            if (mag > bound-absolute) throw std::overflow_error(\"\
    sum of absolute forest edge weights\");\n            absolute += mag;\n      \
    \      pairs.emplace_back(u,v);\n            adj[u].emplace_back(v,w); adj[v].emplace_back(u,w);\n\
    \        }\n        const CentroidDecomposition tree(n,pairs);\n        if (edges.size()\
    \ > branches.max_size() || steps.size() > branches.max_size()-edges.size())\n\
    \            throw std::length_error(\"too many signed active forest branches\"\
    );\n        branches.reserve(steps.size()+edges.size());\n        struct Visit\
    \ { int v,parent; I w; };\n        std::vector<Visit> queue;\n        for (int\
    \ c = 0; c < n; ++c) {\n            steps[c].push_back({c,branches.size(),0});\n\
    \            branches.emplace_back();\n            for (auto [first,edge] : adj[c])\
    \ if (tree.level[first] > tree.level[c]) {\n                const Id branch =\
    \ branches.size();\n                branches.emplace_back();\n               \
    \ queue.assign(1,Visit{first,c,edge});\n                for (Id i = 0; i < queue.size();\
    \ ++i) {\n                    const auto [u,p,w] = queue[i];\n               \
    \     steps[u].push_back({c,branch,w});\n                    for (auto [v,x] :\
    \ adj[u]) if (v != p && tree.level[v] > tree.level[c])\n                     \
    \   queue.push_back({v,u,w+x});\n                }\n            }\n        }\n\
    \    }\n    bool active(int v) const { check(v); return active_[v]; }\n    bool\
    \ set_active(int v,bool enabled = true) {\n        if (active(v) == enabled) return\
    \ false;\n        for (const auto& s : steps[v]) change(s,v,enabled);\n      \
    \  active_[v] = enabled;\n        return true;\n    }\n    std::optional<SignedActiveExtrema>\
    \ query(int v,bool exclude_self = false) const {\n        check(v);\n        std::optional<SignedActiveExtrema>\
    \ result;\n        for (const auto& s : steps[v]) {\n            const auto& center\
    \ = centers[s.centroid];\n            const auto pick = [&](const Two& a) -> const\
    \ std::optional<Pick>& {\n                const bool exclude = s.centroid != v\
    \ || exclude_self;\n                return a[exclude && a[0] && std::get<2>(*a[0])\
    \ == s.branch];\n            };\n            const auto& a = pick(center.low_two);\n\
    \            const auto& b = pick(center.high_two);\n            if (!a || !b)\
    \ continue;\n            const SignedActiveTreeHit lo{std::get<1>(*a),s.weight+std::get<0>(*a)};\n\
    \            const SignedActiveTreeHit hi{std::get<1>(*b),s.weight+std::get<0>(*b)};\n\
    \            if (!result) result = SignedActiveExtrema{lo,hi};\n            else\
    \ {\n                if (lo.weight < result->minimum.weight) result->minimum =\
    \ lo;\n                if (hi.weight > result->maximum.weight) result->maximum\
    \ = hi;\n            }\n        }\n        return result;\n    }\n};\n\n} // namespace\
    \ eez::daily\n"
  dependsOn:
  - daily/tree/CentroidDecomposition.hpp
  isVerificationFile: false
  path: daily/tree/SignedActiveTreeExtrema.hpp
  requiredBy:
  - tests/daily_signed_active_tree_extrema.cpp
  timestamp: '2026-12-21 16:47:17+09:00'
  verificationStatus: LIBRARY_NO_TESTS
  verifiedWith: []
documentation_of: daily/tree/SignedActiveTreeExtrema.hpp
layout: document
title: "\u7B26\u53F7\u4ED8\u304D\u8FBA\u306E\u68EE\u3067\u306E\u6709\u52B9\u9802\u70B9\
  \u307E\u3067\u306E\u6700\u5C0F\u30FB\u6700\u5927\u91CD\u307F (SignedActiveTreeExtrema)"
---

辺に正負の重みが付いた森が与えられる。頂点の有効・無効を切り替えながら、指定頂点から有効頂点までの単純パスの重みの最小値と最大値を求める。

## 問題例

経路に費用となる辺と割引となる辺がある。出発点から利用可能な目的地までの最小費用・最大費用と、その目的地を求める。途中は無効頂点も通ってよい。

## API

- `SignedActiveTreeExtrema(n,edges)`: 無向森の `SignedActiveTreeEdge{u,v,weight}` から構築する。符号付き辺重みの絶対値の合計は `LLONG_MAX` 以下。全頂点は初期状態で無効。
- `set_active(v,enabled=true)`: 有効状態を設定し、変更したかを返す。`active(v)` は現在の状態。
- `query(v,exclude_self=false)`: 同じ連結成分にある有効頂点から `minimum` と `maximum` を返す。それぞれ目的地 `vertex` とパスの `weight` を持つ。`exclude_self` が真なら `v` を除く。候補がなければ `nullopt`。
- 重みは単純パス上の総和であり、負の値も返る。対象の有効・無効のみ変えられ、辺は固定。

## 計算量

構築 $O(N\log N)$、更新 $O(\log^2 N)$、取得 $O(\log N)$、領域 $O(N\log N)$。

頂点数 $1$ 以下では、構築と有効な各操作の時間・領域は定数。
$N$ は頂点数。辺重みの非負性を仮定する距離の三角不等式は使いません。 C++20、AVX2 不要です。

重心分解の重心ごとに、枝別の有効頂点までの最小・最大重みを持つ。照会点と同じ枝は除外し、その重心を必ず通るパスだけを比較するので、負辺があっても正確に求められる。

```cpp
#include "daily/tree/SignedActiveTreeExtrema.hpp"
#include <cassert>

int main() {
    using namespace eez::daily;
        const std::vector<SignedActiveTreeEdge> edges{ {0,1,-3}, {1,2,5}, {1,3,1} };
        SignedActiveTreeExtrema x(4,edges);
        x.set_active(0);
        x.set_active(2);
        const auto a = x.query(3);
        assert(a && a->minimum.weight==-2 && a->maximum.weight==6);
}
```
