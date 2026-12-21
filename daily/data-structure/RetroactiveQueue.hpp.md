---
data:
  _extendedDependsOn: []
  _extendedRequiredBy:
  - icon: ':warning:'
    path: tests/daily_retroactive_queue.cpp
    title: tests/daily_retroactive_queue.cpp
  _extendedVerifiedWith: []
  _isVerificationFailed: false
  _pathExtension: hpp
  _verificationStatusIcon: ':warning:'
  attributes:
    links:
    - https://28q.github.io/eezCPLibrary/daily/data-structure/RetroactiveQueue.hpp.html
    - https://github.com/28q/eezCPLibrary/blob/main/daily/data-structure/RetroactiveQueue.hpp
  bundledCode: "#line 2 \"daily/data-structure/RetroactiveQueue.hpp\"\n// https://28q.github.io/eezCPLibrary/daily/data-structure/RetroactiveQueue.hpp.html\n\
    #include <algorithm>\n#include <cstddef>\n#include <memory>\n#include <optional>\n\
    #include <stdexcept>\n#include <utility>\n#include <vector>\n\nnamespace eez::daily\
    \ {\n\ntemplate<class T>\nclass RetroactiveQueue {\npublic:\n    enum class Event\
    \ { empty, enqueue, dequeue };\n\nprivate:\n    struct Summary {\n        std::size_t\
    \ pushes = 0, pops = 0, need = 0;\n    };\n    std::size_t n_, base_ = 1;\n  \
    \  std::vector<std::optional<T>> values_;\n    std::vector<Summary> tree_;\n\n\
    \    static Summary join(Summary a, Summary b) {\n        // Apart from a's own\
    \ requirements, the queue after a must have b.need items.\n        const auto\
    \ want = a.pops + b.need;\n        return {a.pushes + b.pushes, a.pops + b.pops,\n\
    \                std::max(a.need, want > a.pushes ? want - a.pushes : 0)};\n \
    \   }\n    void edit(std::size_t i, Summary s) {\n        auto p = base_ + i;\n\
    \        tree_[p] = s;\n        while ((p /= 2) != 0) tree_[p] = join(tree_[2*p],\
    \ tree_[2*p+1]);\n    }\n    Summary prefix(std::size_t t) const {\n        if\
    \ (t > n_) throw std::out_of_range(\"queue prefix\");\n        Summary left, right;\n\
    \        for (auto l = base_, r = base_ + t; l < r; l /= 2, r /= 2) {\n      \
    \      if (l % 2 != 0) left = join(left, tree_[l++]);\n            if (r % 2 !=\
    \ 0) right = join(tree_[--r], right);\n        }\n        return join(left, right);\n\
    \    }\n    std::size_t select_event(std::size_t k, bool push) const {\n     \
    \   std::size_t p = 1;\n        while (p < base_) {\n            p *= 2;\n   \
    \         const auto left = push ? tree_[p].pushes : tree_[p].pops;\n        \
    \    if (k >= left) {\n                k -= left;\n                ++p;\n    \
    \        }\n        }\n        return p - base_;\n    }\n\npublic:\n    explicit\
    \ RetroactiveQueue(std::size_t slots) : n_(slots), values_(slots) {\n        while\
    \ (base_ < n_) {\n            if (base_ > tree_.max_size()/2) throw std::length_error(\"\
    queue slots\");\n            base_ *= 2;\n        }\n        if (base_ > tree_.max_size()/2)\
    \ throw std::length_error(\"queue slots\");\n        tree_.resize(2*base_);\n\
    \    }\n\n    std::size_t slots() const { return n_; }\n    Event event(std::size_t\
    \ i) const {\n        if (i >= n_) throw std::out_of_range(\"queue slot\");\n\
    \        const auto s = tree_[base_+i];\n        return s.pushes ? Event::enqueue\
    \ : s.pops ? Event::dequeue : Event::empty;\n    }\n    const T* pushed_value(std::size_t\
    \ i) const {\n        return event(i) == Event::enqueue ? std::addressof(*values_[i])\
    \ : nullptr;\n    }\n\n    template<class... Args>\n    bool emplace_enqueue(std::size_t\
    \ i, Args&&... args) {\n        if (event(i) != Event::empty) return false;\n\
    \        values_[i].emplace(std::forward<Args>(args)...);\n        edit(i, {1,\
    \ 0, 0});\n        return true;\n    }\n    bool insert_dequeue(std::size_t i)\
    \ {\n        if (event(i) != Event::empty) return false;\n        edit(i, {0,\
    \ 1, 1});\n        if (!tree_[1].need) return true;\n        edit(i, {});\n  \
    \      return false;\n    }\n    bool erase(std::size_t i) {\n        const auto\
    \ e = event(i);\n        if (e == Event::empty) return false;\n        edit(i,\
    \ {});\n        if (tree_[1].need) {\n            edit(i, {1, 0, 0});  // Removing\
    \ a dequeue can never increase need.\n            return false;\n        }\n \
    \       values_[i].reset();\n        return true;\n    }\n\n    std::optional<std::size_t>\
    \ matching_slot(std::size_t i) const {\n        const auto e = event(i);\n   \
    \     if (e == Event::empty) return std::nullopt;\n        const auto s = prefix(i);\n\
    \        if (e == Event::dequeue) return select_event(s.pops, true);\n       \
    \ if (s.pushes >= tree_[1].pops) return std::nullopt;\n        return select_event(s.pushes,\
    \ false);\n    }\n\n    std::size_t size(std::size_t t) const {\n        const\
    \ auto s = prefix(t);\n        return s.pushes - s.pops;\n    }\n    std::optional<std::size_t>\
    \ kth_slot(std::size_t t, std::size_t k) const {\n        const auto s = prefix(t);\n\
    \        if (k >= s.pushes - s.pops) return std::nullopt;\n        return select_event(s.pops\
    \ + k, true);\n    }\n    std::optional<std::size_t> front_slot(std::size_t t)\
    \ const { return kth_slot(t, 0); }\n    std::optional<std::size_t> back_slot(std::size_t\
    \ t) const {\n        const auto s = prefix(t);\n        if (s.pushes == s.pops)\
    \ return std::nullopt;\n        return select_event(s.pushes - 1, true);\n   \
    \ }\n};\n\n}  // namespace eez::daily\n"
  code: "#pragma once  // eez CP Library: https://github.com/28q/eezCPLibrary/blob/main/daily/data-structure/RetroactiveQueue.hpp\n\
    // https://28q.github.io/eezCPLibrary/daily/data-structure/RetroactiveQueue.hpp.html\n\
    #include <algorithm>\n#include <cstddef>\n#include <memory>\n#include <optional>\n\
    #include <stdexcept>\n#include <utility>\n#include <vector>\n\nnamespace eez::daily\
    \ {\n\ntemplate<class T>\nclass RetroactiveQueue {\npublic:\n    enum class Event\
    \ { empty, enqueue, dequeue };\n\nprivate:\n    struct Summary {\n        std::size_t\
    \ pushes = 0, pops = 0, need = 0;\n    };\n    std::size_t n_, base_ = 1;\n  \
    \  std::vector<std::optional<T>> values_;\n    std::vector<Summary> tree_;\n\n\
    \    static Summary join(Summary a, Summary b) {\n        // Apart from a's own\
    \ requirements, the queue after a must have b.need items.\n        const auto\
    \ want = a.pops + b.need;\n        return {a.pushes + b.pushes, a.pops + b.pops,\n\
    \                std::max(a.need, want > a.pushes ? want - a.pushes : 0)};\n \
    \   }\n    void edit(std::size_t i, Summary s) {\n        auto p = base_ + i;\n\
    \        tree_[p] = s;\n        while ((p /= 2) != 0) tree_[p] = join(tree_[2*p],\
    \ tree_[2*p+1]);\n    }\n    Summary prefix(std::size_t t) const {\n        if\
    \ (t > n_) throw std::out_of_range(\"queue prefix\");\n        Summary left, right;\n\
    \        for (auto l = base_, r = base_ + t; l < r; l /= 2, r /= 2) {\n      \
    \      if (l % 2 != 0) left = join(left, tree_[l++]);\n            if (r % 2 !=\
    \ 0) right = join(tree_[--r], right);\n        }\n        return join(left, right);\n\
    \    }\n    std::size_t select_event(std::size_t k, bool push) const {\n     \
    \   std::size_t p = 1;\n        while (p < base_) {\n            p *= 2;\n   \
    \         const auto left = push ? tree_[p].pushes : tree_[p].pops;\n        \
    \    if (k >= left) {\n                k -= left;\n                ++p;\n    \
    \        }\n        }\n        return p - base_;\n    }\n\npublic:\n    explicit\
    \ RetroactiveQueue(std::size_t slots) : n_(slots), values_(slots) {\n        while\
    \ (base_ < n_) {\n            if (base_ > tree_.max_size()/2) throw std::length_error(\"\
    queue slots\");\n            base_ *= 2;\n        }\n        if (base_ > tree_.max_size()/2)\
    \ throw std::length_error(\"queue slots\");\n        tree_.resize(2*base_);\n\
    \    }\n\n    std::size_t slots() const { return n_; }\n    Event event(std::size_t\
    \ i) const {\n        if (i >= n_) throw std::out_of_range(\"queue slot\");\n\
    \        const auto s = tree_[base_+i];\n        return s.pushes ? Event::enqueue\
    \ : s.pops ? Event::dequeue : Event::empty;\n    }\n    const T* pushed_value(std::size_t\
    \ i) const {\n        return event(i) == Event::enqueue ? std::addressof(*values_[i])\
    \ : nullptr;\n    }\n\n    template<class... Args>\n    bool emplace_enqueue(std::size_t\
    \ i, Args&&... args) {\n        if (event(i) != Event::empty) return false;\n\
    \        values_[i].emplace(std::forward<Args>(args)...);\n        edit(i, {1,\
    \ 0, 0});\n        return true;\n    }\n    bool insert_dequeue(std::size_t i)\
    \ {\n        if (event(i) != Event::empty) return false;\n        edit(i, {0,\
    \ 1, 1});\n        if (!tree_[1].need) return true;\n        edit(i, {});\n  \
    \      return false;\n    }\n    bool erase(std::size_t i) {\n        const auto\
    \ e = event(i);\n        if (e == Event::empty) return false;\n        edit(i,\
    \ {});\n        if (tree_[1].need) {\n            edit(i, {1, 0, 0});  // Removing\
    \ a dequeue can never increase need.\n            return false;\n        }\n \
    \       values_[i].reset();\n        return true;\n    }\n\n    std::optional<std::size_t>\
    \ matching_slot(std::size_t i) const {\n        const auto e = event(i);\n   \
    \     if (e == Event::empty) return std::nullopt;\n        const auto s = prefix(i);\n\
    \        if (e == Event::dequeue) return select_event(s.pops, true);\n       \
    \ if (s.pushes >= tree_[1].pops) return std::nullopt;\n        return select_event(s.pushes,\
    \ false);\n    }\n\n    std::size_t size(std::size_t t) const {\n        const\
    \ auto s = prefix(t);\n        return s.pushes - s.pops;\n    }\n    std::optional<std::size_t>\
    \ kth_slot(std::size_t t, std::size_t k) const {\n        const auto s = prefix(t);\n\
    \        if (k >= s.pushes - s.pops) return std::nullopt;\n        return select_event(s.pops\
    \ + k, true);\n    }\n    std::optional<std::size_t> front_slot(std::size_t t)\
    \ const { return kth_slot(t, 0); }\n    std::optional<std::size_t> back_slot(std::size_t\
    \ t) const {\n        const auto s = prefix(t);\n        if (s.pushes == s.pops)\
    \ return std::nullopt;\n        return select_event(s.pushes - 1, true);\n   \
    \ }\n};\n\n}  // namespace eez::daily\n"
  dependsOn: []
  isVerificationFile: false
  path: daily/data-structure/RetroactiveQueue.hpp
  requiredBy:
  - tests/daily_retroactive_queue.cpp
  timestamp: '2026-12-21 16:47:17+09:00'
  verificationStatus: LIBRARY_NO_TESTS
  verifiedWith: []
