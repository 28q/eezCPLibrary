---
data:
  _extendedDependsOn:
  - icon: ':heavy_check_mark:'
    path: daily/data-structure/FenwickTree.hpp
    title: "Fenwick \u6728\uFF081 \u70B9\u30FB\u533A\u9593\u52A0\u7B97\u3068\u533A\
      \u9593\u548C\uFF09"
  _extendedRequiredBy:
  - icon: ':warning:'
    path: tests/daily_coverage_and_multisets.cpp
    title: tests/daily_coverage_and_multisets.cpp
  _extendedVerifiedWith: []
  _isVerificationFailed: false
  _pathExtension: hpp
  _verificationStatusIcon: ':warning:'
  attributes:
    links:
    - https://28q.github.io/eezCPLibrary/daily/data-structure/RankedMultiset.hpp.html
    - https://github.com/28q/eezCPLibrary/blob/main/daily/data-structure/RankedMultiset.hpp
  bundledCode: "#line 2 \"daily/data-structure/RankedMultiset.hpp\"\n// https://28q.github.io/eezCPLibrary/daily/data-structure/RankedMultiset.hpp.html\n\
    #line 2 \"daily/data-structure/FenwickTree.hpp\"\n// https://28q.github.io/eezCPLibrary/daily/data-structure/FenwickTree.hpp.html\n\
    #include <bit>\n#include <cstddef>\n#include <stdexcept>\n#include <utility>\n\
    #include <vector>\n\nnamespace eez::daily {\n\ntemplate<class T>\nclass FenwickTree\
    \ {\n    std::vector<T> tree_;\n    static std::size_t lowbit(std::size_t n) {\
    \ return n & (std::size_t(0) - n); }\n\npublic:\n    using size_type = std::size_t;\n\
    \    explicit FenwickTree(size_type n) : tree_(n, T{}) {}\n    explicit FenwickTree(std::vector<T>\
    \ values) : tree_(std::move(values)) {\n        for (size_type i = 1; i <= size();\
    \ ++i) {\n            const auto step = lowbit(i);\n            if (step <= size()\
    \ - i) tree_[i + step - 1] += tree_[i - 1];\n        }\n    }\n    size_type size()\
    \ const noexcept { return tree_.size(); }\n    void add(size_type i, const T&\
    \ value) {\n        if (i >= size()) throw std::out_of_range(\"Fenwick index\"\
    );\n        for (++i;;) {\n            tree_[i - 1] += value;\n            const\
    \ auto step = lowbit(i);\n            if (step > size() - i) break;\n        \
    \    i += step;\n        }\n    }\n    T prefix_sum(size_type r) const {\n   \
    \     if (r > size()) throw std::out_of_range(\"Fenwick prefix\");\n        T\
    \ result{};\n        for (; r; r -= lowbit(r)) result += tree_[r - 1];\n     \
    \   return result;\n    }\n    T sum(size_type l, size_type r) const {\n     \
    \   if (l > r) throw std::out_of_range(\"Fenwick range\");\n        return prefix_sum(r)\
    \ - prefix_sum(l);\n    }\n    T get(size_type i) const {\n        if (i >= size())\
    \ throw std::out_of_range(\"Fenwick index\");\n        return sum(i, i + 1);\n\
    \    }\n    void set(size_type i, const T& value) { add(i, value - get(i)); }\n\
    \n    // First i with prefix_sum(i+1) >= target; size() if none.\n    // Point\
    \ values must all be nonnegative and prefix sums must not overflow.\n    size_type\
    \ lower_bound(const T& target) const {\n        if (!(T{} < target)) return 0;\n\
    \        size_type i = 0;\n        T sum{};\n        for (auto step = std::bit_floor(size());\
    \ step; step >>= 1) {\n            if (step > size() - i) continue;\n        \
    \    T next = sum + tree_[i + step - 1];\n            if (next < target) {\n \
    \               i += step;\n                sum = std::move(next);\n         \
    \   }\n        }\n        return i;\n    }\n};\n\ntemplate<class T>\nclass RangeFenwickTree\
    \ {\n    static std::vector<T> differences(const std::vector<T>& a, bool weighted)\
    \ {\n        std::vector<T> d = a;\n        for (std::size_t i = a.size(); i >\
    \ 1; --i) d[i - 1] = a[i - 1] - a[i - 2];\n        if (weighted)\n           \
    \ for (std::size_t i = 0; i < d.size(); ++i) d[i] = d[i] * T(i);\n        return\
    \ d;\n    }\n    FenwickTree<T> diff_, weighted_;\n    void endpoint(std::size_t\
    \ i, const T& value) {\n        if (i == size()) return;\n        diff_.add(i,\
    \ value);\n        weighted_.add(i, value * T(i));\n    }\n\npublic:\n    using\
    \ size_type = std::size_t;\n    explicit RangeFenwickTree(size_type n) : diff_(n),\
    \ weighted_(n) {}\n    explicit RangeFenwickTree(const std::vector<T>& a)\n  \
    \      : diff_(differences(a, false)), weighted_(differences(a, true)) {}\n  \
    \  size_type size() const noexcept { return diff_.size(); }\n    void add(size_type\
    \ l, size_type r, const T& value) {\n        if (l > r || r > size()) throw std::out_of_range(\"\
    RangeFenwick range\");\n        if (l == r) return;\n        endpoint(l, value);\n\
    \        if (r != size()) endpoint(r, T{} - value);\n    }\n    T prefix_sum(size_type\
    \ r) const { return diff_.prefix_sum(r) * T(r) - weighted_.prefix_sum(r); }\n\
    \    T sum(size_type l, size_type r) const {\n        if (l > r) throw std::out_of_range(\"\
    RangeFenwick range\");\n        return prefix_sum(r) - prefix_sum(l);\n    }\n\
    \    T get(size_type i) const {\n        if (i >= size()) throw std::out_of_range(\"\
    RangeFenwick index\");\n        return sum(i, i + 1);\n    }\n};\n\n} // namespace\
    \ eez::daily\n#line 4 \"daily/data-structure/RankedMultiset.hpp\"\n#include <algorithm>\n\
    #line 6 \"daily/data-structure/RankedMultiset.hpp\"\n#include <cstdint>\n#include\
    \ <limits>\n#include <optional>\n#line 12 \"daily/data-structure/RankedMultiset.hpp\"\
    \n\nnamespace eez::daily {\n\ntemplate<class T>\nclass RankedMultiset {\n    using\
    \ Count = std::uint64_t;\n    static std::vector<T> keys(std::vector<T> a) {\n\
    \        std::sort(a.begin(),a.end());\n        a.erase(std::unique(a.begin(),a.end(),[](const\
    \ T& x,const T& y){return !(x<y)&&!(y<x);}),a.end());\n        return a;\n   \
    \ }\n\n    std::vector<T> values_;\n    FenwickTree<Count> freq_;\n    Count size_\
    \ = 0;\n\n    std::size_t id(const T& x) const {\n        return std::lower_bound(values_.begin(),values_.end(),x)-values_.begin();\n\
    \    }\n    bool equal_at(const T& x,std::size_t i) const {\n        return i<values_.size()\
    \ && !(x<values_[i]);\n    }\n\npublic:\n    explicit RankedMultiset(std::vector<T>\
    \ universe) : values_(keys(std::move(universe))),freq_(values_.size()) {}\n  \
    \  Count size() const { return size_; }\n    Count order_of_key(const T& x) const\
    \ { return freq_.prefix_sum(id(x)); }\n\n    Count count(const T& x) const {\n\
    \        auto i=id(x);\n        return equal_at(x,i) ? freq_.get(i) : 0;\n   \
    \ }\n\n    void insert(const T& x) {\n        auto i=id(x);\n        if (!equal_at(x,i))\
    \ throw std::out_of_range(\"unregistered multiset key\");\n        if (size_==std::numeric_limits<Count>::max())\
    \ throw std::overflow_error(\"too many multiset keys\");\n        freq_.add(i,1);\n\
    \        ++size_;\n    }\n\n    bool erase_one(const T& x) {\n        auto i=id(x);\n\
    \        if (!equal_at(x,i)) return false;\n        auto c=freq_.get(i);\n   \
    \     if (!c) return false;\n        freq_.set(i,c-1);\n        --size_;\n   \
    \     return true;\n    }\n\n    std::optional<T> kth(Count k) const {\n     \
    \   if (k>=size_) return std::nullopt;\n        return values_[freq_.lower_bound(k+1)];\n\
    \    }\n\n    std::optional<T> predecessor(const T& x) const {\n        auto k=order_of_key(x);\n\
    \        return k ? kth(k-1) : std::nullopt;\n    }\n\n    std::optional<T> successor(const\
    \ T& x) const { return kth(order_of_key(x)); }\n};\n\n} // namespace eez::daily\n"
  code: "#pragma once  // eez CP Library: https://github.com/28q/eezCPLibrary/blob/main/daily/data-structure/RankedMultiset.hpp\n\
    // https://28q.github.io/eezCPLibrary/daily/data-structure/RankedMultiset.hpp.html\n\
    #include \"FenwickTree.hpp\"\n#include <algorithm>\n#include <cstddef>\n#include\
    \ <cstdint>\n#include <limits>\n#include <optional>\n#include <stdexcept>\n#include\
    \ <utility>\n#include <vector>\n\nnamespace eez::daily {\n\ntemplate<class T>\n\
    class RankedMultiset {\n    using Count = std::uint64_t;\n    static std::vector<T>\
    \ keys(std::vector<T> a) {\n        std::sort(a.begin(),a.end());\n        a.erase(std::unique(a.begin(),a.end(),[](const\
    \ T& x,const T& y){return !(x<y)&&!(y<x);}),a.end());\n        return a;\n   \
    \ }\n\n    std::vector<T> values_;\n    FenwickTree<Count> freq_;\n    Count size_\
    \ = 0;\n\n    std::size_t id(const T& x) const {\n        return std::lower_bound(values_.begin(),values_.end(),x)-values_.begin();\n\
    \    }\n    bool equal_at(const T& x,std::size_t i) const {\n        return i<values_.size()\
    \ && !(x<values_[i]);\n    }\n\npublic:\n    explicit RankedMultiset(std::vector<T>\
    \ universe) : values_(keys(std::move(universe))),freq_(values_.size()) {}\n  \
    \  Count size() const { return size_; }\n    Count order_of_key(const T& x) const\
    \ { return freq_.prefix_sum(id(x)); }\n\n    Count count(const T& x) const {\n\
    \        auto i=id(x);\n        return equal_at(x,i) ? freq_.get(i) : 0;\n   \
    \ }\n\n    void insert(const T& x) {\n        auto i=id(x);\n        if (!equal_at(x,i))\
    \ throw std::out_of_range(\"unregistered multiset key\");\n        if (size_==std::numeric_limits<Count>::max())\
    \ throw std::overflow_error(\"too many multiset keys\");\n        freq_.add(i,1);\n\
    \        ++size_;\n    }\n\n    bool erase_one(const T& x) {\n        auto i=id(x);\n\
    \        if (!equal_at(x,i)) return false;\n        auto c=freq_.get(i);\n   \
    \     if (!c) return false;\n        freq_.set(i,c-1);\n        --size_;\n   \
    \     return true;\n    }\n\n    std::optional<T> kth(Count k) const {\n     \
    \   if (k>=size_) return std::nullopt;\n        return values_[freq_.lower_bound(k+1)];\n\
    \    }\n\n    std::optional<T> predecessor(const T& x) const {\n        auto k=order_of_key(x);\n\
    \        return k ? kth(k-1) : std::nullopt;\n    }\n\n    std::optional<T> successor(const\
    \ T& x) const { return kth(order_of_key(x)); }\n};\n\n} // namespace eez::daily\n"
  dependsOn:
  - daily/data-structure/FenwickTree.hpp
  isVerificationFile: false
  path: daily/data-structure/RankedMultiset.hpp
  requiredBy:
  - tests/daily_coverage_and_multisets.cpp
  timestamp: '2026-12-21 16:47:17+09:00'
  verificationStatus: LIBRARY_NO_TESTS
  verifiedWith: []
