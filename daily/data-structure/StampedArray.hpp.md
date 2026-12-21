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
    - https://28q.github.io/eezCPLibrary/daily/data-structure/StampedArray.hpp.html
    - https://github.com/28q/eezCPLibrary/blob/main/daily/data-structure/StampedArray.hpp
  bundledCode: "#line 2 \"daily/data-structure/StampedArray.hpp\"\n// https://28q.github.io/eezCPLibrary/daily/data-structure/StampedArray.hpp.html\n\
    #include <cassert>\n#include <cstddef>\n#include <span>\n#include <utility>\n\
    #include <vector>\n\nnamespace eez::daily {\n\ntemplate<class T>\nclass StampedArray\
    \ {\n    T initial_;\n    std::vector<T> values_;\n    std::vector<std::size_t>\
    \ index_, order_;\n    std::size_t used_ = 0;\n\npublic:\n    explicit StampedArray(std::size_t\
    \ n, T value = T{})\n        : initial_(std::move(value)), values_(n, initial_),\
    \ index_(n), order_(n) {}\n\n    std::size_t size() const { return values_.size();\
    \ }\n    bool touched(std::size_t i) const {\n        assert(i < size());\n  \
    \      const auto p = index_[i];\n        return p < used_ && order_[p] == i;\n\
    \    }\n    T get(std::size_t i) const { return touched(i) ? values_[i] : initial_;\
    \ }\n\n    void set(std::size_t i, T value) {\n        assert(i < size());\n \
    \       values_[i] = std::move(value);\n        if (!touched(i)) {\n         \
    \   index_[i] = used_;\n            order_[used_++] = i;\n        }\n    }\n\n\
    \    std::span<const std::size_t> touched_indices() const { return {order_.data(),\
    \ used_}; }\n    void reset() { used_ = 0; }\n    void reset(T value) {\n    \
    \    initial_ = std::move(value);\n        reset();\n    }\n};\n} // namespace\
    \ eez::daily\n"
  code: "#pragma once  // eez CP Library: https://github.com/28q/eezCPLibrary/blob/main/daily/data-structure/StampedArray.hpp\n\
    // https://28q.github.io/eezCPLibrary/daily/data-structure/StampedArray.hpp.html\n\
    #include <cassert>\n#include <cstddef>\n#include <span>\n#include <utility>\n\
    #include <vector>\n\nnamespace eez::daily {\n\ntemplate<class T>\nclass StampedArray\
    \ {\n    T initial_;\n    std::vector<T> values_;\n    std::vector<std::size_t>\
    \ index_, order_;\n    std::size_t used_ = 0;\n\npublic:\n    explicit StampedArray(std::size_t\
    \ n, T value = T{})\n        : initial_(std::move(value)), values_(n, initial_),\
    \ index_(n), order_(n) {}\n\n    std::size_t size() const { return values_.size();\
    \ }\n    bool touched(std::size_t i) const {\n        assert(i < size());\n  \
    \      const auto p = index_[i];\n        return p < used_ && order_[p] == i;\n\
    \    }\n    T get(std::size_t i) const { return touched(i) ? values_[i] : initial_;\
    \ }\n\n    void set(std::size_t i, T value) {\n        assert(i < size());\n \
    \       values_[i] = std::move(value);\n        if (!touched(i)) {\n         \
    \   index_[i] = used_;\n            order_[used_++] = i;\n        }\n    }\n\n\
    \    std::span<const std::size_t> touched_indices() const { return {order_.data(),\
    \ used_}; }\n    void reset() { used_ = 0; }\n    void reset(T value) {\n    \
    \    initial_ = std::move(value);\n        reset();\n    }\n};\n} // namespace\
    \ eez::daily\n"
  dependsOn: []
  isVerificationFile: false
  path: daily/data-structure/StampedArray.hpp
  requiredBy:
  - tests/daily_rollback_queues_and_rank.cpp
  timestamp: '2026-12-21 16:47:17+09:00'
  verificationStatus: LIBRARY_NO_TESTS
  verifiedWith: []
documentation_of: daily/data-structure/StampedArray.hpp
layout: document
title: "\u4E00\u62EC\u30EA\u30BB\u30C3\u30C8\u4ED8\u304D\u914D\u5217"
---

固定長の配列に対する点代入・点取得と、すべての位置を初期値に戻す操作が与えられる。
一括リセットのたびに全要素を書き換えず、現在の値を取得する。

## API

- `StampedArray<T>(n, value)`：長さ $N$ の配列を共通の初期値で構築。値省略時は `T{}`。
- `set(i,x)`、`get(i)`：点を上書き、現在値をコピーして取得する。添字は $[0,N)$ が前提で、範囲外を例外にする API ではない。
- `reset()`、`reset(value)`：全てを現在の初期値または新たな初期値に戻す。
- `touched(i)`、`touched_indices()`：最後のリセット以降に代入されたか、代入された添字の列。列は最初に代入された順で、同じ添字を再代入しても追加しない。初期値と同じ値を代入した位置も含む。

添字列は内部バッファのビューで、履歴のコピーではない。更新やリセット後まで保存するならコピーする。
リセットは印だけを消し、古い要素を個別に破棄しない。要素が持つ資源が必要なら上書きや配列の破棄まで残る。
構築・領域 $O(N)$。点操作・リセットは型の代入やコピーを $O(1)$ として各 $O(1)$。添字ビューの取得は $O(1)$、全件走査は、最後のリセット後に代入した異なる位置の数を $K$ として $O(K)$。
