---
data:
  _extendedDependsOn: []
  _extendedRequiredBy:
  - icon: ':warning:'
    path: tests/daily_signed_sequence_dp.cpp
    title: tests/daily_signed_sequence_dp.cpp
  _extendedVerifiedWith: []
  _isVerificationFailed: false
  _pathExtension: hpp
  _verificationStatusIcon: ':warning:'
  attributes:
    links:
    - https://28q.github.io/eezCPLibrary/daily/dp/RollbackSubsetSum.hpp.html
    - https://github.com/28q/eezCPLibrary/blob/main/daily/dp/RollbackSubsetSum.hpp
  bundledCode: "#line 2 \"daily/dp/RollbackSubsetSum.hpp\"\n// https://28q.github.io/eezCPLibrary/daily/dp/RollbackSubsetSum.hpp.html\n\
    #include <cstddef>\n#include <cstdint>\n#include <stdexcept>\n#include <utility>\n\
    #include <vector>\n\nnamespace eez::daily {\n\nclass RollbackSubsetSum {\n   \
    \ using U = std::uint64_t;\n    std::size_t limit_;\n    std::vector<U> words_;\n\
    \    std::vector<std::pair<std::size_t,U>> changed_;\n    std::vector<std::size_t>\
    \ starts_;\npublic:\n    explicit RollbackSubsetSum(std::size_t limit) : limit_(limit),\
    \ words_(limit/64 + 1) {\n        words_[0] = 1;\n    }\n    bool contains(std::size_t\
    \ value) const noexcept {\n        return value <= limit_ && ((words_[value/64]\
    \ >> (value%64)) & U{1});\n    }\n    std::size_t snapshot() const noexcept {\
    \ return starts_.size(); }\n    void push(std::size_t value) {\n        starts_.push_back(changed_.size());\n\
    \        if (!value || value > limit_) return;\n        const auto offset = value/64,\
    \ shift = value%64;\n        const auto last_bit = limit_%64;\n        for (std::size_t\
    \ i = words_.size(); i-- > offset;) {\n            auto x = words_[i - offset]\
    \ << shift;\n            if (shift && i > offset) x |= words_[i - offset - 1]\
    \ >> (64 - shift);\n            if (i + 1 == words_.size() && last_bit != 63)\n\
    \                x &= (U{1} << (last_bit + 1)) - 1;\n            const auto next\
    \ = words_[i] | x;\n            if (next != words_[i]) {\n                changed_.emplace_back(i,\
    \ words_[i]);\n                words_[i] = next;\n            }\n        }\n \
    \   }\n    void rollback(std::size_t checkpoint) {\n        if (checkpoint > snapshot())\
    \ throw std::out_of_range(\"subset sum rollback\");\n        while (starts_.size()\
    \ > checkpoint) {\n            while (changed_.size() > starts_.back()) {\n  \
    \              const auto [i, value] = changed_.back();\n                words_[i]\
    \ = value;\n                changed_.pop_back();\n            }\n            starts_.pop_back();\n\
    \        }\n    }\n};\n\n} // namespace eez::daily\n"
  code: "#pragma once  // eez CP Library: https://github.com/28q/eezCPLibrary/blob/main/daily/dp/RollbackSubsetSum.hpp\n\
    // https://28q.github.io/eezCPLibrary/daily/dp/RollbackSubsetSum.hpp.html\n#include\
    \ <cstddef>\n#include <cstdint>\n#include <stdexcept>\n#include <utility>\n#include\
    \ <vector>\n\nnamespace eez::daily {\n\nclass RollbackSubsetSum {\n    using U\
    \ = std::uint64_t;\n    std::size_t limit_;\n    std::vector<U> words_;\n    std::vector<std::pair<std::size_t,U>>\
    \ changed_;\n    std::vector<std::size_t> starts_;\npublic:\n    explicit RollbackSubsetSum(std::size_t\
    \ limit) : limit_(limit), words_(limit/64 + 1) {\n        words_[0] = 1;\n   \
    \ }\n    bool contains(std::size_t value) const noexcept {\n        return value\
    \ <= limit_ && ((words_[value/64] >> (value%64)) & U{1});\n    }\n    std::size_t\
    \ snapshot() const noexcept { return starts_.size(); }\n    void push(std::size_t\
    \ value) {\n        starts_.push_back(changed_.size());\n        if (!value ||\
    \ value > limit_) return;\n        const auto offset = value/64, shift = value%64;\n\
    \        const auto last_bit = limit_%64;\n        for (std::size_t i = words_.size();\
    \ i-- > offset;) {\n            auto x = words_[i - offset] << shift;\n      \
    \      if (shift && i > offset) x |= words_[i - offset - 1] >> (64 - shift);\n\
    \            if (i + 1 == words_.size() && last_bit != 63)\n                x\
    \ &= (U{1} << (last_bit + 1)) - 1;\n            const auto next = words_[i] |\
    \ x;\n            if (next != words_[i]) {\n                changed_.emplace_back(i,\
    \ words_[i]);\n                words_[i] = next;\n            }\n        }\n \
    \   }\n    void rollback(std::size_t checkpoint) {\n        if (checkpoint > snapshot())\
    \ throw std::out_of_range(\"subset sum rollback\");\n        while (starts_.size()\
    \ > checkpoint) {\n            while (changed_.size() > starts_.back()) {\n  \
    \              const auto [i, value] = changed_.back();\n                words_[i]\
    \ = value;\n                changed_.pop_back();\n            }\n            starts_.pop_back();\n\
    \        }\n    }\n};\n\n} // namespace eez::daily\n"
  dependsOn: []
  isVerificationFile: false
  path: daily/dp/RollbackSubsetSum.hpp
  requiredBy:
  - tests/daily_signed_sequence_dp.cpp
  timestamp: '2026-12-21 16:47:17+09:00'
  verificationStatus: LIBRARY_NO_TESTS
  verifiedWith: []
documentation_of: daily/dp/RollbackSubsetSum.hpp
layout: document
title: "\u8FFD\u52A0\u3092\u5DFB\u304D\u623B\u305B\u308B\u90E8\u5206\u548C\u5230\u9054\
  \u5224\u5B9A"
---

非負整数を順次追加する。取り消しにも対応し、現在の多重集合の部分和で指定値を作れるか判定する。

## API

- `RollbackSubsetSum(W)`：和 $0$ から $W$ を管理する。初期状態では和 $0$ のみ可能。
- `push(x)`：値 $x$ を一個追加。`contains(s)`：部分和 $s$ の到達可否。
- `snapshot()`：現在の追加回数を返す。`rollback(t)`：先頭 $t$ 回の追加だけ残す。`t` が現在の追加回数より大きい場合は `std::out_of_range`。古い分岐の復元ではなく、現在の履歴を切り詰める操作。同じ数値のチェックポイントでも、別の分岐の状態は指さない。

## 制約と計算量

- 上限・追加値・照会値の型は `std::size_t`。値0や上限超えなど、到達範囲を変えない追加も履歴に数える。`contains(s)` は $s>W$ なら偽。
- $B=1+\lfloor W/64\rfloor$ とすると、追加 $O(B)$、照会 $O(1)$。巻き戻し時間は、取り消す追加数と、そこで記録されたワード変更回数の和に比例する。論理上の保持量はビット表の $B$ と現行履歴の追加数・変更回数の和。巻き戻しで内部ベクトルの確保容量までは縮めない。
- `OfflineLifetimes` と組み合わせれば、削除を含む時系列もオフライン処理できる。
