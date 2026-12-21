---
data:
  _extendedDependsOn: []
  _extendedRequiredBy:
  - icon: ':warning:'
    path: tests/daily_interval_majority_mo.cpp
    title: tests/daily_interval_majority_mo.cpp
  _extendedVerifiedWith: []
  _isVerificationFailed: false
  _pathExtension: hpp
  _verificationStatusIcon: ':warning:'
  attributes:
    links:
    - https://28q.github.io/eezCPLibrary/daily/data-structure/RangeMajorityIndex.hpp.html
    - https://github.com/28q/eezCPLibrary/blob/main/daily/data-structure/RangeMajorityIndex.hpp
  bundledCode: "#line 2 \"daily/data-structure/RangeMajorityIndex.hpp\"\n// https://28q.github.io/eezCPLibrary/daily/data-structure/RangeMajorityIndex.hpp.html\n\
    #include <algorithm>\n#include <cassert>\n#include <cstddef>\n#include <optional>\n\
    #include <stdexcept>\n#include <vector>\n\nnamespace eez::daily {\n\ntemplate<class\
    \ T>\nclass RangeMajorityIndex {\n    struct Vote { std::size_t id = 0, weight\
    \ = 0; };\n    std::vector<T> values_;\n    std::vector<Vote> tree_;\n    std::vector<std::vector<std::size_t>>\
    \ positions_;\n    std::size_t n_;\n\n    static Vote combine(Vote a, Vote b)\
    \ {\n        if (a.id == b.id) return {a.id, a.weight + b.weight};\n        if\
    \ (a.weight >= b.weight) return {a.id, a.weight - b.weight};\n        return {b.id,\
    \ b.weight - a.weight};\n    }\n\n    std::size_t id(const T& x) const {\n   \
    \     return std::lower_bound(values_.begin(), values_.end(), x) - values_.begin();\n\
    \    }\n    std::size_t frequency(std::size_t l, std::size_t r, std::size_t i)\
    \ const {\n        const auto& p = positions_[i];\n        return std::lower_bound(p.begin(),\
    \ p.end(), r) - std::lower_bound(p.begin(), p.end(), l);\n    }\n\npublic:\n \
    \   explicit RangeMajorityIndex(const std::vector<T>& a) : values_(a), n_(a.size())\
    \ {\n        if (n_ > tree_.max_size() / 2) throw std::length_error(\"range majority\
    \ table too large\");\n        std::sort(values_.begin(), values_.end());\n  \
    \      values_.erase(std::unique(values_.begin(), values_.end(),\n           \
    \                       [](const T& x, const T& y) { return !(x < y) && !(y <\
    \ x); }),\n                      values_.end());\n        tree_.resize(2*n_);\n\
    \        positions_.resize(values_.size());\n        for (std::size_t i = 0; i\
    \ < n_; ++i) {\n            const auto p = id(a[i]);\n            positions_[p].push_back(i);\n\
    \            tree_[n_ + i] = {p, 1};\n        }\n        for (auto i = n_; i >\
    \ 1;) {\n            --i;\n            tree_[i] = combine(tree_[2*i], tree_[2*i\
    \ + 1]);\n        }\n    }\n\n    std::size_t size() const { return n_; }\n  \
    \  std::size_t count(std::size_t l, std::size_t r, const T& x) const {\n     \
    \   assert(l <= r && r <= n_);\n        const auto p = id(x);\n        return\
    \ p == values_.size() || x < values_[p] ? 0 : frequency(l, r, p);\n    }\n\n \
    \   std::optional<T> majority(std::size_t l, std::size_t r) const {\n        assert(l\
    \ <= r && r <= n_);\n        Vote a, b;\n        for (auto x = l + n_, y = r +\
    \ n_; x < y; x /= 2, y /= 2) {\n            if (x % 2) a = combine(a, tree_[x++]);\n\
    \            if (y % 2) b = combine(tree_[--y], b);\n        }\n        const\
    \ auto p = combine(a, b);\n        if (p.weight && frequency(l, r, p.id) > (r\
    \ - l)/2) return values_[p.id];\n        return std::nullopt;\n    }\n};\n\n}\
    \ // namespace eez::daily\n"
  code: "#pragma once  // eez CP Library: https://github.com/28q/eezCPLibrary/blob/main/daily/data-structure/RangeMajorityIndex.hpp\n\
    // https://28q.github.io/eezCPLibrary/daily/data-structure/RangeMajorityIndex.hpp.html\n\
    #include <algorithm>\n#include <cassert>\n#include <cstddef>\n#include <optional>\n\
    #include <stdexcept>\n#include <vector>\n\nnamespace eez::daily {\n\ntemplate<class\
    \ T>\nclass RangeMajorityIndex {\n    struct Vote { std::size_t id = 0, weight\
    \ = 0; };\n    std::vector<T> values_;\n    std::vector<Vote> tree_;\n    std::vector<std::vector<std::size_t>>\
    \ positions_;\n    std::size_t n_;\n\n    static Vote combine(Vote a, Vote b)\
    \ {\n        if (a.id == b.id) return {a.id, a.weight + b.weight};\n        if\
    \ (a.weight >= b.weight) return {a.id, a.weight - b.weight};\n        return {b.id,\
    \ b.weight - a.weight};\n    }\n\n    std::size_t id(const T& x) const {\n   \
    \     return std::lower_bound(values_.begin(), values_.end(), x) - values_.begin();\n\
    \    }\n    std::size_t frequency(std::size_t l, std::size_t r, std::size_t i)\
    \ const {\n        const auto& p = positions_[i];\n        return std::lower_bound(p.begin(),\
    \ p.end(), r) - std::lower_bound(p.begin(), p.end(), l);\n    }\n\npublic:\n \
    \   explicit RangeMajorityIndex(const std::vector<T>& a) : values_(a), n_(a.size())\
    \ {\n        if (n_ > tree_.max_size() / 2) throw std::length_error(\"range majority\
    \ table too large\");\n        std::sort(values_.begin(), values_.end());\n  \
    \      values_.erase(std::unique(values_.begin(), values_.end(),\n           \
    \                       [](const T& x, const T& y) { return !(x < y) && !(y <\
    \ x); }),\n                      values_.end());\n        tree_.resize(2*n_);\n\
    \        positions_.resize(values_.size());\n        for (std::size_t i = 0; i\
    \ < n_; ++i) {\n            const auto p = id(a[i]);\n            positions_[p].push_back(i);\n\
    \            tree_[n_ + i] = {p, 1};\n        }\n        for (auto i = n_; i >\
    \ 1;) {\n            --i;\n            tree_[i] = combine(tree_[2*i], tree_[2*i\
    \ + 1]);\n        }\n    }\n\n    std::size_t size() const { return n_; }\n  \
    \  std::size_t count(std::size_t l, std::size_t r, const T& x) const {\n     \
    \   assert(l <= r && r <= n_);\n        const auto p = id(x);\n        return\
    \ p == values_.size() || x < values_[p] ? 0 : frequency(l, r, p);\n    }\n\n \
    \   std::optional<T> majority(std::size_t l, std::size_t r) const {\n        assert(l\
    \ <= r && r <= n_);\n        Vote a, b;\n        for (auto x = l + n_, y = r +\
    \ n_; x < y; x /= 2, y /= 2) {\n            if (x % 2) a = combine(a, tree_[x++]);\n\
    \            if (y % 2) b = combine(tree_[--y], b);\n        }\n        const\
    \ auto p = combine(a, b);\n        if (p.weight && frequency(l, r, p.id) > (r\
    \ - l)/2) return values_[p.id];\n        return std::nullopt;\n    }\n};\n\n}\
    \ // namespace eez::daily\n"
  dependsOn: []
  isVerificationFile: false
  path: daily/data-structure/RangeMajorityIndex.hpp
  requiredBy:
  - tests/daily_interval_majority_mo.cpp
  timestamp: '2026-12-21 16:47:17+09:00'
  verificationStatus: LIBRARY_NO_TESTS
  verifiedWith: []
