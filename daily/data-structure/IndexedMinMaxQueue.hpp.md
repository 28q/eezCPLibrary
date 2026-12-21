---
data:
  _extendedDependsOn: []
  _extendedRequiredBy:
  - icon: ':warning:'
    path: tests/daily_indexed_min_max_queue.cpp
    title: tests/daily_indexed_min_max_queue.cpp
  _extendedVerifiedWith: []
  _isVerificationFailed: false
  _pathExtension: hpp
  _verificationStatusIcon: ':warning:'
  attributes:
    links:
    - https://28q.github.io/eezCPLibrary/daily/data-structure/IndexedMinMaxQueue.hpp.html
    - https://github.com/28q/eezCPLibrary/blob/main/daily/data-structure/IndexedMinMaxQueue.hpp
  bundledCode: "#line 2 \"daily/data-structure/IndexedMinMaxQueue.hpp\"\n// https://28q.github.io/eezCPLibrary/daily/data-structure/IndexedMinMaxQueue.hpp.html\n\
    #include <array>\n#include <cstddef>\n#include <functional>\n#include <optional>\n\
    #include <utility>\n#include <vector>\n\nnamespace eez::daily {\n\ntemplate<class\
    \ Key,class Less = std::less<>>\nclass IndexedMinMaxQueue {\npublic:\n    using\
    \ Id = std::size_t;\n\nprivate:\n    static constexpr Id missing_ = Id(-1);\n\
    \    struct Heap {\n        std::vector<Id> ids,pos;\n    };\n    std::vector<std::optional<Key>>\
    \ keys_;\n    [[no_unique_address]] Less less_;\n    std::array<Heap,2> heaps_;\n\
    \n    bool earlier(Id a,Id b,int side) const {\n        const auto& x = *keys_[a];\n\
    \        const auto& y = *keys_[b];\n        if (less_(x,y)) return side == 0;\n\
    \        if (less_(y,x)) return side == 1;\n        return a < b;\n    }\n   \
    \ static void swap_at(Heap& h,std::size_t a,std::size_t b) {\n        std::swap(h.ids[a],h.ids[b]);\n\
    \        h.pos[h.ids[a]] = a;\n        h.pos[h.ids[b]] = b;\n    }\n    void sink(Heap&\
    \ h,std::size_t i,int side) {\n        while (i < h.ids.size()/2) {\n        \
    \    auto c = 2*i+1;\n            if (c+1 < h.ids.size() && earlier(h.ids[c+1],h.ids[c],side))\
    \ ++c;\n            if (!earlier(h.ids[c],h.ids[i],side)) break;\n           \
    \ swap_at(h,c,i);\n            i = c;\n        }\n    }\n    void fix(Heap& h,std::size_t\
    \ i,int side) {\n        if (i != 0 && earlier(h.ids[i],h.ids[(i-1)/2],side))\
    \ {\n            do {\n                const auto p = (i-1)/2;\n             \
    \   swap_at(h,i,p);\n                i = p;\n            } while (i != 0 && earlier(h.ids[i],h.ids[(i-1)/2],side));\n\
    \        } else sink(h,i,side);\n    }\n    void initialize(bool build) {\n  \
    \      for (int side = 0; side < 2; ++side) {\n            auto& h = heaps_[side];\n\
    \            h.ids.reserve(keys_.size());\n            h.pos.resize(keys_.size(),missing_);\n\
    \            if (!build) continue;\n            for (Id id = 0; id < keys_.size();\
    \ ++id) if (keys_[id]) {\n                h.pos[id] = h.ids.size();\n        \
    \        h.ids.push_back(id);\n            }\n            for (auto i = h.ids.size()/2;\
    \ i != 0;) sink(h,--i,side);\n        }\n    }\n    void unlink(Id id) {\n   \
    \     for (int side = 0; side < 2; ++side) {\n            auto& h = heaps_[side];\n\
    \            const auto i = h.pos[id];\n            swap_at(h,i,h.ids.size()-1);\n\
    \            h.ids.pop_back();\n            h.pos[id] = missing_;\n          \
    \  if (i < h.ids.size()) fix(h,i,side);\n        }\n    }\n    std::optional<std::pair<Id,Key>>\
    \ pop(int side) {\n        if (empty()) return std::nullopt;\n        const auto\
    \ id = heaps_[side].ids.front();\n        unlink(id);\n        std::optional<std::pair<Id,Key>>\
    \ result(std::in_place,id,std::move(*keys_[id]));\n        keys_[id].reset();\n\
    \        return result;\n    }\n\npublic:\n    explicit IndexedMinMaxQueue(std::size_t\
    \ capacity,Less less = {})\n        : keys_(capacity),less_(std::move(less)) {\
    \ initialize(false); }\n    explicit IndexedMinMaxQueue(std::vector<std::optional<Key>>\
    \ items,Less less = {})\n        : keys_(std::move(items)),less_(std::move(less))\
    \ { initialize(true); }\n\n    std::size_t capacity() const { return keys_.size();\
    \ }\n    std::size_t size() const { return heaps_[0].ids.size(); }\n    bool empty()\
    \ const { return size() == 0; }\n    const std::optional<Key>& get(Id id) const\
    \ { return keys_.at(id); }\n    bool contains(Id id) const { return get(id).has_value();\
    \ }\n\n    void set(Id id,Key key) {\n        auto& old = keys_.at(id);\n    \
    \    const bool present = old.has_value();\n        old = std::move(key);\n  \
    \      for (int side = 0; side < 2; ++side) {\n            auto& h = heaps_[side];\n\
    \            if (!present) {\n                h.pos[id] = h.ids.size();\n    \
    \            h.ids.push_back(id);\n            }\n            fix(h,h.pos[id],side);\n\
    \        }\n    }\n    bool erase(Id id) {\n        if (!contains(id)) return\
    \ false;\n        unlink(id);\n        keys_[id].reset();\n        return true;\n\
    \    }\n    std::optional<Key> extract(Id id) {\n        if (!contains(id)) return\
    \ std::nullopt;\n        unlink(id);\n        auto key = std::move(keys_[id]);\n\
    \        keys_[id].reset();\n        return key;\n    }\n    std::optional<Id>\
    \ min_id() const {\n        if (empty()) return std::nullopt;\n        return\
    \ heaps_[0].ids.front();\n    }\n    std::optional<Id> max_id() const {\n    \
    \    if (empty()) return std::nullopt;\n        return heaps_[1].ids.front();\n\
    \    }\n    std::optional<std::pair<Id,Key>> pop_min() { return pop(0); }\n  \
    \  std::optional<std::pair<Id,Key>> pop_max() { return pop(1); }\n};\n\n}  //\
    \ namespace eez::daily\n"
  code: "#pragma once  // eez CP Library: https://github.com/28q/eezCPLibrary/blob/main/daily/data-structure/IndexedMinMaxQueue.hpp\n\
    // https://28q.github.io/eezCPLibrary/daily/data-structure/IndexedMinMaxQueue.hpp.html\n\
    #include <array>\n#include <cstddef>\n#include <functional>\n#include <optional>\n\
    #include <utility>\n#include <vector>\n\nnamespace eez::daily {\n\ntemplate<class\
    \ Key,class Less = std::less<>>\nclass IndexedMinMaxQueue {\npublic:\n    using\
    \ Id = std::size_t;\n\nprivate:\n    static constexpr Id missing_ = Id(-1);\n\
    \    struct Heap {\n        std::vector<Id> ids,pos;\n    };\n    std::vector<std::optional<Key>>\
    \ keys_;\n    [[no_unique_address]] Less less_;\n    std::array<Heap,2> heaps_;\n\
    \n    bool earlier(Id a,Id b,int side) const {\n        const auto& x = *keys_[a];\n\
    \        const auto& y = *keys_[b];\n        if (less_(x,y)) return side == 0;\n\
    \        if (less_(y,x)) return side == 1;\n        return a < b;\n    }\n   \
    \ static void swap_at(Heap& h,std::size_t a,std::size_t b) {\n        std::swap(h.ids[a],h.ids[b]);\n\
    \        h.pos[h.ids[a]] = a;\n        h.pos[h.ids[b]] = b;\n    }\n    void sink(Heap&\
    \ h,std::size_t i,int side) {\n        while (i < h.ids.size()/2) {\n        \
    \    auto c = 2*i+1;\n            if (c+1 < h.ids.size() && earlier(h.ids[c+1],h.ids[c],side))\
    \ ++c;\n            if (!earlier(h.ids[c],h.ids[i],side)) break;\n           \
    \ swap_at(h,c,i);\n            i = c;\n        }\n    }\n    void fix(Heap& h,std::size_t\
    \ i,int side) {\n        if (i != 0 && earlier(h.ids[i],h.ids[(i-1)/2],side))\
    \ {\n            do {\n                const auto p = (i-1)/2;\n             \
    \   swap_at(h,i,p);\n                i = p;\n            } while (i != 0 && earlier(h.ids[i],h.ids[(i-1)/2],side));\n\
    \        } else sink(h,i,side);\n    }\n    void initialize(bool build) {\n  \
    \      for (int side = 0; side < 2; ++side) {\n            auto& h = heaps_[side];\n\
    \            h.ids.reserve(keys_.size());\n            h.pos.resize(keys_.size(),missing_);\n\
    \            if (!build) continue;\n            for (Id id = 0; id < keys_.size();\
    \ ++id) if (keys_[id]) {\n                h.pos[id] = h.ids.size();\n        \
    \        h.ids.push_back(id);\n            }\n            for (auto i = h.ids.size()/2;\
    \ i != 0;) sink(h,--i,side);\n        }\n    }\n    void unlink(Id id) {\n   \
    \     for (int side = 0; side < 2; ++side) {\n            auto& h = heaps_[side];\n\
    \            const auto i = h.pos[id];\n            swap_at(h,i,h.ids.size()-1);\n\
    \            h.ids.pop_back();\n            h.pos[id] = missing_;\n          \
    \  if (i < h.ids.size()) fix(h,i,side);\n        }\n    }\n    std::optional<std::pair<Id,Key>>\
    \ pop(int side) {\n        if (empty()) return std::nullopt;\n        const auto\
    \ id = heaps_[side].ids.front();\n        unlink(id);\n        std::optional<std::pair<Id,Key>>\
    \ result(std::in_place,id,std::move(*keys_[id]));\n        keys_[id].reset();\n\
    \        return result;\n    }\n\npublic:\n    explicit IndexedMinMaxQueue(std::size_t\
    \ capacity,Less less = {})\n        : keys_(capacity),less_(std::move(less)) {\
    \ initialize(false); }\n    explicit IndexedMinMaxQueue(std::vector<std::optional<Key>>\
    \ items,Less less = {})\n        : keys_(std::move(items)),less_(std::move(less))\
    \ { initialize(true); }\n\n    std::size_t capacity() const { return keys_.size();\
    \ }\n    std::size_t size() const { return heaps_[0].ids.size(); }\n    bool empty()\
    \ const { return size() == 0; }\n    const std::optional<Key>& get(Id id) const\
    \ { return keys_.at(id); }\n    bool contains(Id id) const { return get(id).has_value();\
    \ }\n\n    void set(Id id,Key key) {\n        auto& old = keys_.at(id);\n    \
    \    const bool present = old.has_value();\n        old = std::move(key);\n  \
    \      for (int side = 0; side < 2; ++side) {\n            auto& h = heaps_[side];\n\
    \            if (!present) {\n                h.pos[id] = h.ids.size();\n    \
    \            h.ids.push_back(id);\n            }\n            fix(h,h.pos[id],side);\n\
    \        }\n    }\n    bool erase(Id id) {\n        if (!contains(id)) return\
    \ false;\n        unlink(id);\n        keys_[id].reset();\n        return true;\n\
    \    }\n    std::optional<Key> extract(Id id) {\n        if (!contains(id)) return\
    \ std::nullopt;\n        unlink(id);\n        auto key = std::move(keys_[id]);\n\
    \        keys_[id].reset();\n        return key;\n    }\n    std::optional<Id>\
    \ min_id() const {\n        if (empty()) return std::nullopt;\n        return\
    \ heaps_[0].ids.front();\n    }\n    std::optional<Id> max_id() const {\n    \
    \    if (empty()) return std::nullopt;\n        return heaps_[1].ids.front();\n\
    \    }\n    std::optional<std::pair<Id,Key>> pop_min() { return pop(0); }\n  \
    \  std::optional<std::pair<Id,Key>> pop_max() { return pop(1); }\n};\n\n}  //\
    \ namespace eez::daily\n"
  dependsOn: []
  isVerificationFile: false
  path: daily/data-structure/IndexedMinMaxQueue.hpp
  requiredBy:
  - tests/daily_indexed_min_max_queue.cpp
  timestamp: '2026-12-21 16:47:17+09:00'
  verificationStatus: LIBRARY_NO_TESTS
  verifiedWith: []