documentation_of: daily/data-structure/RetroactiveQueue.hpp
layout: document
title: "\u904E\u53BB\u306E\u64CD\u4F5C\u3092\u7DE8\u96C6\u3059\u308B\u30AD\u30E5\u30FC"
---

時系列に並んだ $N$ 個の操作枠が与えられる。
任意の枠への FIFO キューの追加・取り出し操作の登録と、登録済み操作の削除を処理する。

各編集後、指定時点の先頭・末尾・第 $k$ 要素や要素数を求める。
追加操作と、それによって入った要素を取り出す操作との対応も求められる。

## API

- `RetroactiveQueue<T>(n)`：時刻 $0$ から $N-1$ の空き枠を作る。
- `emplace_enqueue(i,args...)`：空き枠 $i$ に、引数から構築した値を末尾へ追加する操作を登録する。
- `insert_dequeue(i)`：空き枠 $i$ に、先頭を取り出す操作を登録する。
- `erase(i)`：枠 $i$ の操作を削除する。
- `size(t)`：枠 $[0,t)$ の操作を実行した直後の要素数。
- `front_slot(t)`、`back_slot(t)`、`kth_slot(t,k)`：同時点の先頭・末尾・前から $0$ 始まりの第 $k$ 要素を追加した枠。指定順位が要素数以上なら `nullopt`。先頭・末尾照会では、キューが空なら `nullopt`。
- `matching_slot(i)`：追加枠に対しては対応する取り出し枠を、取り出し枠に対しては対応する追加枠を返す。全履歴で取り出されていない追加や空き枠には `nullopt`。
- `event(i)`：操作の種類。 `pushed_value(i)`：追加値への読み取り専用ポインタ。追加以外では `nullptr`。同じ枠の削除で無効になる。
- `slots()`：操作枠数。

最初のキューは空。どの時点でも空のキューから取り出してはならない。
この条件を壊す編集、使用中の枠への登録、空き枠の削除は `false` を返し、履歴は変わらない。
照会の時刻 $t$ は $0$ から $N$。時刻や枠が範囲外なら `std::out_of_range`。
時刻は固定だが、使用する枠は後から任意の順に選べる。

## 計算量

構築・領域は $O(N)$。
編集、時点ごとの要素数・順位照会、対応操作の探索は $O(\log N)$（$N\le1$ では定数時間）。
枠数・操作の種類・値ポインタの取得は $O(1)$。値自体の構築・破棄は別。

## 仕組み

セグメント木は、各区間の追加数と取り出し数、および区間冒頭に必要な最少要素数を持つ。
根で必要数が $0$ なら、空のキューから全履歴を実行できる。
FIFO では $j$ 回目の取り出しが $j$ 回目の追加に対応する。
したがって、指定時点までに行われた取り出し数と照会順位の和を追加枠の順位に直せる。
