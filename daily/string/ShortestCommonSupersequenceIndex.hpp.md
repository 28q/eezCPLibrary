---
data:
  _extendedDependsOn: []
  _extendedRequiredBy:
  - icon: ':warning:'
    path: tests/daily_shortest_common_supersequence_index.cpp
    title: tests/daily_shortest_common_supersequence_index.cpp
  _extendedVerifiedWith: []
  _isVerificationFailed: false
  _pathExtension: hpp
  _verificationStatusIcon: ':warning:'
  attributes:
    links:
    - https://28q.github.io/eezCPLibrary/daily/string/ShortestCommonSupersequenceIndex.hpp.html
    - https://github.com/28q/eezCPLibrary/blob/main/daily/string/ShortestCommonSupersequenceIndex.hpp
  bundledCode: "#line 2 \"daily/string/ShortestCommonSupersequenceIndex.hpp\"\n//\
    \ https://28q.github.io/eezCPLibrary/daily/string/ShortestCommonSupersequenceIndex.hpp.html\n\
    #include <cstddef>\n#include <cstdint>\n#include <functional>\n#include <limits>\n\
    #include <optional>\n#include <stdexcept>\n#include <utility>\n#include <vector>\n\
    \nnamespace eez::daily {\n\ntemplate<class T, class Compare = std::less<>>\nclass\
    \ ShortestCommonSupersequenceIndex {\npublic:\n    struct Count {\n        std::uint64_t\
    \ value;\n        bool saturated; // true only when the exact count is greater\
    \ than UINT64_MAX\n    };\n\n    ShortestCommonSupersequenceIndex(std::vector<T>\
    \ a, std::vector<T> b, Compare cmp = {})\n        : a_(std::move(a)), b_(std::move(b)),\
    \ cmp_(std::move(cmp)), width_(b_.size() + 1) {\n        if (a_.size() + 1 > table_.max_size()\
    \ / width_)\n            throw std::length_error(\"shortest common supersequence\
    \ table too large\");\n        table_.resize((a_.size() + 1) * width_);\n    \
    \    for (std::size_t i = a_.size() + 1; i-- > 0;) {\n            for (std::size_t\
    \ j = b_.size() + 1; j-- > 0;) {\n                auto& here = state(i, j);\n\
    \                if (i == a_.size() || j == b_.size())\n                    here\
    \ = {a_.size() - i + b_.size() - j, {1, false}};\n                else if (equivalent(i,\
    \ j)) {\n                    here = state(i + 1, j + 1);\n                   \
    \ ++here.length;\n                } else {\n                    const auto& x\
    \ = state(i + 1, j);\n                    const auto& y = state(i, j + 1);\n \
    \                   here = x.length <= y.length ? x : y;\n                   \
    \ if (x.length == y.length) here.count = add(x.count, y.count);\n            \
    \        ++here.length;\n                }\n            }\n        }\n    }\n\n\
    \    std::size_t length(std::size_t i = 0, std::size_t j = 0) const {\n      \
    \  validate(i, j);\n        return state(i, j).length;\n    }\n\n    Count count(std::size_t\
    \ i = 0, std::size_t j = 0) const {\n        validate(i, j);\n        return state(i,\
    \ j).count;\n    }\n\n    std::optional<std::vector<T>> kth(std::uint64_t k, std::size_t\
    \ i = 0, std::size_t j = 0) const {\n        validate(i, j);\n        const auto\
    \ root = state(i, j);\n        if (!root.count.saturated && k >= root.count.value)\
    \ return std::nullopt;\n        std::vector<T> out;\n        out.reserve(root.length);\n\
    \        while (i < a_.size() && j < b_.size()) {\n            if (equivalent(i,\
    \ j)) {\n                out.push_back(a_[i++]);\n                ++j;\n     \
    \           continue;\n            }\n            const auto& x = state(i + 1,\
    \ j);\n            const auto& y = state(i, j + 1);\n            bool use_a =\
    \ x.length < y.length;\n            if (x.length == y.length) {\n            \
    \    const bool a_first = cmp_(a_[i], b_[j]);\n                const auto first\
    \ = a_first ? x.count : y.count;\n                const bool take_first = first.saturated\
    \ || k < first.value;\n                if (!take_first) k -= first.value;\n  \
    \              use_a = take_first == a_first;\n            }\n            if (use_a)\
    \ out.push_back(a_[i++]);\n            else out.push_back(b_[j++]);\n        }\n\
    \        while (i < a_.size()) out.push_back(a_[i++]);\n        while (j < b_.size())\
    \ out.push_back(b_[j++]);\n        return out;\n    }\n\nprivate:\n    struct\
    \ State {\n        std::size_t length;\n        Count count;\n    };\n\n    std::vector<T>\
    \ a_, b_;\n    Compare cmp_;\n    std::size_t width_;\n    std::vector<State>\
    \ table_;\n\n    State& state(std::size_t i, std::size_t j) { return table_[i\
    \ * width_ + j]; }\n    const State& state(std::size_t i, std::size_t j) const\
    \ { return table_[i * width_ + j]; }\n    bool equivalent(std::size_t i, std::size_t\
    \ j) const {\n        return !cmp_(a_[i], b_[j]) && !cmp_(b_[j], a_[i]);\n   \
    \ }\n    void validate(std::size_t i, std::size_t j) const {\n        if (i >\
    \ a_.size() || j > b_.size())\n            throw std::out_of_range(\"shortest\
    \ common supersequence suffix\");\n    }\n    static Count add(Count a, Count\
    \ b) {\n        constexpr auto max = std::numeric_limits<std::uint64_t>::max();\n\
    \        if (a.saturated || b.saturated || a.value > max - b.value)\n        \
    \    return {max, true};\n        return {a.value + b.value, false};\n    }\n\
    };\n\n} // namespace eez::daily\n"
  code: "#pragma once  // eez CP Library: https://github.com/28q/eezCPLibrary/blob/main/daily/string/ShortestCommonSupersequenceIndex.hpp\n\
    // https://28q.github.io/eezCPLibrary/daily/string/ShortestCommonSupersequenceIndex.hpp.html\n\
    #include <cstddef>\n#include <cstdint>\n#include <functional>\n#include <limits>\n\
    #include <optional>\n#include <stdexcept>\n#include <utility>\n#include <vector>\n\
    \nnamespace eez::daily {\n\ntemplate<class T, class Compare = std::less<>>\nclass\
    \ ShortestCommonSupersequenceIndex {\npublic:\n    struct Count {\n        std::uint64_t\
    \ value;\n        bool saturated; // true only when the exact count is greater\
    \ than UINT64_MAX\n    };\n\n    ShortestCommonSupersequenceIndex(std::vector<T>\
    \ a, std::vector<T> b, Compare cmp = {})\n        : a_(std::move(a)), b_(std::move(b)),\
    \ cmp_(std::move(cmp)), width_(b_.size() + 1) {\n        if (a_.size() + 1 > table_.max_size()\
    \ / width_)\n            throw std::length_error(\"shortest common supersequence\
    \ table too large\");\n        table_.resize((a_.size() + 1) * width_);\n    \
    \    for (std::size_t i = a_.size() + 1; i-- > 0;) {\n            for (std::size_t\
    \ j = b_.size() + 1; j-- > 0;) {\n                auto& here = state(i, j);\n\
    \                if (i == a_.size() || j == b_.size())\n                    here\
    \ = {a_.size() - i + b_.size() - j, {1, false}};\n                else if (equivalent(i,\
    \ j)) {\n                    here = state(i + 1, j + 1);\n                   \
    \ ++here.length;\n                } else {\n                    const auto& x\
    \ = state(i + 1, j);\n                    const auto& y = state(i, j + 1);\n \
    \                   here = x.length <= y.length ? x : y;\n                   \
    \ if (x.length == y.length) here.count = add(x.count, y.count);\n            \
    \        ++here.length;\n                }\n            }\n        }\n    }\n\n\
    \    std::size_t length(std::size_t i = 0, std::size_t j = 0) const {\n      \
    \  validate(i, j);\n        return state(i, j).length;\n    }\n\n    Count count(std::size_t\
    \ i = 0, std::size_t j = 0) const {\n        validate(i, j);\n        return state(i,\
    \ j).count;\n    }\n\n    std::optional<std::vector<T>> kth(std::uint64_t k, std::size_t\
    \ i = 0, std::size_t j = 0) const {\n        validate(i, j);\n        const auto\
    \ root = state(i, j);\n        if (!root.count.saturated && k >= root.count.value)\
    \ return std::nullopt;\n        std::vector<T> out;\n        out.reserve(root.length);\n\
    \        while (i < a_.size() && j < b_.size()) {\n            if (equivalent(i,\
    \ j)) {\n                out.push_back(a_[i++]);\n                ++j;\n     \
    \           continue;\n            }\n            const auto& x = state(i + 1,\
    \ j);\n            const auto& y = state(i, j + 1);\n            bool use_a =\
    \ x.length < y.length;\n            if (x.length == y.length) {\n            \
    \    const bool a_first = cmp_(a_[i], b_[j]);\n                const auto first\
    \ = a_first ? x.count : y.count;\n                const bool take_first = first.saturated\
    \ || k < first.value;\n                if (!take_first) k -= first.value;\n  \
    \              use_a = take_first == a_first;\n            }\n            if (use_a)\
    \ out.push_back(a_[i++]);\n            else out.push_back(b_[j++]);\n        }\n\
    \        while (i < a_.size()) out.push_back(a_[i++]);\n        while (j < b_.size())\
    \ out.push_back(b_[j++]);\n        return out;\n    }\n\nprivate:\n    struct\
    \ State {\n        std::size_t length;\n        Count count;\n    };\n\n    std::vector<T>\
    \ a_, b_;\n    Compare cmp_;\n    std::size_t width_;\n    std::vector<State>\
    \ table_;\n\n    State& state(std::size_t i, std::size_t j) { return table_[i\
    \ * width_ + j]; }\n    const State& state(std::size_t i, std::size_t j) const\
    \ { return table_[i * width_ + j]; }\n    bool equivalent(std::size_t i, std::size_t\
    \ j) const {\n        return !cmp_(a_[i], b_[j]) && !cmp_(b_[j], a_[i]);\n   \
    \ }\n    void validate(std::size_t i, std::size_t j) const {\n        if (i >\
    \ a_.size() || j > b_.size())\n            throw std::out_of_range(\"shortest\
    \ common supersequence suffix\");\n    }\n    static Count add(Count a, Count\
    \ b) {\n        constexpr auto max = std::numeric_limits<std::uint64_t>::max();\n\
    \        if (a.saturated || b.saturated || a.value > max - b.value)\n        \
    \    return {max, true};\n        return {a.value + b.value, false};\n    }\n\
    };\n\n} // namespace eez::daily\n"
  dependsOn: []
  isVerificationFile: false
  path: daily/string/ShortestCommonSupersequenceIndex.hpp
  requiredBy:
  - tests/daily_shortest_common_supersequence_index.cpp
  timestamp: '2026-12-21 16:47:17+09:00'
  verificationStatus: LIBRARY_NO_TESTS
  verifiedWith: []
