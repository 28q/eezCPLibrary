---
data:
  _extendedDependsOn: []
  _extendedRequiredBy:
  - icon: ':warning:'
    path: tests/daily_sparse_persistent_statistics.cpp
    title: tests/daily_sparse_persistent_statistics.cpp
  _extendedVerifiedWith: []
  _isVerificationFailed: false
  _pathExtension: hpp
  _verificationStatusIcon: ':warning:'
  attributes:
    links:
    - https://28q.github.io/eezCPLibrary/daily/data-structure/HeavyHitters.hpp.html
    - https://github.com/28q/eezCPLibrary/blob/main/daily/data-structure/HeavyHitters.hpp
  bundledCode: "#line 2 \"daily/data-structure/HeavyHitters.hpp\"\n// https://28q.github.io/eezCPLibrary/daily/data-structure/HeavyHitters.hpp.html\n\
    #include <algorithm>\n#include <cstddef>\n#include <cstdint>\n#include <functional>\n\
    #include <limits>\n#include <map>\n#include <stdexcept>\n#include <utility>\n\
    #include <vector>\n\nnamespace eez::daily {\n\n// Weighted Misra\u2013Gries sketch\
    \ with deterministic additive error bounds.\ntemplate<class Key, class Less =\
    \ std::less<Key>>\nclass HeavyHitters {\n    using U = std::uint64_t;\n    std::size_t\
    \ k_;\n    std::map<Key, U, Less> counters_;\n    U mass_ = 0, error_ = 0;\n\n\
    \    void insert(const Key& key, U weight) {\n        if (!weight) return;\n \
    \       auto hit = counters_.find(key);\n        if (hit != counters_.end()) {\
    \ hit->second += weight; return; }\n        if (counters_.size() == k_) {\n  \
    \          U cut = weight;\n            for (const auto& [_, v] : counters_) cut\
    \ = std::min(cut, v);\n            for (auto i = counters_.begin(); i != counters_.end();)\
    \ {\n                i->second -= cut;\n                if (!i->second) i = counters_.erase(i);\n\
    \                else ++i;\n            }\n            error_ += cut;\n      \
    \      weight -= cut;\n        }\n        if (weight) counters_.emplace(key, weight);\n\
    \    }\n    void check_mass(U b) const {\n        if (b > std::numeric_limits<U>::max()\
    \ - mass_) throw std::overflow_error(\"HeavyHitters total weight\");\n    }\n\n\
    public:\n    struct Bounds { U lower, upper; };\n    explicit HeavyHitters(std::size_t\
    \ counters, Less less = {})\n        : k_(counters), counters_(std::move(less))\
    \ {\n        if (!k_) throw std::invalid_argument(\"HeavyHitters needs a counter\"\
    );\n    }\n    std::size_t capacity() const { return k_; }\n    U total_weight()\
    \ const { return mass_; }\n    U additive_error_bound() const { return error_;\
    \ }\n    void add(const Key& key, U weight = 1) {\n        check_mass(weight);\n\
    \        insert(key, weight);\n        mass_ += weight;\n    }\n    Bounds bounds(const\
    \ Key& key) const {\n        auto p = counters_.find(key);\n        U lo = p ==\
    \ counters_.end() ? 0 : p->second;\n        return {lo, lo + std::min(error_,\
    \ mass_ - lo)};\n    }\n    std::vector<std::pair<Key, U>> candidates() const\
    \ {\n        return std::vector<std::pair<Key, U>>(counters_.begin(), counters_.end());\n\
    \    }\n    // Sketches must use the same capacity and comparison equivalence.\n\
    \    void merge(const HeavyHitters& b) {\n        if (k_ != b.k_) throw std::invalid_argument(\"\
    HeavyHitters capacity mismatch\");\n        check_mass(b.mass_);\n        if (this\
    \ == &b) {\n            auto copy = b;\n            merge(copy);\n           \
    \ return;\n        }\n        error_ += b.error_;\n        for (const auto& [x,\
    \ v] : b.counters_) insert(x, v);\n        mass_ += b.mass_;\n    }\n};\n\n} //\
    \ namespace eez::daily\n"
  code: "#pragma once  // eez CP Library: https://github.com/28q/eezCPLibrary/blob/main/daily/data-structure/HeavyHitters.hpp\n\
    // https://28q.github.io/eezCPLibrary/daily/data-structure/HeavyHitters.hpp.html\n\
    #include <algorithm>\n#include <cstddef>\n#include <cstdint>\n#include <functional>\n\
    #include <limits>\n#include <map>\n#include <stdexcept>\n#include <utility>\n\
    #include <vector>\n\nnamespace eez::daily {\n\n// Weighted Misra\u2013Gries sketch\
    \ with deterministic additive error bounds.\ntemplate<class Key, class Less =\
    \ std::less<Key>>\nclass HeavyHitters {\n    using U = std::uint64_t;\n    std::size_t\
    \ k_;\n    std::map<Key, U, Less> counters_;\n    U mass_ = 0, error_ = 0;\n\n\
    \    void insert(const Key& key, U weight) {\n        if (!weight) return;\n \
    \       auto hit = counters_.find(key);\n        if (hit != counters_.end()) {\
    \ hit->second += weight; return; }\n        if (counters_.size() == k_) {\n  \
    \          U cut = weight;\n            for (const auto& [_, v] : counters_) cut\
    \ = std::min(cut, v);\n            for (auto i = counters_.begin(); i != counters_.end();)\
    \ {\n                i->second -= cut;\n                if (!i->second) i = counters_.erase(i);\n\
    \                else ++i;\n            }\n            error_ += cut;\n      \
    \      weight -= cut;\n        }\n        if (weight) counters_.emplace(key, weight);\n\
    \    }\n    void check_mass(U b) const {\n        if (b > std::numeric_limits<U>::max()\
    \ - mass_) throw std::overflow_error(\"HeavyHitters total weight\");\n    }\n\n\
    public:\n    struct Bounds { U lower, upper; };\n    explicit HeavyHitters(std::size_t\
    \ counters, Less less = {})\n        : k_(counters), counters_(std::move(less))\
    \ {\n        if (!k_) throw std::invalid_argument(\"HeavyHitters needs a counter\"\
    );\n    }\n    std::size_t capacity() const { return k_; }\n    U total_weight()\
    \ const { return mass_; }\n    U additive_error_bound() const { return error_;\
    \ }\n    void add(const Key& key, U weight = 1) {\n        check_mass(weight);\n\
    \        insert(key, weight);\n        mass_ += weight;\n    }\n    Bounds bounds(const\
    \ Key& key) const {\n        auto p = counters_.find(key);\n        U lo = p ==\
    \ counters_.end() ? 0 : p->second;\n        return {lo, lo + std::min(error_,\
    \ mass_ - lo)};\n    }\n    std::vector<std::pair<Key, U>> candidates() const\
    \ {\n        return std::vector<std::pair<Key, U>>(counters_.begin(), counters_.end());\n\
    \    }\n    // Sketches must use the same capacity and comparison equivalence.\n\
    \    void merge(const HeavyHitters& b) {\n        if (k_ != b.k_) throw std::invalid_argument(\"\
    HeavyHitters capacity mismatch\");\n        check_mass(b.mass_);\n        if (this\
    \ == &b) {\n            auto copy = b;\n            merge(copy);\n           \
    \ return;\n        }\n        error_ += b.error_;\n        for (const auto& [x,\
    \ v] : b.counters_) insert(x, v);\n        mass_ += b.mass_;\n    }\n};\n\n} //\
    \ namespace eez::daily\n"
  dependsOn: []
  isVerificationFile: false
  path: daily/data-structure/HeavyHitters.hpp
  requiredBy:
  - tests/daily_sparse_persistent_statistics.cpp
  timestamp: '2026-12-21 16:47:17+09:00'
  verificationStatus: LIBRARY_NO_TESTS
  verifiedWith: []
