---
data:
  _extendedDependsOn: []
  _extendedRequiredBy:
  - icon: ':warning:'
    path: tests/daily_mixed_radix_gray.cpp
    title: tests/daily_mixed_radix_gray.cpp
  _extendedVerifiedWith: []
  _isVerificationFailed: false
  _pathExtension: hpp
  _verificationStatusIcon: ':warning:'
  attributes:
    links:
    - https://28q.github.io/eezCPLibrary/daily/math/MixedRadixGrayCode.hpp.html
    - https://github.com/28q/eezCPLibrary/blob/main/daily/math/MixedRadixGrayCode.hpp
  bundledCode: "#line 2 \"daily/math/MixedRadixGrayCode.hpp\"\n// https://28q.github.io/eezCPLibrary/daily/math/MixedRadixGrayCode.hpp.html\n\
    #include <cstddef>\n#include <cstdint>\n#include <limits>\n#include <numeric>\n\
    #include <optional>\n#include <span>\n#include <stdexcept>\n#include <utility>\n\
    #include <vector>\n\nnamespace eez::daily {\n\nclass MixedRadixGrayCode {\n  \
    \  using U=std::uint64_t;\n    static constexpr U max=std::numeric_limits<U>::max();\n\
    \    std::vector<U> radices_;\n    std::vector<std::optional<U>> prefix_;\n\n\
    public:\n    struct Step { std::size_t index; U before,after; };\n\n    class\
    \ Cursor {\n        struct Axis { std::size_t index; U last; bool up; };\n   \
    \     std::vector<U> digits_;\n        std::vector<Axis> axes_;\n        std::vector<std::size_t>\
    \ focus_;\n\n        explicit Cursor(std::span<const U> radices):digits_(radices.size())\
    \ {\n            for (std::size_t i=0;i<radices.size();++i)\n                if\
    \ (radices[i]>1) axes_.push_back({i,radices[i]-1,true});\n            focus_.resize(axes_.size()+1);\n\
    \            std::iota(focus_.begin(),focus_.end(),std::size_t{0});\n        }\n\
    \        friend class MixedRadixGrayCode;\n\n    public:\n        const auto&\
    \ digits() const noexcept { return digits_; }\n\n        // The current all-zero\
    \ tuple is available before the first call to next().\n        std::optional<Step>\
    \ next() {\n            const auto j=focus_.front();\n            if (j==axes_.size())\
    \ return std::nullopt;\n            focus_.front()=0;\n            auto& axis=axes_[j];\n\
    \            auto& cell=digits_[axis.index];\n            const U old=cell;\n\
    \            if (axis.up) ++cell;\n            else --cell;\n            if (!cell||cell==axis.last)\
    \ {\n                axis.up=!axis.up;\n                focus_[j]=focus_[j+1];\n\
    \                focus_[j+1]=j+1;\n            }\n            return Step{axis.index,old,cell};\n\
    \        }\n    };\n\n    explicit MixedRadixGrayCode(std::vector<U> radices):radices_(std::move(radices))\
    \ {\n        prefix_.reserve(radices_.size()+1);\n        prefix_.push_back(1);\n\
    \        for (const auto r:radices_) {\n            if (!r) throw std::invalid_argument(\"\
    mixed radix must be positive\");\n            const auto p=prefix_.back();\n \
    \           if (p&&*p<=max/r) prefix_.push_back(*p*r);\n            else prefix_.push_back(std::nullopt);\n\
    \        }\n    }\n\n    const auto& radices() const noexcept { return radices_;\
    \ }\n    std::optional<U> size() const noexcept { return prefix_.back(); }\n \
    \   Cursor cursor() const { return Cursor(radices_); }\n\n    // Coordinate zero\
    \ is the fastest axis in the reflected order.\n    std::optional<std::vector<U>>\
    \ kth(U k) const {\n        if (size()&&k>=*size()) return std::nullopt;\n   \
    \     std::vector<U> digits(radices_.size());\n        for (std::size_t i=digits.size();i-->0;)\
    \ {\n            if (!prefix_[i]) continue; // This axis is still in its first\
    \ block.\n            const U stride=*prefix_[i];\n            const U digit=k/stride,position=k%stride;\n\
    \            digits[i]=digit;\n            k=digit%2?stride-1-position:position;\n\
    \        }\n        return digits;\n    }\n\n    // Empty if the tuple is invalid\
    \ or its rank is not representable in uint64_t.\n    std::optional<U> rank_of(std::span<const\
    \ U> digits) const {\n        if (digits.size()!=radices_.size()) return std::nullopt;\n\
    \        U rank=0;\n        for (std::size_t i=0;i<digits.size();++i) {\n    \
    \        const auto digit=digits[i];\n            if (digit>=radices_[i]) return\
    \ std::nullopt;\n            if (!digit) continue;\n            if (!prefix_[i])\
    \ return std::nullopt;\n            const U stride=*prefix_[i];\n            const\
    \ U position=digit%2?stride-1-rank:rank;\n            if (digit>(max-position)/stride)\
    \ return std::nullopt;\n            rank=digit*stride+position;\n        }\n \
    \       return rank;\n    }\n};\n\n} // namespace eez::daily\n"
  code: "#pragma once  // eez CP Library: https://github.com/28q/eezCPLibrary/blob/main/daily/math/MixedRadixGrayCode.hpp\n\
    // https://28q.github.io/eezCPLibrary/daily/math/MixedRadixGrayCode.hpp.html\n\
    #include <cstddef>\n#include <cstdint>\n#include <limits>\n#include <numeric>\n\
    #include <optional>\n#include <span>\n#include <stdexcept>\n#include <utility>\n\
    #include <vector>\n\nnamespace eez::daily {\n\nclass MixedRadixGrayCode {\n  \
    \  using U=std::uint64_t;\n    static constexpr U max=std::numeric_limits<U>::max();\n\
    \    std::vector<U> radices_;\n    std::vector<std::optional<U>> prefix_;\n\n\
    public:\n    struct Step { std::size_t index; U before,after; };\n\n    class\
    \ Cursor {\n        struct Axis { std::size_t index; U last; bool up; };\n   \
    \     std::vector<U> digits_;\n        std::vector<Axis> axes_;\n        std::vector<std::size_t>\
    \ focus_;\n\n        explicit Cursor(std::span<const U> radices):digits_(radices.size())\
    \ {\n            for (std::size_t i=0;i<radices.size();++i)\n                if\
    \ (radices[i]>1) axes_.push_back({i,radices[i]-1,true});\n            focus_.resize(axes_.size()+1);\n\
    \            std::iota(focus_.begin(),focus_.end(),std::size_t{0});\n        }\n\
    \        friend class MixedRadixGrayCode;\n\n    public:\n        const auto&\
    \ digits() const noexcept { return digits_; }\n\n        // The current all-zero\
    \ tuple is available before the first call to next().\n        std::optional<Step>\
    \ next() {\n            const auto j=focus_.front();\n            if (j==axes_.size())\
    \ return std::nullopt;\n            focus_.front()=0;\n            auto& axis=axes_[j];\n\
    \            auto& cell=digits_[axis.index];\n            const U old=cell;\n\
    \            if (axis.up) ++cell;\n            else --cell;\n            if (!cell||cell==axis.last)\
    \ {\n                axis.up=!axis.up;\n                focus_[j]=focus_[j+1];\n\
    \                focus_[j+1]=j+1;\n            }\n            return Step{axis.index,old,cell};\n\
    \        }\n    };\n\n    explicit MixedRadixGrayCode(std::vector<U> radices):radices_(std::move(radices))\
    \ {\n        prefix_.reserve(radices_.size()+1);\n        prefix_.push_back(1);\n\
    \        for (const auto r:radices_) {\n            if (!r) throw std::invalid_argument(\"\
    mixed radix must be positive\");\n            const auto p=prefix_.back();\n \
    \           if (p&&*p<=max/r) prefix_.push_back(*p*r);\n            else prefix_.push_back(std::nullopt);\n\
    \        }\n    }\n\n    const auto& radices() const noexcept { return radices_;\
    \ }\n    std::optional<U> size() const noexcept { return prefix_.back(); }\n \
    \   Cursor cursor() const { return Cursor(radices_); }\n\n    // Coordinate zero\
    \ is the fastest axis in the reflected order.\n    std::optional<std::vector<U>>\
    \ kth(U k) const {\n        if (size()&&k>=*size()) return std::nullopt;\n   \
    \     std::vector<U> digits(radices_.size());\n        for (std::size_t i=digits.size();i-->0;)\
    \ {\n            if (!prefix_[i]) continue; // This axis is still in its first\
    \ block.\n            const U stride=*prefix_[i];\n            const U digit=k/stride,position=k%stride;\n\
    \            digits[i]=digit;\n            k=digit%2?stride-1-position:position;\n\
    \        }\n        return digits;\n    }\n\n    // Empty if the tuple is invalid\
    \ or its rank is not representable in uint64_t.\n    std::optional<U> rank_of(std::span<const\
    \ U> digits) const {\n        if (digits.size()!=radices_.size()) return std::nullopt;\n\
    \        U rank=0;\n        for (std::size_t i=0;i<digits.size();++i) {\n    \
    \        const auto digit=digits[i];\n            if (digit>=radices_[i]) return\
    \ std::nullopt;\n            if (!digit) continue;\n            if (!prefix_[i])\
    \ return std::nullopt;\n            const U stride=*prefix_[i];\n            const\
    \ U position=digit%2?stride-1-rank:rank;\n            if (digit>(max-position)/stride)\
    \ return std::nullopt;\n            rank=digit*stride+position;\n        }\n \
    \       return rank;\n    }\n};\n\n} // namespace eez::daily\n"
  dependsOn: []
  isVerificationFile: false
  path: daily/math/MixedRadixGrayCode.hpp
  requiredBy:
  - tests/daily_mixed_radix_gray.cpp
  timestamp: '2026-12-21 16:47:17+09:00'
  verificationStatus: LIBRARY_NO_TESTS
  verifiedWith: []
