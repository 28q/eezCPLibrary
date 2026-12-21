---
data:
  _extendedDependsOn: []
  _extendedRequiredBy:
  - icon: ':warning:'
    path: tests/daily_tree_long_path_packing.cpp
    title: tests/daily_tree_long_path_packing.cpp
  _extendedVerifiedWith: []
  _isVerificationFailed: false
  _pathExtension: hpp
  _verificationStatusIcon: ':warning:'
  attributes:
    links:
    - https://28q.github.io/eezCPLibrary/daily/tree/TreeLongPathPacking.hpp.html
    - https://github.com/28q/eezCPLibrary/blob/main/daily/tree/TreeLongPathPacking.hpp
  bundledCode: "#line 2 \"daily/tree/TreeLongPathPacking.hpp\"\n// https://28q.github.io/eezCPLibrary/daily/tree/TreeLongPathPacking.hpp.html\n\
    \n#include <algorithm>\n#include <cstddef>\n#include <cstdint>\n#include <limits>\n\
    #include <optional>\n#include <span>\n#include <stdexcept>\n#include <utility>\n\
    #include <vector>\n\nnamespace eez::daily {\n\nclass TreeLongPathPacking {\npublic:\n\
    \    using Length = std::uint64_t;\n    struct Edge { int u, v; Length length;\
    \ };\n    struct Path { int u, v; Length length; };\n    struct Optimum { Length\
    \ minimum_length; std::vector<Path> paths; };\n\n    TreeLongPathPacking(int n,\
    \ std::span<const Edge> edges) {\n        if (n < 0) throw std::invalid_argument(\"\
    TreeLongPathPacking: negative vertex count\");\n        std::vector<std::vector<std::pair<int,\
    \ std::size_t>>> adj(n);\n        for (std::size_t i = 0; i < edges.size(); ++i)\
    \ {\n            const auto [u, v, w] = edges[i];\n            if (u < 0 || u\
    \ >= n || v < 0 || v >= n)\n                throw std::invalid_argument(\"TreeLongPathPacking:\
    \ invalid vertex\");\n            if (w > std::numeric_limits<Length>::max() -\
    \ total_)\n                throw std::overflow_error(\"TreeLongPathPacking: total\
    \ length overflow\");\n            total_ += w;\n            adj[u].emplace_back(v,\
    \ i);\n            adj[v].emplace_back(u, i);\n        }\n        parent_.assign(n,\
    \ -2);\n        weight_.resize(n);\n        std::vector<std::size_t> incoming(n,\
    \ edges.size());\n        for (int r = 0; r < n; ++r) if (parent_[r] == -2) {\n\
    \            parent_[r] = -1;\n            const auto start = order_.size();\n\
    \            order_.push_back(r);\n            for (auto j = start; j < order_.size();\
    \ ++j) {\n                const int v = order_[j];\n                for (const\
    \ auto& [u, i] : adj[v]) {\n                    if (i == incoming[v]) continue;\n\
    \                    if (parent_[u] != -2)\n                        throw std::invalid_argument(\"\
    TreeLongPathPacking: input is not a forest\");\n                    parent_[u]\
    \ = v;\n                    incoming[u] = i;\n                    weight_[u] =\
    \ edges[i].length;\n                    order_.push_back(u);\n               \
    \ }\n            }\n        }\n        edge_count_ = static_cast<int>(edges.size());\n\
    \    }\n\n    int count(Length minimum_length) const { return solve(minimum_length,\
    \ nullptr); }\n\n    std::vector<Path> pack(Length minimum_length) const {\n \
    \       std::vector<Path> paths;\n        solve(minimum_length, &paths);\n   \
    \     return paths;\n    }\n\n    // Require a positive number of nonempty paths.\n\
    \    std::optional<Optimum> maximize_minimum(int k) const {\n        if (k <=\
    \ 0) throw std::invalid_argument(\"TreeLongPathPacking: nonpositive path count\"\
    );\n        if (k > edge_count_) return std::nullopt;\n        Length low = 0,\
    \ high = total_ / static_cast<Length>(k);\n        while (low < high) {\n    \
    \        const auto width = high - low;\n            const auto mid = low + width\
    \ / 2 + width % 2;\n            if (count(mid) >= k) low = mid;\n            else\
    \ high = mid - 1;\n        }\n        auto paths = pack(low);\n        paths.resize(static_cast<std::size_t>(k));\n\
    \        return Optimum{low, std::move(paths)};\n    }\n\nprivate:\n    struct\
    \ Stub { Length length; int end; };\n    Length total_ = 0;\n    int edge_count_\
    \ = 0;\n    std::vector<int> parent_, order_;\n    std::vector<Length> weight_;\n\
    \n    int solve(Length threshold, std::vector<Path>* paths) const {\n        const\
    \ auto n = parent_.size();\n        std::vector<std::vector<Stub>> waiting(n);\n\
    \        int count = 0;\n        const auto emit = [&](int u, int v, Length w)\
    \ {\n            ++count;\n            if (paths) paths->push_back({u, v, w});\n\
    \        };\n        for (auto it = order_.rbegin(); it != order_.rend(); ++it)\
    \ {\n            const int v = *it, p = parent_[v];\n            auto& stubs =\
    \ waiting[v];\n            std::sort(stubs.begin(), stubs.end(), [](Stub a, Stub\
    \ b) { return a.length < b.length; });\n            const int size = static_cast<int>(stubs.size());\n\
    \            const auto pair = [&](int skip, bool record) {\n                int\
    \ l = 0, r = size - 1, pairs = 0;\n                while (l < r) {\n         \
    \           if (l == skip) { ++l; continue; }\n                    if (r == skip)\
    \ { --r; continue; }\n                    if (stubs[l].length + stubs[r].length\
    \ < threshold) ++l;\n                    else {\n                        if (record)\
    \ emit(stubs[l].end, stubs[r].end, stubs[l].length + stubs[r].length);\n     \
    \                   ++l; --r; ++pairs;\n                    }\n              \
    \  }\n                return pairs;\n            };\n            int skip = -1;\n\
    \            if (p >= 0 && size > 0) {\n                const int pairs = pair(-1,\
    \ false);\n                // If index i can be spared, so can every smaller index:\n\
    \                // replace the smaller used length by the larger freed length.\n\
    \                int lo = -1, hi = size;\n                while (hi - lo > 1)\
    \ {\n                    const int mid = lo + (hi - lo) / 2;\n               \
    \     if (pair(mid, false) == pairs) lo = mid;\n                    else hi =\
    \ mid;\n                }\n                skip = lo;\n            }\n       \
    \     pair(skip, true);\n            if (p >= 0) {\n                Stub residual\
    \ = skip < 0 ? Stub{0, v} : stubs[skip];\n                residual.length += weight_[v];\n\
    \                if (residual.length >= threshold) emit(residual.end, p, residual.length);\n\
    \                else waiting[p].push_back(residual);\n            }\n       \
    \ }\n        return count;\n    }\n};\n\n} // namespace eez::daily\n"
  code: "#pragma once  // eez CP Library: https://github.com/28q/eezCPLibrary/blob/main/daily/tree/TreeLongPathPacking.hpp\n\
    // https://28q.github.io/eezCPLibrary/daily/tree/TreeLongPathPacking.hpp.html\n\
    \n#include <algorithm>\n#include <cstddef>\n#include <cstdint>\n#include <limits>\n\
    #include <optional>\n#include <span>\n#include <stdexcept>\n#include <utility>\n\
    #include <vector>\n\nnamespace eez::daily {\n\nclass TreeLongPathPacking {\npublic:\n\
    \    using Length = std::uint64_t;\n    struct Edge { int u, v; Length length;\
    \ };\n    struct Path { int u, v; Length length; };\n    struct Optimum { Length\
    \ minimum_length; std::vector<Path> paths; };\n\n    TreeLongPathPacking(int n,\
    \ std::span<const Edge> edges) {\n        if (n < 0) throw std::invalid_argument(\"\
    TreeLongPathPacking: negative vertex count\");\n        std::vector<std::vector<std::pair<int,\
    \ std::size_t>>> adj(n);\n        for (std::size_t i = 0; i < edges.size(); ++i)\
    \ {\n            const auto [u, v, w] = edges[i];\n            if (u < 0 || u\
    \ >= n || v < 0 || v >= n)\n                throw std::invalid_argument(\"TreeLongPathPacking:\
    \ invalid vertex\");\n            if (w > std::numeric_limits<Length>::max() -\
    \ total_)\n                throw std::overflow_error(\"TreeLongPathPacking: total\
    \ length overflow\");\n            total_ += w;\n            adj[u].emplace_back(v,\
    \ i);\n            adj[v].emplace_back(u, i);\n        }\n        parent_.assign(n,\
    \ -2);\n        weight_.resize(n);\n        std::vector<std::size_t> incoming(n,\
    \ edges.size());\n        for (int r = 0; r < n; ++r) if (parent_[r] == -2) {\n\
    \            parent_[r] = -1;\n            const auto start = order_.size();\n\
    \            order_.push_back(r);\n            for (auto j = start; j < order_.size();\
    \ ++j) {\n                const int v = order_[j];\n                for (const\
    \ auto& [u, i] : adj[v]) {\n                    if (i == incoming[v]) continue;\n\
    \                    if (parent_[u] != -2)\n                        throw std::invalid_argument(\"\
    TreeLongPathPacking: input is not a forest\");\n                    parent_[u]\
    \ = v;\n                    incoming[u] = i;\n                    weight_[u] =\
    \ edges[i].length;\n                    order_.push_back(u);\n               \
    \ }\n            }\n        }\n        edge_count_ = static_cast<int>(edges.size());\n\
    \    }\n\n    int count(Length minimum_length) const { return solve(minimum_length,\
    \ nullptr); }\n\n    std::vector<Path> pack(Length minimum_length) const {\n \
    \       std::vector<Path> paths;\n        solve(minimum_length, &paths);\n   \
    \     return paths;\n    }\n\n    // Require a positive number of nonempty paths.\n\
    \    std::optional<Optimum> maximize_minimum(int k) const {\n        if (k <=\
    \ 0) throw std::invalid_argument(\"TreeLongPathPacking: nonpositive path count\"\
    );\n        if (k > edge_count_) return std::nullopt;\n        Length low = 0,\
    \ high = total_ / static_cast<Length>(k);\n        while (low < high) {\n    \
    \        const auto width = high - low;\n            const auto mid = low + width\
    \ / 2 + width % 2;\n            if (count(mid) >= k) low = mid;\n            else\
    \ high = mid - 1;\n        }\n        auto paths = pack(low);\n        paths.resize(static_cast<std::size_t>(k));\n\
    \        return Optimum{low, std::move(paths)};\n    }\n\nprivate:\n    struct\
    \ Stub { Length length; int end; };\n    Length total_ = 0;\n    int edge_count_\
    \ = 0;\n    std::vector<int> parent_, order_;\n    std::vector<Length> weight_;\n\
    \n    int solve(Length threshold, std::vector<Path>* paths) const {\n        const\
    \ auto n = parent_.size();\n        std::vector<std::vector<Stub>> waiting(n);\n\
    \        int count = 0;\n        const auto emit = [&](int u, int v, Length w)\
    \ {\n            ++count;\n            if (paths) paths->push_back({u, v, w});\n\
    \        };\n        for (auto it = order_.rbegin(); it != order_.rend(); ++it)\
    \ {\n            const int v = *it, p = parent_[v];\n            auto& stubs =\
    \ waiting[v];\n            std::sort(stubs.begin(), stubs.end(), [](Stub a, Stub\
    \ b) { return a.length < b.length; });\n            const int size = static_cast<int>(stubs.size());\n\
    \            const auto pair = [&](int skip, bool record) {\n                int\
    \ l = 0, r = size - 1, pairs = 0;\n                while (l < r) {\n         \
    \           if (l == skip) { ++l; continue; }\n                    if (r == skip)\
    \ { --r; continue; }\n                    if (stubs[l].length + stubs[r].length\
    \ < threshold) ++l;\n                    else {\n                        if (record)\
    \ emit(stubs[l].end, stubs[r].end, stubs[l].length + stubs[r].length);\n     \
    \                   ++l; --r; ++pairs;\n                    }\n              \
    \  }\n                return pairs;\n            };\n            int skip = -1;\n\
    \            if (p >= 0 && size > 0) {\n                const int pairs = pair(-1,\
    \ false);\n                // If index i can be spared, so can every smaller index:\n\
    \                // replace the smaller used length by the larger freed length.\n\
    \                int lo = -1, hi = size;\n                while (hi - lo > 1)\
    \ {\n                    const int mid = lo + (hi - lo) / 2;\n               \
    \     if (pair(mid, false) == pairs) lo = mid;\n                    else hi =\
    \ mid;\n                }\n                skip = lo;\n            }\n       \
    \     pair(skip, true);\n            if (p >= 0) {\n                Stub residual\
    \ = skip < 0 ? Stub{0, v} : stubs[skip];\n                residual.length += weight_[v];\n\
    \                if (residual.length >= threshold) emit(residual.end, p, residual.length);\n\
    \                else waiting[p].push_back(residual);\n            }\n       \
    \ }\n        return count;\n    }\n};\n\n} // namespace eez::daily\n"
  dependsOn: []
  isVerificationFile: false
  path: daily/tree/TreeLongPathPacking.hpp
  requiredBy:
  - tests/daily_tree_long_path_packing.cpp
  timestamp: '2026-12-21 16:47:17+09:00'
  verificationStatus: LIBRARY_NO_TESTS
  verifiedWith: []
