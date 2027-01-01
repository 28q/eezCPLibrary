---
data:
  _extendedDependsOn: []
  _extendedRequiredBy:
  - icon: ':warning:'
    path: daily/algorithm/FourDirectionPrescribedJumps.hpp
    title: "\u9577\u3055\u6307\u5B9A\u306E\u8DF3\u8E8D\u3092\u56DB\u65B9\u5411\u306B\
      \u5272\u308A\u632F\u308A\u76EE\u6A19\u5EA7\u6A19\u3078\u7740\u304F"
  - icon: ':warning:'
    path: tests/daily_exact_math.cpp
    title: tests/daily_exact_math.cpp
  - icon: ':warning:'
    path: tests/sequence_transport/batch2_06.cpp
    title: tests/sequence_transport/batch2_06.cpp
  - icon: ':warning:'
    path: tests/sequence_transport/official2_06.cpp
    title: tests/sequence_transport/official2_06.cpp
  _extendedVerifiedWith: []
  _isVerificationFailed: false
  _pathExtension: hpp
  _verificationStatusIcon: ':warning:'
  attributes:
    links:
    - https://28q.github.io/eezCPLibrary/daily/dp/BitsetSubsetSum.hpp.html
    - https://github.com/28q/eezCPLibrary/blob/main/daily/dp/BitsetSubsetSum.hpp
  bundledCode: "#line 2 \"daily/dp/BitsetSubsetSum.hpp\"\n// https://28q.github.io/eezCPLibrary/daily/dp/BitsetSubsetSum.hpp.html\n\
    \n#include <algorithm>\n#include <bit>\n#include <cstddef>\n#include <cstdint>\n\
    #include <limits>\n#include <optional>\n#include <stdexcept>\n#include <vector>\n\
    \nnamespace eez::daily {\n\nclass BitsetSubsetSum {\n    using U = std::uint64_t;\n\
    \    using Size = std::size_t;\n    struct Step { Size from, id; };\n    Size\
    \ limit_, count_ = 0;\n    std::vector<U> bits_;\n    std::vector<Step> via_;\n\
    \npublic:\n    explicit BitsetSubsetSum(Size limit, bool keep_witness = false)\n\
    \        : limit_(limit), bits_(limit / 64 + 1) {\n        if (keep_witness) {\n\
    \            if (limit >= via_.max_size()) throw std::length_error(\"subset-sum\
    \ witness table too large\");\n            via_.resize(limit + 1);\n        }\n\
    \        bits_[0] = 1;\n    }\n\n    Size limit() const { return limit_; }\n \
    \   bool possible(Size sum) const { return sum <= limit_ && (bits_[sum / 64] >>\
    \ (sum % 64) & 1); }\n\n    Size add(Size weight) {\n        if (count_ == std::numeric_limits<Size>::max())\
    \ throw std::length_error(\"too many weights\");\n        const auto id = count_++;\n\
    \        if (!weight || weight > limit_) return id;\n        const Size whole\
    \ = weight / 64, rem = weight % 64;\n        for (Size j = bits_.size(); j > whole;)\
    \ {\n            --j;\n            U shift = bits_[j - whole] << rem;\n      \
    \      if (rem && j > whole) shift |= bits_[j - whole - 1] >> (64 - rem);\n  \
    \          if (j + 1 == bits_.size()) shift &= ~U{0} >> (63 - limit_ % 64);\n\
    \            if (!via_.empty()) for (U x = shift & ~bits_[j]; x; x &= x - 1) {\n\
    \                const Size sum = 64 * j + std::countr_zero(x);\n            \
    \    via_[sum] = {sum - weight, id};\n            }\n            bits_[j] |= shift;\n\
    \        }\n        return id;\n    }\n\n    std::optional<std::vector<Size>>\
    \ witness(Size sum) const {\n        if (via_.empty()) throw std::logic_error(\"\
    witness storage is disabled\");\n        if (!possible(sum)) return std::nullopt;\n\
    \        std::vector<Size> ids;\n        while (sum) {\n            ids.push_back(via_[sum].id);\n\
    \            sum = via_[sum].from;\n        }\n        // Each predecessor existed\
    \ before its successor's item was inserted.\n        std::reverse(ids.begin(),\
    \ ids.end());\n        return ids;\n    }\n};\n\n}  // namespace eez::daily\n"
  code: "#pragma once  // eez CP Library: https://github.com/28q/eezCPLibrary/blob/main/daily/dp/BitsetSubsetSum.hpp\n\
    // https://28q.github.io/eezCPLibrary/daily/dp/BitsetSubsetSum.hpp.html\n\n#include\
    \ <algorithm>\n#include <bit>\n#include <cstddef>\n#include <cstdint>\n#include\
    \ <limits>\n#include <optional>\n#include <stdexcept>\n#include <vector>\n\nnamespace\
    \ eez::daily {\n\nclass BitsetSubsetSum {\n    using U = std::uint64_t;\n    using\
    \ Size = std::size_t;\n    struct Step { Size from, id; };\n    Size limit_, count_\
    \ = 0;\n    std::vector<U> bits_;\n    std::vector<Step> via_;\n\npublic:\n  \
    \  explicit BitsetSubsetSum(Size limit, bool keep_witness = false)\n        :\
    \ limit_(limit), bits_(limit / 64 + 1) {\n        if (keep_witness) {\n      \
    \      if (limit >= via_.max_size()) throw std::length_error(\"subset-sum witness\
    \ table too large\");\n            via_.resize(limit + 1);\n        }\n      \
    \  bits_[0] = 1;\n    }\n\n    Size limit() const { return limit_; }\n    bool\
    \ possible(Size sum) const { return sum <= limit_ && (bits_[sum / 64] >> (sum\
    \ % 64) & 1); }\n\n    Size add(Size weight) {\n        if (count_ == std::numeric_limits<Size>::max())\
    \ throw std::length_error(\"too many weights\");\n        const auto id = count_++;\n\
    \        if (!weight || weight > limit_) return id;\n        const Size whole\
    \ = weight / 64, rem = weight % 64;\n        for (Size j = bits_.size(); j > whole;)\
    \ {\n            --j;\n            U shift = bits_[j - whole] << rem;\n      \
    \      if (rem && j > whole) shift |= bits_[j - whole - 1] >> (64 - rem);\n  \
    \          if (j + 1 == bits_.size()) shift &= ~U{0} >> (63 - limit_ % 64);\n\
    \            if (!via_.empty()) for (U x = shift & ~bits_[j]; x; x &= x - 1) {\n\
    \                const Size sum = 64 * j + std::countr_zero(x);\n            \
    \    via_[sum] = {sum - weight, id};\n            }\n            bits_[j] |= shift;\n\
    \        }\n        return id;\n    }\n\n    std::optional<std::vector<Size>>\
    \ witness(Size sum) const {\n        if (via_.empty()) throw std::logic_error(\"\
    witness storage is disabled\");\n        if (!possible(sum)) return std::nullopt;\n\
    \        std::vector<Size> ids;\n        while (sum) {\n            ids.push_back(via_[sum].id);\n\
    \            sum = via_[sum].from;\n        }\n        // Each predecessor existed\
    \ before its successor's item was inserted.\n        std::reverse(ids.begin(),\
    \ ids.end());\n        return ids;\n    }\n};\n\n}  // namespace eez::daily\n"
  dependsOn: []
  isVerificationFile: false
  path: daily/dp/BitsetSubsetSum.hpp
  requiredBy:
  - tests/daily_exact_math.cpp
  - tests/sequence_transport/official2_06.cpp
  - tests/sequence_transport/batch2_06.cpp
  - daily/algorithm/FourDirectionPrescribedJumps.hpp
  timestamp: '2026-12-21 16:47:17+09:00'
  verificationStatus: LIBRARY_NO_TESTS
  verifiedWith: []