documentation_of: daily/data-structure/IndexedMinMaxQueue.hpp
layout: document
title: "ID \u3067\u66F4\u65B0\u3067\u304D\u308B\u4E21\u7AEF\u512A\u5148\u5EA6\u30AD\
  \u30E5\u30FC"
---

空き枠を含む $N$ 個の ID と、各 ID のキーの登録・置換・削除が与えられる。
登録中のキーの最小側と最大側を照会し、どちらからでも取り出す。

キーが同値の場合は、最小側・最大側ともに ID の小さいものを選ぶ。

## API

- `IndexedMinMaxQueue<Key>(n,less)`： $0$ 以上 $N$ 未満の空き ID を作る。
- `IndexedMinMaxQueue<Key>(items,less)`： `vector<optional<Key>>` の添字を ID とし、値のある枠を初期状態に入れる。
- `set(id,key)`：空き ID を登録するか、既存 ID のキーを置換する。
- `erase(id)`：指定 ID を削除する。空き ID なら `false`。
- `extract(id)`：指定 ID のキーを取り出して削除する。空き ID なら `nullopt`。
- `min_id()`、`max_id()`：各端の ID。空なら `nullopt`。
- `pop_min()`、`pop_max()`：各端を選び、 `{id,key}` を取り出す。空なら `nullopt`。
- `size()`、`empty()`、`capacity()`、`contains(id)`、`get(id)`：登録数、空判定、枠数、登録判定、内部の `const std::optional<Key>&`。空き ID でも `get(id)` は空の `optional` を参照する。

削除した ID は再利用可能。ID 指定の操作で $[0,N)$ の外を渡すと `std::out_of_range`。
`less` の既定値は `std::less<>`。狭義弱順序で、比較やキーのムーブは例外を投げないものとする。
キーはコピー不要で、ムーブのみの型も扱える。

## 計算量

容量 $N$ に対して、初期化・領域は $O(N)$。
位置の照会および両端の参照は $O(1)$。登録・更新・削除・取り出しは $O(\log M)$（$M\le1$ では定数時間）。$M$ は操作前後の登録件数の最大とし、キーの処理コストは定数とする。

一つのキーテーブルを二つの二分ヒープから参照し、各ヒープで ID の位置を逆引きする。
キーの保存は一度だけ。両端が必要だが ID での更新は不要なら `MinMaxHeap` でも足りる。

[Library Checker: Double-Ended Priority Queue](https://judge.yosupo.jp/problem/double_ended_priority_queue) は、
各挿入に ID を割り当てて両端を取り出す場合に対応する。