documentation_of: daily/tree/TreeLongPathPacking.hpp
layout: document
title: "\u9577\u3055\u4E0B\u9650\u4ED8\u304D\u306E\u8FBA\u7D20\u306A\u6728\u30D1\u30B9\
  \u8A70\u3081\u8FBC\u307F (TreeLongPathPacking)"
---

非負の辺長を持つ森と下限 $L$ が与えられる。長さが $L$ 以上の空でない単純パスを、同じ辺を二度使わずに選べる最大本数を求める。頂点は共有してよい。

## 問題例

木の辺素なパスを $K$ 本選び、最短パスの長さを最大化する。

## API
- `TreeLongPathPacking(n, edges)`: `Edge{u, v, length}` の列で構築する。自己ループ、多重辺、閉路、範囲外端点は例外。
- `count(L)`: 最大本数。`pack(L)`: 最大本数の `Path{u, v, length}`。端点が一意なパスを指定する。
- `maximize_minimum(k)`: 正の `k` に対し、最大の最短長とちょうど `k` 本のパスを返す。不可能なら `nullopt`。

辺長と全辺長の合計は `uint64_t` に収まること。合計が超過すると例外。`L=0` でも空パスを数えない。
## 計算量

構築 $O(N)$、`count` / `pack` は $O(N\log N)$、`maximize_minimum` は $O(N\log N\log(2+S/k))$（$S$ は辺長合計）。作業領域は $O(N)$。頂点数 $1$ 以下では定数時間。
部分木の外に伸びるパスは親辺を使う高々 1 本だけ。外向きパスを取り除いて部分木内の完成本数が増えるなら、全体の本数は減らない。よって完成本数を先に最大化してよい。

親辺を足して下限に届く端は単独で完成させる。残りの短い端は、最小の端を最大の端と合わせて届けば組にし、届かなければ最小の端を捨てる。最大の組数を減らさず残せる端の添字は整列順で先頭から連続するので、二分探索で最長の端を残せる。 C++20、AVX2 不要です。

各部分木で完成本数を最大化し、同じ本数なら最長の未使用端を親に残す。未使用端を長さ順に並べ、両端からの貪欲で組にする。

```cpp
#include "daily/tree/TreeLongPathPacking.hpp"
#include <cassert>

int main() {
    using namespace eez::daily;
    using T = TreeLongPathPacking;
    const std::vector<T::Edge> edges{ {0, 1, 3}, {0, 2, 4}, {0, 3, 5} };
    const T index(4, edges);
    assert(index.count(5) == 2);
    const auto ans = index.maximize_minimum(2);
    assert(ans && ans->minimum_length == 5 && ans->paths.size() == 2);
}
```
