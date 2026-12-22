---
data:
  _extendedDependsOn: []
  _extendedRequiredBy:
  - icon: ':warning:'
    path: tests/daily_text_dynamic_dictionary_and_abbreviation.cpp
    title: tests/daily_text_dynamic_dictionary_and_abbreviation.cpp
  _extendedVerifiedWith: []
  _isVerificationFailed: false
  _pathExtension: hpp
  _verificationStatusIcon: ':warning:'
  attributes:
    links:
    - https://28q.github.io/eezCPLibrary/daily/string/LexicographicConcatenationView.hpp.html
    - https://github.com/28q/eezCPLibrary/blob/main/daily/string/LexicographicConcatenationView.hpp
  bundledCode: "#line 2 \"daily/string/LexicographicConcatenationView.hpp\"\n// https://28q.github.io/eezCPLibrary/daily/string/LexicographicConcatenationView.hpp.html\n\
    #include <algorithm>\n#include <cstddef>\n#include <limits>\n#include <numeric>\n\
    #include <span>\n#include <stdexcept>\n#include <string>\n#include <string_view>\n\
    #include <utility>\n#include <vector>\n\nnamespace eez::daily {\n\nclass LexicographicConcatenationView\
    \ {\n    std::vector<std::string_view> words_;\n    std::vector<std::size_t> order_,\
    \ offsets_;\n    std::vector<std::pair<std::size_t, std::size_t>> groups_;\n\n\
    \    static int compare(std::string_view a, std::string_view b) {\n        if\
    \ (a.empty() || b.empty()) return (!a.empty()) - (!b.empty());\n        for (std::size_t\
    \ i = 0; i < a.size() + b.size(); ++i) {\n            const auto x = static_cast<unsigned\
    \ char>(i < a.size() ? a[i] : b[i - a.size()]);\n            const auto y = static_cast<unsigned\
    \ char>(i < b.size() ? b[i] : a[i - b.size()]);\n            if (x != y) return\
    \ x < y ? -1 : 1;\n        }\n        return 0;\n    }\n    std::size_t word_at(std::size_t\
    \ pos) const {\n        return std::size_t(std::upper_bound(offsets_.begin(),\
    \ offsets_.end(), pos) - offsets_.begin() - 1);\n    }\npublic:\n    explicit\
    \ LexicographicConcatenationView(std::span<const std::string_view> words, bool\
    \ descending = false)\n        : words_(words.begin(), words.end()), order_(words.size())\
    \ {\n        std::size_t sum = 0;\n        for (auto s : words_) {\n         \
    \   if (s.size() > std::numeric_limits<std::size_t>::max() - sum)\n          \
    \      throw std::length_error(\"concatenation length overflow\");\n         \
    \   sum += s.size();\n        }\n        std::iota(order_.begin(), order_.end(),\
    \ std::size_t{0});\n        std::sort(order_.begin(), order_.end(), [&](auto i,\
    \ auto j) {\n            if (i == j) return false;\n            const auto a =\
    \ words_[i], b = words_[j];\n            const int cmp = compare(a, b);\n    \
    \        if (!cmp) return i < j;\n            return descending && !a.empty()\
    \ && !b.empty() ? cmp > 0 : cmp < 0;\n        });\n        offsets_.push_back(0);\n\
    \        for (auto i : order_) offsets_.push_back(offsets_.back() + words_[i].size());\n\
    \        for (std::size_t l = 0; l < order_.size();) {\n            auto r = l\
    \ + 1;\n            while (r < order_.size() && compare(words_[order_[l]], words_[order_[r]])\
    \ == 0) ++r;\n            groups_.emplace_back(l, r);\n            l = r;\n  \
    \      }\n    }\n    std::size_t size() const { return offsets_.back(); }\n  \
    \  std::span<const std::size_t> order() const { return order_; }\n    std::span<const\
    \ std::pair<std::size_t, std::size_t>> groups() const { return groups_; }\n  \
    \  unsigned char at(std::size_t pos) const {\n        if (pos >= size()) throw\
    \ std::out_of_range(\"concatenation position\");\n        const auto i = word_at(pos);\n\
    \        return static_cast<unsigned char>(words_[order_[i]][pos - offsets_[i]]);\n\
    \    }\n    std::string slice(std::size_t l, std::size_t r) const {\n        if\
    \ (l > r || r > size()) throw std::out_of_range(\"concatenation range\");\n  \
    \      std::string s;\n        if (l == r) return s;\n        s.reserve(r - l);\n\
    \        for (std::size_t i = word_at(l); l < r; ++i) {\n            const auto\
    \ end = std::min(r, offsets_[i + 1]);\n            s.append(words_[order_[i]].substr(l\
    \ - offsets_[i], end - l));\n            l = end;\n        }\n        return s;\n\
    \    }\n};\n\n} // namespace eez::daily\n"
  code: "#pragma once  // eez CP Library: https://github.com/28q/eezCPLibrary/blob/main/daily/string/LexicographicConcatenationView.hpp\n\
    // https://28q.github.io/eezCPLibrary/daily/string/LexicographicConcatenationView.hpp.html\n\
    #include <algorithm>\n#include <cstddef>\n#include <limits>\n#include <numeric>\n\
    #include <span>\n#include <stdexcept>\n#include <string>\n#include <string_view>\n\
    #include <utility>\n#include <vector>\n\nnamespace eez::daily {\n\nclass LexicographicConcatenationView\
    \ {\n    std::vector<std::string_view> words_;\n    std::vector<std::size_t> order_,\
    \ offsets_;\n    std::vector<std::pair<std::size_t, std::size_t>> groups_;\n\n\
    \    static int compare(std::string_view a, std::string_view b) {\n        if\
    \ (a.empty() || b.empty()) return (!a.empty()) - (!b.empty());\n        for (std::size_t\
    \ i = 0; i < a.size() + b.size(); ++i) {\n            const auto x = static_cast<unsigned\
    \ char>(i < a.size() ? a[i] : b[i - a.size()]);\n            const auto y = static_cast<unsigned\
    \ char>(i < b.size() ? b[i] : a[i - b.size()]);\n            if (x != y) return\
    \ x < y ? -1 : 1;\n        }\n        return 0;\n    }\n    std::size_t word_at(std::size_t\
    \ pos) const {\n        return std::size_t(std::upper_bound(offsets_.begin(),\
    \ offsets_.end(), pos) - offsets_.begin() - 1);\n    }\npublic:\n    explicit\
    \ LexicographicConcatenationView(std::span<const std::string_view> words, bool\
    \ descending = false)\n        : words_(words.begin(), words.end()), order_(words.size())\
    \ {\n        std::size_t sum = 0;\n        for (auto s : words_) {\n         \
    \   if (s.size() > std::numeric_limits<std::size_t>::max() - sum)\n          \
    \      throw std::length_error(\"concatenation length overflow\");\n         \
    \   sum += s.size();\n        }\n        std::iota(order_.begin(), order_.end(),\
    \ std::size_t{0});\n        std::sort(order_.begin(), order_.end(), [&](auto i,\
    \ auto j) {\n            if (i == j) return false;\n            const auto a =\
    \ words_[i], b = words_[j];\n            const int cmp = compare(a, b);\n    \
    \        if (!cmp) return i < j;\n            return descending && !a.empty()\
    \ && !b.empty() ? cmp > 0 : cmp < 0;\n        });\n        offsets_.push_back(0);\n\
    \        for (auto i : order_) offsets_.push_back(offsets_.back() + words_[i].size());\n\
    \        for (std::size_t l = 0; l < order_.size();) {\n            auto r = l\
    \ + 1;\n            while (r < order_.size() && compare(words_[order_[l]], words_[order_[r]])\
    \ == 0) ++r;\n            groups_.emplace_back(l, r);\n            l = r;\n  \
    \      }\n    }\n    std::size_t size() const { return offsets_.back(); }\n  \
    \  std::span<const std::size_t> order() const { return order_; }\n    std::span<const\
    \ std::pair<std::size_t, std::size_t>> groups() const { return groups_; }\n  \
    \  unsigned char at(std::size_t pos) const {\n        if (pos >= size()) throw\
    \ std::out_of_range(\"concatenation position\");\n        const auto i = word_at(pos);\n\
    \        return static_cast<unsigned char>(words_[order_[i]][pos - offsets_[i]]);\n\
    \    }\n    std::string slice(std::size_t l, std::size_t r) const {\n        if\
    \ (l > r || r > size()) throw std::out_of_range(\"concatenation range\");\n  \
    \      std::string s;\n        if (l == r) return s;\n        s.reserve(r - l);\n\
    \        for (std::size_t i = word_at(l); l < r; ++i) {\n            const auto\
    \ end = std::min(r, offsets_[i + 1]);\n            s.append(words_[order_[i]].substr(l\
    \ - offsets_[i], end - l));\n            l = end;\n        }\n        return s;\n\
    \    }\n};\n\n} // namespace eez::daily\n"
  dependsOn: []
  isVerificationFile: false
  path: daily/string/LexicographicConcatenationView.hpp
  requiredBy:
  - tests/daily_text_dynamic_dictionary_and_abbreviation.cpp
  timestamp: '2026-12-21 16:47:17+09:00'
  verificationStatus: LIBRARY_NO_TESTS
  verifiedWith: []
