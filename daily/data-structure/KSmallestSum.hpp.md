---
data:
  _extendedDependsOn: []
  _extendedRequiredBy:
  - icon: ':warning:'
    path: tests/daily_range_queries_and_sets.cpp
    title: tests/daily_range_queries_and_sets.cpp
  _extendedVerifiedWith: []
  _isVerificationFailed: false
  _pathExtension: hpp
  _verificationStatusIcon: ':warning:'
  attributes:
    links:
    - https://28q.github.io/eezCPLibrary/daily/data-structure/KSmallestSum.hpp.html
    - https://github.com/28q/eezCPLibrary/blob/main/daily/data-structure/KSmallestSum.hpp
  bundledCode: "#line 2 \"daily/data-structure/KSmallestSum.hpp\"\n// https://28q.github.io/eezCPLibrary/daily/data-structure/KSmallestSum.hpp.html\n\
    #include <cstddef>\n#include <iterator>\n#include <set>\n\nnamespace eez::daily\
    \ {\n\ntemplate<class T, class Sum = T>\nclass KSmallestSum {\n    std::multiset<T>\
    \ lo_, hi_;\n    std::size_t k_;\n    Sum sum_{};\n\n    void balance() {\n  \
    \      while (lo_.size() > k_) {\n            auto it = std::prev(lo_.end());\n\
    \            sum_ -= Sum(*it);\n            hi_.insert(lo_.extract(it));\n   \
    \     }\n        while (lo_.size() < k_ && !hi_.empty()) {\n            auto it\
    \ = hi_.begin();\n            sum_ += Sum(*it);\n            lo_.insert(hi_.extract(it));\n\
    \        }\n    }\n\npublic:\n    explicit KSmallestSum(std::size_t k = 0) : k_(k)\
    \ {}\n    std::size_t size() const { return lo_.size() + hi_.size(); }\n    std::size_t\
    \ k() const { return k_; }\n    Sum sum() const { return sum_; }\n    void set_k(std::size_t\
    \ k) { k_ = k; balance(); }\n\n    void insert(const T& x) {\n        if (!lo_.empty()\
    \ && !(*std::prev(lo_.end()) < x)) {\n            lo_.insert(x);\n           \
    \ sum_ += Sum(x);\n        } else {\n            hi_.insert(x);\n        }\n \
    \       balance();\n    }\n\n    bool erase_one(const T& x) {\n        if (auto\
    \ it = lo_.find(x); it != lo_.end()) {\n            sum_ -= Sum(*it);\n      \
    \      lo_.erase(it);\n            balance();\n            return true;\n    \
    \    }\n        if (auto it = hi_.find(x); it != hi_.end()) {\n            hi_.erase(it);\n\
    \            return true;\n        }\n        return false;\n    }\n};\n\n} //\
    \ namespace eez::daily\n"
  code: "#pragma once  // eez CP Library: https://github.com/28q/eezCPLibrary/blob/main/daily/data-structure/KSmallestSum.hpp\n\
    // https://28q.github.io/eezCPLibrary/daily/data-structure/KSmallestSum.hpp.html\n\
    #include <cstddef>\n#include <iterator>\n#include <set>\n\nnamespace eez::daily\
    \ {\n\ntemplate<class T, class Sum = T>\nclass KSmallestSum {\n    std::multiset<T>\
    \ lo_, hi_;\n    std::size_t k_;\n    Sum sum_{};\n\n    void balance() {\n  \
    \      while (lo_.size() > k_) {\n            auto it = std::prev(lo_.end());\n\
    \            sum_ -= Sum(*it);\n            hi_.insert(lo_.extract(it));\n   \
    \     }\n        while (lo_.size() < k_ && !hi_.empty()) {\n            auto it\
    \ = hi_.begin();\n            sum_ += Sum(*it);\n            lo_.insert(hi_.extract(it));\n\
    \        }\n    }\n\npublic:\n    explicit KSmallestSum(std::size_t k = 0) : k_(k)\
    \ {}\n    std::size_t size() const { return lo_.size() + hi_.size(); }\n    std::size_t\
    \ k() const { return k_; }\n    Sum sum() const { return sum_; }\n    void set_k(std::size_t\
    \ k) { k_ = k; balance(); }\n\n    void insert(const T& x) {\n        if (!lo_.empty()\
    \ && !(*std::prev(lo_.end()) < x)) {\n            lo_.insert(x);\n           \
    \ sum_ += Sum(x);\n        } else {\n            hi_.insert(x);\n        }\n \
    \       balance();\n    }\n\n    bool erase_one(const T& x) {\n        if (auto\
    \ it = lo_.find(x); it != lo_.end()) {\n            sum_ -= Sum(*it);\n      \
    \      lo_.erase(it);\n            balance();\n            return true;\n    \
    \    }\n        if (auto it = hi_.find(x); it != hi_.end()) {\n            hi_.erase(it);\n\
    \            return true;\n        }\n        return false;\n    }\n};\n\n} //\
    \ namespace eez::daily\n"
  dependsOn: []
  isVerificationFile: false
  path: daily/data-structure/KSmallestSum.hpp
  requiredBy:
  - tests/daily_range_queries_and_sets.cpp
  timestamp: '2026-12-21 16:47:17+09:00'
  verificationStatus: LIBRARY_NO_TESTS
  verifiedWith: []
documentation_of: daily/data-structure/KSmallestSum.hpp
layout: document
title: "\u5C0F\u3055\u3044 k \u500B\u306E\u548C\uFF08\u52D5\u7684\u591A\u91CD\u96C6\
  \u5408\uFF09"
---

数値の挿入・削除と、非負整数 $k$ の変更に対して、現在の多重集合の小さい方から $\min(k,N)$ 個の和を求める。
$N$ は重複を含む要素数です。$k=0$ なら和は $0$、$k\ge N$ なら全要素の和です。

## API

- `KSmallestSum<T, Sum=T> s(k)`：空から開始。省略時は $k=0$。必要に応じてより広い累積型 `Sum` を指定。
- `insert(x)` / `erase_one(x)`：要素一つを挿入・削除。削除対象がなければ `false`。
- `set_k(k)`：和に含める個数の上限を変更。
- `sum()`：現在の和。`size()`：要素数。`k()`：設定値。

値の `<` は狭義弱順序とし、比較同値なら同じ `Sum` に変換されること。削除も比較同値で判定する。
`Sum{}` がゼロで、`+=`・`-=` と中間値を表せる型を使う。
挿入では要素を一度足してから余分な要素を引く場合があるため、更新前後の答えだけが型に収まっても十分ではない。固定幅整数の超過は検査しない。

## 計算量

挿入・削除 $$O(\log N)$$（$N\le1$ は定数時間）、和の取得 $$O(1)$$、領域 $$O(N)$$。
$k$ を $$k'$$ に変えるときは、$$D=|\min(k',N)-\min(k,N)|$$ として $O(D\log N)$（$D=0$ または $N\le1$ なら定数時間）。
