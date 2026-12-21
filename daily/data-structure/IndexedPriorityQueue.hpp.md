---
data:
  _extendedDependsOn: []
  _extendedRequiredBy:
  - icon: ':warning:'
    path: daily/graph/ProductShortestPath.hpp
    title: "\u72B6\u614B\u5236\u7D04\u4ED8\u304D\u6700\u77ED\u7D4C\u8DEF"
  - icon: ':warning:'
    path: tests/daily_graph_batch_and_dynamic.cpp
    title: tests/daily_graph_batch_and_dynamic.cpp
  - icon: ':warning:'
    path: tests/daily_rollback_queues_and_rank.cpp
    title: tests/daily_rollback_queues_and_rank.cpp
  _extendedVerifiedWith: []
  _isVerificationFailed: false
  _pathExtension: hpp
  _verificationStatusIcon: ':warning:'
  attributes:
    links:
    - https://28q.github.io/eezCPLibrary/daily/data-structure/IndexedPriorityQueue.hpp.html
    - https://github.com/28q/eezCPLibrary/blob/main/daily/data-structure/IndexedPriorityQueue.hpp
  bundledCode: "#line 2 \"daily/data-structure/IndexedPriorityQueue.hpp\"\n// https://28q.github.io/eezCPLibrary/daily/data-structure/IndexedPriorityQueue.hpp.html\n\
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
    \ namespace eez::daily\n"
  code: "#pragma once  // eez CP Library: https://github.com/28q/eezCPLibrary/blob/main/daily/data-structure/IndexedPriorityQueue.hpp\n\
    // https://28q.github.io/eezCPLibrary/daily/data-structure/IndexedPriorityQueue.hpp.html\n\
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
    \ namespace eez::daily\n"
  dependsOn: []
  isVerificationFile: false
  path: daily/data-structure/IndexedPriorityQueue.hpp
  requiredBy:
  - tests/daily_graph_batch_and_dynamic.cpp
  - tests/daily_rollback_queues_and_rank.cpp
  - daily/graph/ProductShortestPath.hpp
  timestamp: '2026-12-21 16:47:17+09:00'
  verificationStatus: LIBRARY_NO_TESTS
  verifiedWith: []
documentation_of: daily/data-structure/IndexedPriorityQueue.hpp
layout: document
title: "\u6DFB\u5B57\u4ED8\u304D\u512A\u5148\u5EA6\u4ED8\u304D\u30AD\u30E5\u30FC"
---

項目を一意な添字で識別し、追加、優先度の変更、個別の削除が与えられる。
現在優先度が最も高い項目の添字と値を求める。

## API

- `IndexedPriorityQueue<T, Compare>(n, comp)`：有効な添字は $[0,N)$。比較省略時は最小値優先。
- `set(id,key)`：未登録なら追加、登録済みなら更新。優先度の増減の両方に対応します。
- `get(id)`：`const std::optional<T>&` を返し、未登録なら値なし。返る参照はスナップショットではなく、同じ ID の `set`・`erase` を反映します。`contains(id)` は登録有無。
  `erase(id)` は削除し、未登録なら `false`。
- `top_id()`：空でないときの先頭添字。値を参照するには `get(top_id())`。
  `pop()` は先頭を取り除いて `{id,key}` を返します。同順位なら小さい添字を優先します。
- `size()`、`empty()`：登録件数と空判定。

比較関数は狭義弱順序で `const` から呼び出せること。範囲外の添字は `std::out_of_range`。空のキューでの `top_id()`・`pop()` は `assert` の対象で、例外による検査ではありません。

## 計算量

構築・領域は添字の上限 $N$ に対して $O(N)$。
登録数を $M$ として、追加・変更・削除・取り出しは $O(\log M)$（更新前後で大きい方の $M$ を取り、$M\le1$ では定数時間）。その他は $O(1)$。
既存キーの古いコピーはヒープに残りません。