documentation_of: daily/string/LexicographicConcatenationView.hpp
layout: document
title: "\u9023\u7D50\u7D50\u679C\u3092\u8F9E\u66F8\u9806\u6700\u5C0F\u30FB\u6700\u5927\
  \u306B\u3059\u308B\u4E26\u3073\u3068\u4EEE\u60F3\u9023\u7D50\u306E\u53C2\u7167"
---

## 問題

バイト列の並べ方を変えて連結した結果のうち、辞書順最小（または最大）のものを求める。
連結した列を丸ごと作らずに、指定位置や区間だけを読む。

## API

- `eez::daily::LexicographicConcatenationView(words,descending=false)`： `span<const string_view>` から順番を決める。 `true` なら最大。辞書順は符号なしバイトで比較する。個々の `string_view` は内部にコピーするが、元の各バイト列は参照中に変更・破棄しない。
- `order()` は0-indexed 入力IDの並び。`groups()` は交換しても連結が変わらない語の組を、この並び上の半開区間で返す。1語だけの組も含む。空語は常に先頭の1組にまとめ、各組の内部は入力順。
- `size()`：連結長。 `at(i)`：0-indexed 位置の `unsigned char`。`slice(l,r)`：指定半開区間のみ生成し、有効な空区間なら空文字列を返す。不正な位置・区間は `std::out_of_range`、連結長が `size_t` に収まらなければ構築時に `std::length_error`。

~~~cpp
#include "daily/string/LexicographicConcatenationView.hpp"
#include <cassert>
#include <string_view>
int main() {
    const std::string_view words[]{"9", "34", "3"};
    const eez::daily::LexicographicConcatenationView view(words, true);
    assert(view.size() == 4 && view.slice(0, 3) == "934");
}
~~~

## 計算量

語数 $W$、最長語長 $B$ に対し、$W\ge2$ で構築時間 $O(W(B+1)\log W)$、追加空間 $O(W)$。語が高々1個なら構築・領域は定数。
$W\ge2$ で位置照会は $O(\log W)$、長さ $K$ の非空区間を生成する時間は $O(K+\log W)$。1語なら位置照会は定数時間、非空区間の生成は $O(K)$。空区間の生成は定数時間。