documentation_of: daily/string/ShortestCommonSupersequenceIndex.hpp
layout: document
title: "\u6700\u77ED\u5171\u901A\u8D85\u5217\u306E\u6570\u3048\u4E0A\u3052\u3068\u8F9E\
  \u66F8\u9806\u9078\u629E"
---

## 問題

2つの列 $A,B$ とその接尾辞の開始位置 $i,j$ に対して、$A[i:],B[j:]$ をともに部分列として含む最短の列の長さ・種類数を求める。
さらに、最短の列のうち辞書順で指定順位のものを復元する。部分列の位置は連続でなくてよい。

## API

- `eez::daily::ShortestCommonSupersequenceIndex(a, b, cmp=std::less<>{})`：2つの `std::vector<T>` を値渡しで受け取り、保持する。比較器は狭義弱順序。同値な値は同一の文字として数え、両方を同時に消費するときは $A$ の実際の値を出す。
- `length(i=0, j=0)`、`count(i=0, j=0)`：最短長と値列の種類数。両接尾辞が空なら、長さ0の空列が1種類。片方だけが空なら残った接尾辞が唯一の解。個数が `UINT64_MAX` を超えるときのみ `count.saturated` が真になり、`count.value` は `UINT64_MAX`。
- `kth(k, i=0, j=0)`：0始まりの順位 `k` に対応する `vector<T>`。範囲外なら `nullopt`。総数が飽和していれば `UINT64_MAX` 自体も有効な順位。総数がちょうど `UINT64_MAX` の場合は飽和しないので、その順位は無効。
- `i,j` はそれぞれ元の長さまで指定でき、それを超えると `out_of_range`。

