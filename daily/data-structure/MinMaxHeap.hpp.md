---
data:
  _extendedDependsOn: []
  _extendedRequiredBy:
  - icon: ':warning:'
    path: tests/daily_ordered_query_structures.cpp
    title: tests/daily_ordered_query_structures.cpp
  _extendedVerifiedWith:
  - icon: ':heavy_check_mark:'
    path: verify/verify-yosupo-ds/yosupo-daily-double_ended_priority_queue.test.cpp
    title: verify/verify-yosupo-ds/yosupo-daily-double_ended_priority_queue.test.cpp
  _isVerificationFailed: false
  _pathExtension: hpp
  _verificationStatusIcon: ':heavy_check_mark:'
  attributes:
    links:
    - https://28q.github.io/eezCPLibrary/daily/data-structure/MinMaxHeap.hpp.html
    - https://github.com/28q/eezCPLibrary/blob/main/daily/data-structure/MinMaxHeap.hpp
  bundledCode: "#line 2 \"daily/data-structure/MinMaxHeap.hpp\"\n// https://28q.github.io/eezCPLibrary/daily/data-structure/MinMaxHeap.hpp.html\n\
    #include <bit>\n#include <cstddef>\n#include <functional>\n#include <stdexcept>\n\
    #include <type_traits>\n#include <utility>\n#include <vector>\n\nnamespace eez::daily\
    \ {\n\ntemplate<class T, class Less = std::less<T>>\nclass MinMaxHeap {\n    using\
    \ S = std::size_t;\n    std::vector<T> a_;\n    [[no_unique_address]] Less less_;\n\
    \n    static S parent(S i) { return (i-1)/2; }\n    static bool min_level(S i)\
    \ { return (std::bit_width(i+1)%2) != 0; }\n    bool better(S i,S j,bool min)\
    \ const { return min ? less_(a_[i],a_[j]) : less_(a_[j],a_[i]); }\n    void exchange(S\
    \ i,S j) {\n        // vector<bool>'s proxy references are not necessarily lvalues.\n\
    \        using std::swap;\n        if constexpr (std::is_same_v<T,bool>) {\n \
    \           T v = a_[i]; a_[i] = a_[j]; a_[j] = v;\n        } else swap(a_[i],a_[j]);\n\
    \    }\n    void rise(S i,bool min) {\n        while (i >= 3) {\n            S\
    \ p = parent(parent(i));\n            if (!better(i,p,min)) break;\n         \
    \   exchange(i,p); i = p;\n        }\n    }\n    void sink(S i,bool min) {\n \
    \       const S n = a_.size();\n        while (i < n/2) {\n            S j = i*2+1;\n\
    \            auto visit = [&](S v){ if (v<n && better(v,j,min)) j=v; };\n    \
    \        for (S c=i*2+1; c<n && c<=i*2+2; ++c) {\n                visit(c);\n\
    \                if (c < n/2) { visit(c*2+1); visit(c*2+2); }\n            }\n\
    \            if (!better(j,i,min)) return;\n            bool grand = parent(j)\
    \ != i;\n            exchange(j,i);\n            if (!grand) return;\n       \
    \     S p = parent(j);\n            if (better(j,p,!min)) exchange(j,p);\n   \
    \         i = j;\n        }\n    }\n    S max_index() const {\n        if (a_.empty())\
    \ throw std::out_of_range(\"MinMaxHeap empty\");\n        if (a_.size() == 1)\
    \ return 0;\n        return a_.size() < 3 || !less_(a_[1],a_[2]) ? 1 : 2;\n  \
    \  }\n    T pop(S i) {\n        T out = std::move(a_[i]);\n        if (i == a_.size()-1)\
    \ { a_.pop_back(); return out; }\n        a_[i] = std::move(a_.back()); a_.pop_back();\
    \ sink(i,min_level(i));\n        return out;\n    }\n\npublic:\n    explicit MinMaxHeap(Less\
    \ less = {}) : less_(std::move(less)) {}\n    explicit MinMaxHeap(std::vector<T>\
    \ values, Less less = {})\n        : a_(std::move(values)), less_(std::move(less))\
    \ {\n        for (S i=a_.size()/2; i-- > 0;) sink(i,min_level(i));\n    }\n  \
    \  S size() const { return a_.size(); }\n    bool empty() const { return a_.empty();\
    \ }\n    typename std::vector<T>::const_reference min() const {\n        if (a_.empty())\
    \ throw std::out_of_range(\"MinMaxHeap empty\");\n        return a_.front();\n\
    \    }\n    typename std::vector<T>::const_reference max() const { return a_[max_index()];\
    \ }\n    void push(T value) {\n        S i = a_.size();\n        a_.push_back(std::move(value));\n\
    \        if (!i) return;\n        bool min = min_level(i);\n        S p = parent(i);\n\
    \        if (better(i,p,!min)) { exchange(i,p); i=p; min=!min; }\n        rise(i,min);\n\
    \    }\n    T pop_min() {\n        if (a_.empty()) throw std::out_of_range(\"\
    MinMaxHeap empty\");\n        return pop(0);\n    }\n    T pop_max() { return\
    \ pop(max_index()); }\n};\n\n} // namespace eez::daily\n"
  code: "#pragma once  // eez CP Library: https://github.com/28q/eezCPLibrary/blob/main/daily/data-structure/MinMaxHeap.hpp\n\
    // https://28q.github.io/eezCPLibrary/daily/data-structure/MinMaxHeap.hpp.html\n\
    #include <bit>\n#include <cstddef>\n#include <functional>\n#include <stdexcept>\n\
    #include <type_traits>\n#include <utility>\n#include <vector>\n\nnamespace eez::daily\
    \ {\n\ntemplate<class T, class Less = std::less<T>>\nclass MinMaxHeap {\n    using\
    \ S = std::size_t;\n    std::vector<T> a_;\n    [[no_unique_address]] Less less_;\n\
    \n    static S parent(S i) { return (i-1)/2; }\n    static bool min_level(S i)\
    \ { return (std::bit_width(i+1)%2) != 0; }\n    bool better(S i,S j,bool min)\
    \ const { return min ? less_(a_[i],a_[j]) : less_(a_[j],a_[i]); }\n    void exchange(S\
    \ i,S j) {\n        // vector<bool>'s proxy references are not necessarily lvalues.\n\
    \        using std::swap;\n        if constexpr (std::is_same_v<T,bool>) {\n \
    \           T v = a_[i]; a_[i] = a_[j]; a_[j] = v;\n        } else swap(a_[i],a_[j]);\n\
    \    }\n    void rise(S i,bool min) {\n        while (i >= 3) {\n            S\
    \ p = parent(parent(i));\n            if (!better(i,p,min)) break;\n         \
    \   exchange(i,p); i = p;\n        }\n    }\n    void sink(S i,bool min) {\n \
    \       const S n = a_.size();\n        while (i < n/2) {\n            S j = i*2+1;\n\
    \            auto visit = [&](S v){ if (v<n && better(v,j,min)) j=v; };\n    \
    \        for (S c=i*2+1; c<n && c<=i*2+2; ++c) {\n                visit(c);\n\
    \                if (c < n/2) { visit(c*2+1); visit(c*2+2); }\n            }\n\
    \            if (!better(j,i,min)) return;\n            bool grand = parent(j)\
    \ != i;\n            exchange(j,i);\n            if (!grand) return;\n       \
    \     S p = parent(j);\n            if (better(j,p,!min)) exchange(j,p);\n   \
    \         i = j;\n        }\n    }\n    S max_index() const {\n        if (a_.empty())\
    \ throw std::out_of_range(\"MinMaxHeap empty\");\n        if (a_.size() == 1)\
    \ return 0;\n        return a_.size() < 3 || !less_(a_[1],a_[2]) ? 1 : 2;\n  \
    \  }\n    T pop(S i) {\n        T out = std::move(a_[i]);\n        if (i == a_.size()-1)\
    \ { a_.pop_back(); return out; }\n        a_[i] = std::move(a_.back()); a_.pop_back();\
    \ sink(i,min_level(i));\n        return out;\n    }\n\npublic:\n    explicit MinMaxHeap(Less\
    \ less = {}) : less_(std::move(less)) {}\n    explicit MinMaxHeap(std::vector<T>\
    \ values, Less less = {})\n        : a_(std::move(values)), less_(std::move(less))\
    \ {\n        for (S i=a_.size()/2; i-- > 0;) sink(i,min_level(i));\n    }\n  \
    \  S size() const { return a_.size(); }\n    bool empty() const { return a_.empty();\
    \ }\n    typename std::vector<T>::const_reference min() const {\n        if (a_.empty())\
    \ throw std::out_of_range(\"MinMaxHeap empty\");\n        return a_.front();\n\
    \    }\n    typename std::vector<T>::const_reference max() const { return a_[max_index()];\
    \ }\n    void push(T value) {\n        S i = a_.size();\n        a_.push_back(std::move(value));\n\
    \        if (!i) return;\n        bool min = min_level(i);\n        S p = parent(i);\n\
    \        if (better(i,p,!min)) { exchange(i,p); i=p; min=!min; }\n        rise(i,min);\n\
    \    }\n    T pop_min() {\n        if (a_.empty()) throw std::out_of_range(\"\
    MinMaxHeap empty\");\n        return pop(0);\n    }\n    T pop_max() { return\
    \ pop(max_index()); }\n};\n\n} // namespace eez::daily\n"
  dependsOn: []
  isVerificationFile: false
  path: daily/data-structure/MinMaxHeap.hpp
  requiredBy:
  - tests/daily_ordered_query_structures.cpp
  timestamp: '2026-12-21 16:47:17+09:00'
  verificationStatus: LIBRARY_ALL_AC
  verifiedWith:
  - verify/verify-yosupo-ds/yosupo-daily-double_ended_priority_queue.test.cpp