documentation_of: daily/data-structure/RankedMultiset.hpp
layout: document
title: "\u9806\u4F4D\u7167\u4F1A\u3064\u304D\u591A\u91CD\u96C6\u5408"
---

あらかじめ挿入候補が与えられる多重集合に対し、要素を追加・削除し、現在の順位や指定順位の値を求める。

## API

- `RankedMultiset(universe)`：候補の `vector<T>` を渡します。候補の重複を除いて登録し、集合自体は空で始まります。
- `insert(x)`、`erase_one(x)`、`count(x)`：1 個を挿入／削除、現在の個数。未登録の挿入は `std::out_of_range`、未登録や個数 $0$ の削除は `false`。
- `order_of_key(x)`：$x$ より小さい値の個数。`kth(k)`：重複込みで昇順の $0$ 始まりの $k$ 番目。範囲外なら `nullopt`。
- `predecessor(x)` / `successor(x)`：$x$ 未満の最大と、$x$ 以上の最小。なければ `nullopt`。
- `size()`：重複込みの要素数。照会に用いる値は登録不要です。

比較 `<` は狭義弱順序。比較で同値の候補は同じ値として数え、順位・前後照会では登録候補の代表値をコピーして返す。どの候補が代表になるかは未規定で、挿入したオブジェクトが返るとは限らない。
個数の型は `uint64_t`。挿入で全体が上限を超える場合は `std::overflow_error`。

## 計算量

候補数を $U$、異なる候補数を $D$ として、構築 $O(U\log U)$、更新・順位・個数照会 $O(\log D)$、`size()` は $O(1)$。
$U\le1$ の構築と $D\le1$ の操作は定数時間。範囲外の順位も定数時間で `nullopt`。保持領域は $O(U)$（登録時に重複を除いても候補配列の容量を縮めない）。