~~~cpp
#include "daily/string/ShortestCommonSupersequenceIndex.hpp"
#include <cassert>
#include <vector>
int main() {
    const eez::daily::ShortestCommonSupersequenceIndex index(
        std::vector<char>{'a', 'b'}, std::vector<char>{'b', 'a'});
    assert(index.length() == 3 && index.count().value == 2);
    assert((index.kth(1) == std::vector<char>{'b', 'a', 'b'}));
}
~~~

## 計算量

出力の1文字目は、両列の未使用先頭のいずれか。先頭が同じなら同時に1文字消費できる。
異なる場合は先頭文字ごとに候補が分かれるため、最短長が同じ分岐の種類数を足しても二重計上しない。

列長 $N,M$ に対し、空接尾辞を含む全 $(N+1)(M+1)$ 状態を前処理・保存する。両方が非空なら時間・領域 $O(NM)$、片方だけが空なら長い側に対して線形、両方空なら定数。ベクトルの最大要素数を超える場合は `std::length_error`。
長さ・個数は $O(1)$、復元は出力長 $L$ に対して $O(L)$。その件数が $0$ の場合は定数時間。

## 検証問題

- [LeetCode 1092: Shortest Common Supersequence](https://leetcode.com/problems/shortest-common-supersequence/)（全列から最短列の一例を復元）