documentation_of: daily/data-structure/HeavyHitters.hpp
layout: document
title: "\u91CD\u307F\u4ED8\u304D\u983B\u51FA\u5019\u88DC\u3068\u983B\u5EA6\u306E\u4E0A\
  \u4E0B\u754C"
---

各キーに非負の重みを追加するストリームに対し、全重みの $1/(K+1)$ より多くを占めるキーの候補と、その重みの上下界を求める。

## API

- `HeavyHitters<Key>(K,less)`：$K\ge 1$ 個までカウンターを持つ空の要約。
- `add(key,w)`：キーに重み $w$ を追加（既定 $1$）。符号なし64ビットで合計を保持する。
- `bounds(key)`：真の重みを挟む `{lower,upper}`。未追跡のキーでも呼べます。この場合の下限は $0$。
  `candidates()` は追跡中のキーと下限を比較順に返します。
- `total_weight()` / `additive_error_bound()`：全重み $M$ / 各キーに共通する加法誤差上界。`capacity()` は $K$。
- `merge(other)`：同じ容量と比較上の同値関係を使う要約を加えます。
  要約元の要素が重複していれば重複分も足します。自己併合は同じ入力を二度加えた状態になります。

真の重みが $M/(K+1)$ を厳密に上回るキーは必ず候補に含まれる。
報告した候補が必ずその閾値を超えるわけではない。必要なら元の入力をもう一度読み、正確な頻度を数える。
全キーに対する誤差上界は $\lfloor M/(K+1)\rfloor$ 以下。重みの総和が `uint64_t` を超える場合は、追加・併合のどちらでも `std::overflow_error`。

## 計算量

追加は最悪 $O(K)$、照会 $O(\log K)$、候補列挙 $O(K)$、併合は最悪 $O(K^2)$。領域 $O(K)$。