documentation_of: daily/data-structure/RangeMajorityIndex.hpp
layout: document
title: "\u9759\u7684\u533A\u9593\u306E\u904E\u534A\u6570\u8981\u7D20"
---

更新のない列と区間 $[l,r)$ が与えられる。
出現回数が $(r-l)/2$ を厳密に超える値を求める。そのような値がなければ、ないことを返します。

## API

- `RangeMajorityIndex(a)`：`vector<T>` から構築。値の同一性は `<` による順序上の同値。
- `majority(l,r)`：過半数の値を返す。要素が存在しない、半数ちょうど、または空区間なら `nullopt`。
- `count(l,r,x)`：指定した値と順序上同値な要素の出現回数。未登録の値や空区間なら $0$。
  `size()` は全体の長さ。

添字は $0\le l\le r\le N$ が前提。範囲外を assert で検査し、過半数なしを表す nullopt とは区別する。対消去で候補を一つに絞り、位置リストから回数を確認する。
比較 `<` は狭義弱順序であることが必要です。比較で同値な表現が複数あれば、その同値類の代表を返します。
代表は入力列全体から選ばれるため、照会区間にある要素と表現まで一致するとは限りません。

## 計算量

構築 $O(N\log N)$、照会 $O(\log(N+1))$、領域 $O(N)$。$N\le1$ の場合は定数時間。
