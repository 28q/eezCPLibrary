---
data:
  _extendedDependsOn: []
  _extendedRequiredBy:
  - icon: ':warning:'
    path: tests/daily_string_combinatorial.cpp
    title: tests/daily_string_combinatorial.cpp
  _extendedVerifiedWith: []
  _isVerificationFailed: false
  _pathExtension: hpp
  _verificationStatusIcon: ':warning:'
  attributes:
    links:
    - https://28q.github.io/eezCPLibrary/daily/algorithm/MultisetPermutation.hpp.html
    - https://github.com/28q/eezCPLibrary/blob/main/daily/algorithm/MultisetPermutation.hpp
  bundledCode: "#line 2 \"daily/algorithm/MultisetPermutation.hpp\"\n// https://28q.github.io/eezCPLibrary/daily/algorithm/MultisetPermutation.hpp.html\n\
    #include <algorithm>\n#include <cstddef>\n#include <cstdint>\n#include <functional>\n\
    #include <limits>\n#include <numeric>\n#include <optional>\n#include <utility>\n\
    #include <vector>\n\nnamespace eez::daily {\n\nstruct CappedPermutationCount {\n\
    \    std::uint64_t value;\n    bool exceeds; // true iff the exact result is strictly\
    \ larger than the cap\n};\n\ntemplate<class T, class Less = std::less<T>>\nclass\
    \ MultisetPermutation {\n    using U = std::uint64_t;\n    using Size = std::size_t;\n\
    \    static constexpr U max = std::numeric_limits<U>::max();\n    Less less_;\n\
    \    std::vector<T> keys_;\n    std::vector<Size> counts_;\n    Size n_;\n\n \
    \   static CappedPermutationCount ways(const std::vector<Size>& counts, U cap)\
    \ {\n        if (!cap) return {0, true};\n        U result = 1;\n        Size\
    \ seen = 0;\n        for (const auto c : counts) {\n            const auto n =\
    \ seen + c, k = std::min(c, seen);\n            const auto limit = cap / result;\n\
    \            U comb = 1;\n            for (Size i = 1; i <= k; ++i) {\n      \
    \          const auto num = n - i + 1, g = std::gcd(num, i);\n               \
    \ // After cancellation, the remaining denominator divides the previous binomial.\n\
    \                comb /= i / g;\n                if (comb > limit / (num / g))\
    \ return {cap, true};\n                comb *= num / g;\n            }\n     \
    \       result *= comb;\n            seen = n;\n        }\n        return {result,\
    \ false};\n    }\n\npublic:\n    explicit MultisetPermutation(std::vector<T> pool,\
    \ Less less = {})\n        : less_(std::move(less)), n_(pool.size()) {\n     \
    \   std::sort(pool.begin(), pool.end(), less_);\n        for (auto&& x : pool)\
    \ {\n            if (keys_.empty() || less_(keys_.back(), x)) {\n            \
    \    keys_.push_back(std::move(x));\n                counts_.push_back(1);\n \
    \           } else ++counts_.back();\n        }\n    }\n\n    CappedPermutationCount\
    \ count(U cap = max) const { return ways(counts_, cap); }\n\n    std::optional<std::vector<T>>\
    \ kth(U k) const {\n        auto counts = counts_;\n        std::vector<T> out;\n\
    \        out.reserve(n_);\n        while (out.size() < n_) {\n            bool\
    \ found = false;\n            for (Size j = 0; j < keys_.size(); ++j) {\n    \
    \            if (!counts[j]) continue;\n                --counts[j];\n       \
    \         const auto block = ways(counts, k);\n                if (block.exceeds)\
    \ {\n                    out.push_back(keys_[j]);\n                    found =\
    \ true;\n                    break;\n                }\n                k -= block.value;\n\
    \                ++counts[j];\n            }\n            if (!found) return std::nullopt;\n\
    \        }\n        if (k) return std::nullopt; // empty pool also has exactly\
    \ one permutation\n        return out;\n    }\n\n    template<class Seq>\n   \
    \ std::optional<CappedPermutationCount> rank(const Seq& seq, U cap = max) const\
    \ {\n        if (seq.size() != n_) return std::nullopt;\n        auto counts =\
    \ counts_;\n        CappedPermutationCount out{0, false};\n        for (const\
    \ auto& x : seq) {\n            const auto it = std::lower_bound(keys_.begin(),\
    \ keys_.end(), x, less_);\n            if (it == keys_.end() || less_(x, *it))\
    \ return std::nullopt;\n            const auto i = static_cast<Size>(it - keys_.begin());\n\
    \            if (!counts[i]) return std::nullopt;\n            for (Size j = 0;\
    \ !out.exceeds && j < i; ++j) {\n                if (!counts[j]) continue;\n \
    \               --counts[j];\n                const auto block = ways(counts,\
    \ cap - out.value);\n                ++counts[j];\n                out.value +=\
    \ block.value;\n                out.exceeds = block.exceeds;\n            }\n\
    \            --counts[i];\n        }\n        return out;\n    }\n};\n\n} // namespace\
    \ eez::daily\n"
  code: "#pragma once  // eez CP Library: https://github.com/28q/eezCPLibrary/blob/main/daily/algorithm/MultisetPermutation.hpp\n\
    // https://28q.github.io/eezCPLibrary/daily/algorithm/MultisetPermutation.hpp.html\n\
    #include <algorithm>\n#include <cstddef>\n#include <cstdint>\n#include <functional>\n\
    #include <limits>\n#include <numeric>\n#include <optional>\n#include <utility>\n\
    #include <vector>\n\nnamespace eez::daily {\n\nstruct CappedPermutationCount {\n\
    \    std::uint64_t value;\n    bool exceeds; // true iff the exact result is strictly\
    \ larger than the cap\n};\n\ntemplate<class T, class Less = std::less<T>>\nclass\
    \ MultisetPermutation {\n    using U = std::uint64_t;\n    using Size = std::size_t;\n\
    \    static constexpr U max = std::numeric_limits<U>::max();\n    Less less_;\n\
    \    std::vector<T> keys_;\n    std::vector<Size> counts_;\n    Size n_;\n\n \
    \   static CappedPermutationCount ways(const std::vector<Size>& counts, U cap)\
    \ {\n        if (!cap) return {0, true};\n        U result = 1;\n        Size\
    \ seen = 0;\n        for (const auto c : counts) {\n            const auto n =\
    \ seen + c, k = std::min(c, seen);\n            const auto limit = cap / result;\n\
    \            U comb = 1;\n            for (Size i = 1; i <= k; ++i) {\n      \
    \          const auto num = n - i + 1, g = std::gcd(num, i);\n               \
    \ // After cancellation, the remaining denominator divides the previous binomial.\n\
    \                comb /= i / g;\n                if (comb > limit / (num / g))\
    \ return {cap, true};\n                comb *= num / g;\n            }\n     \
    \       result *= comb;\n            seen = n;\n        }\n        return {result,\
    \ false};\n    }\n\npublic:\n    explicit MultisetPermutation(std::vector<T> pool,\
    \ Less less = {})\n        : less_(std::move(less)), n_(pool.size()) {\n     \
    \   std::sort(pool.begin(), pool.end(), less_);\n        for (auto&& x : pool)\
    \ {\n            if (keys_.empty() || less_(keys_.back(), x)) {\n            \
    \    keys_.push_back(std::move(x));\n                counts_.push_back(1);\n \
    \           } else ++counts_.back();\n        }\n    }\n\n    CappedPermutationCount\
    \ count(U cap = max) const { return ways(counts_, cap); }\n\n    std::optional<std::vector<T>>\
    \ kth(U k) const {\n        auto counts = counts_;\n        std::vector<T> out;\n\
    \        out.reserve(n_);\n        while (out.size() < n_) {\n            bool\
    \ found = false;\n            for (Size j = 0; j < keys_.size(); ++j) {\n    \
    \            if (!counts[j]) continue;\n                --counts[j];\n       \
    \         const auto block = ways(counts, k);\n                if (block.exceeds)\
    \ {\n                    out.push_back(keys_[j]);\n                    found =\
    \ true;\n                    break;\n                }\n                k -= block.value;\n\
    \                ++counts[j];\n            }\n            if (!found) return std::nullopt;\n\
    \        }\n        if (k) return std::nullopt; // empty pool also has exactly\
    \ one permutation\n        return out;\n    }\n\n    template<class Seq>\n   \
    \ std::optional<CappedPermutationCount> rank(const Seq& seq, U cap = max) const\
    \ {\n        if (seq.size() != n_) return std::nullopt;\n        auto counts =\
    \ counts_;\n        CappedPermutationCount out{0, false};\n        for (const\
    \ auto& x : seq) {\n            const auto it = std::lower_bound(keys_.begin(),\
    \ keys_.end(), x, less_);\n            if (it == keys_.end() || less_(x, *it))\
    \ return std::nullopt;\n            const auto i = static_cast<Size>(it - keys_.begin());\n\
    \            if (!counts[i]) return std::nullopt;\n            for (Size j = 0;\
    \ !out.exceeds && j < i; ++j) {\n                if (!counts[j]) continue;\n \
    \               --counts[j];\n                const auto block = ways(counts,\
    \ cap - out.value);\n                ++counts[j];\n                out.value +=\
    \ block.value;\n                out.exceeds = block.exceeds;\n            }\n\
    \            --counts[i];\n        }\n        return out;\n    }\n};\n\n} // namespace\
    \ eez::daily\n"
  dependsOn: []
  isVerificationFile: false
  path: daily/algorithm/MultisetPermutation.hpp
  requiredBy:
  - tests/daily_string_combinatorial.cpp
  timestamp: '2026-12-21 16:47:17+09:00'
  verificationStatus: LIBRARY_NO_TESTS
  verifiedWith: []