documentation_of: daily/math/MixedRadixGrayCode.hpp
layout: document
title: "\u6DF7\u5408\u57FA\u6570\u306E Gray \u9806\u5217\u6319\u30FB\u9806\u4F4D"
---

## 問題

各座標の基数 \\(r_i>0\\) に対して、\\(0\le a_i<r_i\\) を満たす全タプルを列挙する。
隣り合うタプルでは一つの座標だけを 1 増減する。
同じ順序で、順位と指定順位のタプルも求める。

## API

- `MixedRadixGrayCode(radices)`: 基数列は uint64_t。ゼロ基数は std::invalid_argument。
  基数 1 の座標は常にゼロ。空の基数列には空タプル一つが対応する。
- `cursor()`: 全ゼロのタプルから始まる。`digits()` は内部の現在タプルへの const 参照。各タプルを保存するには、`next()` 前にコピーする。
  next() は次へ進み、変化した 0-indexed 座標 index と before/after を返す。
  完走後の `next()` は `std::nullopt` で、最後のタプルを保持する。
- `kth(k)` / `rank_of(digits)`: 0-indexed の反射 Gray 順の相互変換。
  不正なタプル・範囲外・uint64_t に収まらない順位なら std::nullopt。
  総個数が `uint64_t` を超えても、表現できる順位の `kth` は使用できる。総個数がちょうど $2^{64}$ のとき、`size()` は空でも $0$ から $2^{64}-1$ の全順位を指定できる。
- `size()`: 総個数が uint64_t に収まるなら返し、収まらなければ std::nullopt。
  カーソルの列挙は総個数を必要としない。`radices()` は構築に使った基数列への const 参照。

座標 0 が最も速く変化する。遅い座標を増やすたびに、それより速い座標の走査順が反転する。

## 計算量

座標数を \\(N\\) として、初期化と各順位変換は \\(O(N)\\)、保存領域は \\(O(N)\\)。
カーソルの next は、次に動く座標のポインタを端点で更新するため最悪 \\(O(1)\\)。
タプル全体のコピーには別に \\(O(N)\\) かかる。

## 使用例

~~~cpp
#include "daily/math/MixedRadixGrayCode.hpp"
#include <cassert>
int main() {
    const eez::daily::MixedRadixGrayCode code({2,3});
    auto cur=code.cursor();
    const auto s=cur.next();
    assert(s&&s->index==0&&s->before==0&&s->after==1);
    assert(code.kth(1)==cur.digits());
}
~~~
