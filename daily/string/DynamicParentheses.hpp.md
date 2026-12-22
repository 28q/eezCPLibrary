---
data:
  _extendedDependsOn:
  - icon: ':heavy_check_mark:'
    path: daily/data-structure/SegmentTree.hpp
    title: "\u30BB\u30B0\u30E1\u30F3\u30C8\u6728\uFF08\u70B9\u66F4\u65B0\u30FB\u533A\
      \u9593\u7A4D\u30FB\u5883\u754C\u63A2\u7D22\uFF09"
  _extendedRequiredBy:
  - icon: ':warning:'
    path: tests/daily_text_selection.cpp
    title: tests/daily_text_selection.cpp
  _extendedVerifiedWith: []
  _isVerificationFailed: false
  _pathExtension: hpp
  _verificationStatusIcon: ':warning:'
  attributes:
    links:
    - https://28q.github.io/eezCPLibrary/daily/string/DynamicParentheses.hpp.html
    - https://github.com/28q/eezCPLibrary/blob/main/daily/string/DynamicParentheses.hpp
  bundledCode: "#line 2 \"daily/string/DynamicParentheses.hpp\"\n// https://28q.github.io/eezCPLibrary/daily/string/DynamicParentheses.hpp.html\n\
    #line 2 \"daily/data-structure/SegmentTree.hpp\"\n// https://28q.github.io/eezCPLibrary/daily/data-structure/SegmentTree.hpp.html\n\
    #include <bit>\n#include <cstddef>\n#include <limits>\n#include <stdexcept>\n\
    #include <utility>\n#include <vector>\n\nnamespace eez::daily {\nnamespace segment_tree_detail\
    \ {\ninline std::size_t leaves(std::size_t n) {\n    constexpr auto limit = std::bit_floor(std::numeric_limits<std::size_t>::max()\
    \ / 2);\n    if (n > limit) throw std::length_error(\"segment tree size\");\n\
    \    return std::bit_ceil(n ? n : std::size_t(1));\n}\n}\n\ntemplate<class S,\
    \ class Op>\nclass SegmentTree {\n    using I = std::size_t;\n    I n_, base_;\n\
    \    S identity_;\n    [[no_unique_address]] Op op_;\n    std::vector<S> tree_;\n\
    \n    void pull(I k) { tree_[k] = op_(tree_[2 * k], tree_[2 * k + 1]); }\n   \
    \ void check(I l, I r) const {\n        if (l > r || r > n_) throw std::out_of_range(\"\
    segment tree range\");\n    }\n\npublic:\n    SegmentTree(I n, S identity, Op\
    \ op)\n        : n_(n), base_(segment_tree_detail::leaves(n)), identity_(std::move(identity)),\n\
    \          op_(std::move(op)), tree_(2 * base_, identity_) {}\n    SegmentTree(std::vector<S>\
    \ a, S identity, Op op)\n        : SegmentTree(a.size(), std::move(identity),\
    \ std::move(op)) {\n        for (I i = 0; i < n_; ++i) tree_[base_ + i] = std::move(a[i]);\n\
    \        for (I k = base_; --k;) pull(k);\n    }\n\n    I size() const noexcept\
    \ { return n_; }\n    S get(I i) const {\n        if (i >= n_) throw std::out_of_range(\"\
    segment tree index\");\n        return tree_[base_ + i];\n    }\n    void set(I\
    \ i, S value) {\n        if (i >= n_) throw std::out_of_range(\"segment tree index\"\
    );\n        tree_[i += base_] = std::move(value);\n        while (i >>= 1) pull(i);\n\
    \    }\n    S fold(I l, I r) const {\n        check(l, r);\n        S left = identity_,\
    \ right = identity_;\n        for (l += base_, r += base_; l < r; l >>= 1, r >>=\
    \ 1) {\n            if (l & 1) left = op_(left, tree_[l++]);\n            if (r\
    \ & 1) right = op_(tree_[--r], right);\n        }\n        return op_(left, right);\n\
    \    }\n    S all_fold() const { return tree_[1]; }\n\n    // The predicate accepts\
    \ the identity and is monotone as the range grows.\n    template<class Pred>\n\
    \    I max_right(I l, Pred ok) const {\n        check(l, n_);\n        if (!ok(identity_))\
    \ throw std::invalid_argument(\"segment tree predicate\");\n        if (l == n_)\
    \ return n_;\n        S acc = identity_;\n        l += base_;\n        do {\n\
    \            while (!(l & 1)) l >>= 1;\n            S value = op_(acc, tree_[l]);\n\
    \            if (!ok(value)) {\n                while (l < base_) {\n        \
    \            l *= 2;\n                    value = op_(acc, tree_[l]);\n      \
    \              if (ok(value)) { acc = std::move(value); ++l; }\n             \
    \   }\n                return l - base_;\n            }\n            acc = std::move(value);\n\
    \            ++l;\n        } while (!std::has_single_bit(l));\n        return\
    \ n_;\n    }\n    template<class Pred>\n    I min_left(I r, Pred ok) const {\n\
    \        check(0, r);\n        if (!ok(identity_)) throw std::invalid_argument(\"\
    segment tree predicate\");\n        if (!r) return 0;\n        S acc = identity_;\n\
    \        r += base_;\n        do {\n            --r;\n            while (r > 1\
    \ && (r & 1)) r >>= 1;\n            S value = op_(tree_[r], acc);\n          \
    \  if (!ok(value)) {\n                while (r < base_) {\n                  \
    \  r = 2 * r + 1;\n                    value = op_(tree_[r], acc);\n         \
    \           if (ok(value)) { acc = std::move(value); --r; }\n                }\n\
    \                return r + 1 - base_;\n            }\n            acc = std::move(value);\n\
    \        } while (!std::has_single_bit(r));\n        return 0;\n    }\n};\n\n\
    } // namespace eez::daily\n#line 4 \"daily/string/DynamicParentheses.hpp\"\n#include\
    \ <algorithm>\n#line 6 \"daily/string/DynamicParentheses.hpp\"\n#include <optional>\n\
    #line 8 \"daily/string/DynamicParentheses.hpp\"\n#include <string_view>\n#line\
    \ 10 \"daily/string/DynamicParentheses.hpp\"\n\nnamespace eez::daily {\n\nclass\
    \ DynamicParentheses {\npublic:\n    struct Summary {\n        std::size_t unmatched_open,\
    \ unmatched_close;\n        bool balanced() const { return !unmatched_open &&\
    \ !unmatched_close; }\n    };\nprivate:\n    struct Join {\n        Summary operator()(Summary\
    \ a, Summary b) const {\n            const auto k = std::min(a.unmatched_open,\
    \ b.unmatched_close);\n            return {a.unmatched_open - k + b.unmatched_open,\n\
    \                    a.unmatched_close + b.unmatched_close - k};\n        }\n\
    \    };\n    static Summary encode(char c) {\n        if (c == '(') return {1,\
    \ 0};\n        if (c == ')') return {0, 1};\n        throw std::invalid_argument(\"\
    expected a parenthesis\");\n    }\n    static std::vector<Summary> encode(std::string_view\
    \ s) {\n        std::vector<Summary> out;\n        out.reserve(s.size());\n  \
    \      for (char c : s) out.push_back(encode(c));\n        return out;\n    }\n\
    \    SegmentTree<Summary, Join> tree_;\npublic:\n    explicit DynamicParentheses(std::string_view\
    \ s) : tree_(encode(s), {0, 0}, Join{}) {}\n    std::size_t size() const { return\
    \ tree_.size(); }\n    char get(std::size_t i) const { return tree_.get(i).unmatched_open\
    \ ? '(' : ')'; }\n    void set(std::size_t i, char symbol) { tree_.set(i, encode(symbol));\
    \ }\n    void flip(std::size_t i) { set(i, get(i) == '(' ? ')' : '('); }\n   \
    \ Summary query(std::size_t l, std::size_t r) const { return tree_.fold(l, r);\
    \ }\n\n    std::optional<std::size_t> first_unmatched_close(std::size_t l, std::size_t\
    \ r) const {\n        if (l > r || r > size()) throw std::out_of_range(\"parentheses\
    \ interval\");\n        const auto j = tree_.max_right(l, [](Summary s) { return\
    \ !s.unmatched_close; });\n        if (j < r) return j;\n        return std::nullopt;\n\
    \    }\n    std::optional<std::size_t> match(std::size_t i) const {\n        if\
    \ (get(i) == '(') return first_unmatched_close(i + 1, size());\n        const\
    \ auto j = tree_.min_left(i, [](Summary s) { return !s.unmatched_open; });\n \
    \       if (!j) return std::nullopt;\n        return j - 1;\n    }\n};\n\n} //\
    \ namespace eez::daily\n"
  code: "#pragma once  // eez CP Library: https://github.com/28q/eezCPLibrary/blob/main/daily/string/DynamicParentheses.hpp\n\
    // https://28q.github.io/eezCPLibrary/daily/string/DynamicParentheses.hpp.html\n\
    #include \"../data-structure/SegmentTree.hpp\"\n#include <algorithm>\n#include\
    \ <cstddef>\n#include <optional>\n#include <stdexcept>\n#include <string_view>\n\
    #include <vector>\n\nnamespace eez::daily {\n\nclass DynamicParentheses {\npublic:\n\
    \    struct Summary {\n        std::size_t unmatched_open, unmatched_close;\n\
    \        bool balanced() const { return !unmatched_open && !unmatched_close; }\n\
    \    };\nprivate:\n    struct Join {\n        Summary operator()(Summary a, Summary\
    \ b) const {\n            const auto k = std::min(a.unmatched_open, b.unmatched_close);\n\
    \            return {a.unmatched_open - k + b.unmatched_open,\n              \
    \      a.unmatched_close + b.unmatched_close - k};\n        }\n    };\n    static\
    \ Summary encode(char c) {\n        if (c == '(') return {1, 0};\n        if (c\
    \ == ')') return {0, 1};\n        throw std::invalid_argument(\"expected a parenthesis\"\
    );\n    }\n    static std::vector<Summary> encode(std::string_view s) {\n    \
    \    std::vector<Summary> out;\n        out.reserve(s.size());\n        for (char\
    \ c : s) out.push_back(encode(c));\n        return out;\n    }\n    SegmentTree<Summary,\
    \ Join> tree_;\npublic:\n    explicit DynamicParentheses(std::string_view s) :\
    \ tree_(encode(s), {0, 0}, Join{}) {}\n    std::size_t size() const { return tree_.size();\
    \ }\n    char get(std::size_t i) const { return tree_.get(i).unmatched_open ?\
    \ '(' : ')'; }\n    void set(std::size_t i, char symbol) { tree_.set(i, encode(symbol));\
    \ }\n    void flip(std::size_t i) { set(i, get(i) == '(' ? ')' : '('); }\n   \
    \ Summary query(std::size_t l, std::size_t r) const { return tree_.fold(l, r);\
    \ }\n\n    std::optional<std::size_t> first_unmatched_close(std::size_t l, std::size_t\
    \ r) const {\n        if (l > r || r > size()) throw std::out_of_range(\"parentheses\
    \ interval\");\n        const auto j = tree_.max_right(l, [](Summary s) { return\
    \ !s.unmatched_close; });\n        if (j < r) return j;\n        return std::nullopt;\n\
    \    }\n    std::optional<std::size_t> match(std::size_t i) const {\n        if\
    \ (get(i) == '(') return first_unmatched_close(i + 1, size());\n        const\
    \ auto j = tree_.min_left(i, [](Summary s) { return !s.unmatched_open; });\n \
    \       if (!j) return std::nullopt;\n        return j - 1;\n    }\n};\n\n} //\
    \ namespace eez::daily\n"
  dependsOn:
  - daily/data-structure/SegmentTree.hpp
  isVerificationFile: false
  path: daily/string/DynamicParentheses.hpp
  requiredBy:
  - tests/daily_text_selection.cpp
  timestamp: '2026-12-21 16:47:17+09:00'
  verificationStatus: LIBRARY_NO_TESTS
  verifiedWith: []