documentation_of: daily/dp/BitsetSubsetSum.hpp
layout: document
title: "\u30D3\u30C3\u30C8\u96C6\u5408\u3092\u4F7F\u3063\u305F\u90E8\u5206\u548C"
---

非負整数の品物が追加されるとき、各品物を高々1回使って、指定した合計を作れるか求める。
合計の上限 $S$ を指定し、必要なら選んだ品物も復元する。

## API

- `BitsetSubsetSum(S,keep_witness=false)`：追跡する合計を $[0,S]$ に制限する。構築時の上限は `limit()` で確認できる。上限・品物の重さ・照会の和の型は `std::size_t`。
  初期状態では空集合で $0$ のみを作れる。
- `add(weight)`：品物を1つ追加し、0始まりの番号を返す。
  $weight=0$ や $weight>S$ の場合も番号は進む。
- `possible(sum)`：到達可否。$sum>S$ は偽。
- `witness(sum)`：到達できれば品物番号の昇順列、できなければ `std::nullopt`。
  $sum=0$ では空列。復元を有効にしなかった場合は $sum=0$ でも `std::logic_error`。復元は一例で、最小品物数などを保証しない。後から復元を有効にはできない。

## 計算量

ビット表を $B=1+\lfloor S/64\rfloor$ ワードとする。追加1回あたり高々 $O(B)$ 回のワード演算（重さ0または上限超えは定数時間）。可否照会は $O(1)$。
復元を有効にすると、新しく到達した合計ごとに $O(1)$ を追加で使う（全追加を通じて合計 $O(S)$）。
復元の補助表は $S+1$ 要素。復元時間は出力する品物数に比例し、空結果は定数時間。

~~~cpp
#include <cassert>
#include "daily/dp/BitsetSubsetSum.hpp"
int main() {
    eez::daily::BitsetSubsetSum dp(100, true);
    dp.add(60);
    dp.add(15);
    dp.add(44);
    assert(dp.possible(75) && !dp.possible(90));
    assert((*dp.witness(75) == std::vector<std::size_t>{0,1}));
}
~~~