documentation_of: daily/data-structure/MinMaxHeap.hpp
layout: document
title: "\u6700\u5C0F\u30FB\u6700\u5927\u3092\u53D6\u308A\u51FA\u305B\u308B\u4E21\u7AEF\
  \u512A\u5148\u5EA6\u4ED8\u304D\u30AD\u30E5\u30FC"
---

キーが追加される集合に対して、最小値または最大値を取得し、指定した側の要素を一つ取り除く。

## API

- `MinMaxHeap<T,Less>(less)`：空の構造。`MinMaxHeap(values,less)`：配列からまとめて構築。比較は狭義弱順序で、`const` で呼び出せることが必要です。
- `push(x)`：追加。`min()` / `max()`：比較順で最初・最後の値を参照で取得（`bool` では値）。
- `pop_min()` / `pop_max()`：最小・最大の要素を一つ取り除き、その値を返す。
- `size()`、`empty()`：現在の要素数と空判定。

重複を許す。空の状態で両端の取得・削除をすると `std::out_of_range`。
比較順で同値の要素を取り出す順番は不定。取得で得た参照は次の更新をまたいで保持しない。値を保持するときは参照ではなくコピーを取ります（`bool` の取得は値）。

## 計算量

配列からの構築 $O(N)$。取得 $O(1)$、挿入は償却 $O(\log N)$、削除は最悪 $O(\log N)$（操作前後の要素数の大きい方を $N$ とし、$N\le1$ は定数時間）。
過去の最大保持数 $P$ に対して、確保領域は $O(P)$。