documentation_of: daily/string/DynamicParentheses.hpp
layout: document
title: "\u66F4\u65B0\u3067\u304D\u308B\u62EC\u5F27\u5217\u306E\u533A\u9593\u5224\u5B9A\
  \u3068\u5BFE\u5FDC\u4F4D\u7F6E"
---

## 問題

1文字ずつ更新される丸括弧列に対して、指定区間の対応しない開閉括弧の数、その区間で最初に対応しない閉じ括弧の位置、列全体での指定括弧の相手を求める。

## API

- `eez::daily::DynamicParentheses(s)`：丸括弧列から構築する。`size()` は長さ。`get(i)`、`set(i,c)`、`flip(i)` は取得・置換・反転で、添字は0始まり。構築・置換で丸括弧以外を与えると `invalid_argument`。
- `query(l,r)`：半開区間 $[l,r)$ だけを独立して処理したときの `unmatched_open`（対応しない開き括弧）と `unmatched_close`（対応しない閉じ括弧）。 `balanced()` で両方が0か判定する。空区間は正しい括弧列。
- `first_unmatched_close(l,r)`：区間内だけで対応付けた場合に最初に残る閉じ括弧の位置。`match(i)` は列全体で対応付けた相手の位置。どちらも該当がなければ `nullopt`。
- 不正な添字・区間には `out_of_range`。

~~~cpp
#include "daily/string/DynamicParentheses.hpp"
#include <cassert>
int main() {
    eez::daily::DynamicParentheses s("(()())");
    assert(s.match(0) == 5 && s.query(1, 5).balanced());
    s.flip(0);
    assert(s.first_unmatched_close(0, 6) == 0);
}
~~~

## 計算量

長さ $N$ に対して構築時間・空間 $O(N)$。空列は定数時間・空間。
1文字の取得は $O(1)$、更新・区間照会・対応しない閉じ括弧と相手の探索は $N\ge2$ なら $O(\log N)$、$N\le1$ は定数時間。
