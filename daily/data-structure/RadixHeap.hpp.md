---
data:
  _extendedDependsOn: []
  _extendedRequiredBy:
  - icon: ':warning:'
    path: tests/daily_rollback_queues_and_rank.cpp
    title: tests/daily_rollback_queues_and_rank.cpp
  _extendedVerifiedWith: []
  _isVerificationFailed: false
  _pathExtension: hpp
  _verificationStatusIcon: ':warning:'
  attributes:
    links:
    - https://28q.github.io/eezCPLibrary/daily/data-structure/RadixHeap.hpp.html
    - https://github.com/28q/eezCPLibrary/blob/main/daily/data-structure/RadixHeap.hpp
  bundledCode: "#line 2 \"daily/data-structure/RadixHeap.hpp\"\n// https://28q.github.io/eezCPLibrary/daily/data-structure/RadixHeap.hpp.html\n\
    #include <array>\n#include <bit>\n#include <cassert>\n#include <concepts>\n#include\
    \ <cstddef>\n#include <limits>\n#include <type_traits>\n#include <utility>\n#include\
    \ <vector>\n\nnamespace eez::daily {\n\ntemplate<std::unsigned_integral Key, class\
    \ Value>\nrequires (!std::is_same_v<Key, bool> && std::is_same_v<Key, std::remove_cv_t<Key>>)\n\
    class RadixHeap {\n    using Entry = std::pair<Key, Value>;\n    static constexpr\
    \ auto bits = std::numeric_limits<Key>::digits;\n    std::array<std::vector<Entry>,\
    \ bits + 1> buckets_;\n    Key last_;\n    std::size_t size_ = 0;\n\n    std::size_t\
    \ bucket(Key k) const {\n        using Bits = std::make_unsigned_t<Key>;\n   \
    \     return std::bit_width(static_cast<Bits>(k ^ last_));\n    }\n\n    void\
    \ refill() {\n        if (!buckets_[0].empty()) return;\n        std::size_t i\
    \ = 1;\n        while (buckets_[i].empty()) ++i;\n        std::vector<Entry> src;\n\
    \        src.swap(buckets_[i]);\n        last_ = src.front().first;\n        for\
    \ (const auto& entry : src) if (entry.first < last_) last_ = entry.first;\n  \
    \      for (auto& entry : src) buckets_[bucket(entry.first)].push_back(std::move(entry));\n\
    \    }\n\npublic:\n    explicit RadixHeap(Key lower = 0) : last_(lower) {}\n \
    \   bool empty() const { return size_ == 0; }\n    std::size_t size() const {\
    \ return size_; }\n    Key lower_bound() const { return last_; }\n\n    void push(Key\
    \ k, Value value) {\n        assert(k >= last_);\n        buckets_[bucket(k)].emplace_back(k,\
    \ std::move(value));\n        ++size_;\n    }\n\n    Entry pop() {\n        assert(!empty());\n\
    \        refill();\n        auto& b = buckets_[0];\n        auto entry = std::move(b.back());\n\
    \        b.pop_back();\n        --size_;\n        return entry;\n    }\n};\n\n\
    } // namespace eez::daily\n"
  code: "#pragma once  // eez CP Library: https://github.com/28q/eezCPLibrary/blob/main/daily/data-structure/RadixHeap.hpp\n\
    // https://28q.github.io/eezCPLibrary/daily/data-structure/RadixHeap.hpp.html\n\
    #include <array>\n#include <bit>\n#include <cassert>\n#include <concepts>\n#include\
    \ <cstddef>\n#include <limits>\n#include <type_traits>\n#include <utility>\n#include\
    \ <vector>\n\nnamespace eez::daily {\n\ntemplate<std::unsigned_integral Key, class\
    \ Value>\nrequires (!std::is_same_v<Key, bool> && std::is_same_v<Key, std::remove_cv_t<Key>>)\n\
    class RadixHeap {\n    using Entry = std::pair<Key, Value>;\n    static constexpr\
    \ auto bits = std::numeric_limits<Key>::digits;\n    std::array<std::vector<Entry>,\
    \ bits + 1> buckets_;\n    Key last_;\n    std::size_t size_ = 0;\n\n    std::size_t\
    \ bucket(Key k) const {\n        using Bits = std::make_unsigned_t<Key>;\n   \
    \     return std::bit_width(static_cast<Bits>(k ^ last_));\n    }\n\n    void\
    \ refill() {\n        if (!buckets_[0].empty()) return;\n        std::size_t i\
    \ = 1;\n        while (buckets_[i].empty()) ++i;\n        std::vector<Entry> src;\n\
    \        src.swap(buckets_[i]);\n        last_ = src.front().first;\n        for\
    \ (const auto& entry : src) if (entry.first < last_) last_ = entry.first;\n  \
    \      for (auto& entry : src) buckets_[bucket(entry.first)].push_back(std::move(entry));\n\
    \    }\n\npublic:\n    explicit RadixHeap(Key lower = 0) : last_(lower) {}\n \
    \   bool empty() const { return size_ == 0; }\n    std::size_t size() const {\
    \ return size_; }\n    Key lower_bound() const { return last_; }\n\n    void push(Key\
    \ k, Value value) {\n        assert(k >= last_);\n        buckets_[bucket(k)].emplace_back(k,\
    \ std::move(value));\n        ++size_;\n    }\n\n    Entry pop() {\n        assert(!empty());\n\
    \        refill();\n        auto& b = buckets_[0];\n        auto entry = std::move(b.back());\n\
    \        b.pop_back();\n        --size_;\n        return entry;\n    }\n};\n\n\
    } // namespace eez::daily\n"
  dependsOn: []
  isVerificationFile: false
  path: daily/data-structure/RadixHeap.hpp
  requiredBy:
  - tests/daily_rollback_queues_and_rank.cpp
  timestamp: '2026-12-21 16:47:17+09:00'
  verificationStatus: LIBRARY_NO_TESTS
  verifiedWith: []
documentation_of: daily/data-structure/RadixHeap.hpp
layout: document
title: "\u5358\u8ABF\u6574\u6570\u30AD\u30FC\u306E\u512A\u5148\u5EA6\u4ED8\u304D\u30AD\
  \u30E5\u30FC\uFF08Radix Heap\uFF09"
---

非負整数キーと値の対に対して、最小のキーから順に取り出す。
挿入されるキーは最後に取り出したキー以上とします。

## API

- `RadixHeap<Key,Value>(lower)`：キーは cv 修飾なしの符号なし整数型（`bool` を除く）。まだ取り出していないときの下限は `lower`、省略時は $0$。
- `push(key,value)`：`key >= lower_bound()` を満たす対を挿入。
  挿入するキー同士が昇順である必要はありません。順序条件はデバッグ用の `assert` で、例外による検査ではありません。
- `pop()`：空でないとき、最小キーを持つ対を取り出します。空の状態は `assert` の対象で、例外による検査ではありません。同じキーの順序は保証しません。
- `lower_bound()`：最後に取り出したキー（または初期下限）。`size()`、`empty()` も使用できます。

非負重みの Dijkstra 法で、確定距離から次の暫定距離を作る場合などに使えます。

## 計算量

キーのビット数を $W$ として、挿入はならし $O(1)$。各要素は最大 $W$ 回だけバケット間を移るため、操作列全体で要素当たり $O(W)$。先頭バケットが非空なら `pop` は $O(1)$。空ならバケット探索と再配分を行い、単発では保持要素すべてに触れる場合があります。
保持要素数のピークを $P$ として、領域 $O(P+W)$。