documentation_of: daily/algorithm/MultisetPermutation.hpp
layout: document
title: "\u91CD\u8907\u3092\u542B\u3080\u9806\u5217\u306E\u500B\u6570\u30FB\u9806\u4F4D\
  \u30FB\u9078\u629E"
---

## 問題

重複を含む値の多重集合に対して、区別できる順列の個数を求める。
さらに、辞書順で $k$ 番目の順列、または指定した順列の順位を求める。

## API

名前空間は `eez::daily`。

- `MultisetPermutation(pool, less={})`：多重集合を登録する。辞書順は狭義弱順序の `less` で決まります。等値はどちらも比較で先に来ないとき。同値な要素同士の交換は別の順列として数えません。復元では同値類に属するすべての位置に、その類の代表値を返します（出現数は変わりません）。
- `count(cap)`：個数と `cap` の小さい方を `value` に返す。厳密に `cap` を上回る場合だけ `exceeds` が真。
- `kth(k)`：0 始まりで $k$ 番目の順列。該当なしは `nullopt`。$k$ は `uint64_t` の最大値も指定できる。
- `rank(seq, cap)`：0 始まりの順位を `count` と同じ規則で返す。多重集合が異なる列には `nullopt`。上限を超えた後は候補の個数計算を止めますが、残りの要素が元の多重集合に一致するかは検査します。
- `cap` の既定値は `uint64_t` の最大値。空の多重集合には空列が 1 通りだけあります。`exceeds=false` なら `value=cap` でも厳密値が得られています。

~~~cpp
#include "daily/algorithm/MultisetPermutation.hpp"
#include <cassert>
#include <vector>
int main() {
    const eez::daily::MultisetPermutation p(std::vector{1, 1, 2});
    assert(p.count().value == 3);
    assert((p.kth(1) == std::vector{1, 2, 1}));
    auto rank = p.rank(std::vector{2, 1, 1}, 1);
    assert(rank && rank->value == 1 && rank->exceeds);
}
~~~

## 計算量

長さを $N$、異なる値の個数を $\sigma$ とする。
構築 $O(N\log N)$。個数は二項係数の積を上限で打ち切り、最悪 $O(N\log N)$。
順位・選択は、各位置で最大 $\sigma$ 個の候補を調べ、最悪 $O(N^2\sigma\log N)$。
順位・選択に必要な作業領域は出力を除き $O(\sigma)$。大きい列で多数の照会を行うための索引ではない。
