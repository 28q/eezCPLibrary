---
data:
  _extendedDependsOn: []
  _extendedRequiredBy:
  - icon: ':warning:'
    path: daily/math/BinaryFieldAffinePlan.hpp
    title: "\u4E8C\u5143\u62E1\u5927\u4F53\u306E\u7DDA\u5F62\u5316\u591A\u9805\u5F0F\
      \u3068\u9006\u50CF"
  - icon: ':warning:'
    path: tests/binary_field_affine_plan.cpp
    title: tests/binary_field_affine_plan.cpp
  - icon: ':warning:'
    path: tests/daily_affine_xor_map.cpp
    title: tests/daily_affine_xor_map.cpp
  _extendedVerifiedWith: []
  _isVerificationFailed: false
  _pathExtension: hpp
  _verificationStatusIcon: ':warning:'
  attributes:
    links:
    - https://28q.github.io/eezCPLibrary/daily/linear-algebra/AffineXorMap.hpp.html
    - https://github.com/28q/eezCPLibrary/blob/main/daily/linear-algebra/AffineXorMap.hpp
  bundledCode: "#line 2 \"daily/linear-algebra/AffineXorMap.hpp\"\n// https://28q.github.io/eezCPLibrary/daily/linear-algebra/AffineXorMap.hpp.html\n\
    #include <array>\n#include <bit>\n#include <cstddef>\n#include <cstdint>\n#include\
    \ <optional>\n#include <stdexcept>\n#include <utility>\n#include <vector>\n\n\
    namespace eez::daily {\n\nclass AffineXorMap {\n    using U=std::uint64_t;\n \
    \   std::vector<U> columns_;\n    U offset_;\n\n    bool fits(U x) const noexcept\
    \ { return width()==64||(x>>width())==0; }\n    U linear(U x) const noexcept {\n\
    \        U y=0;\n        for (;x;x&=x-1) y^=columns_[std::countr_zero(x)];\n \
    \       return y;\n    }\n\n    struct Reduction {\n        std::array<U,64> pivot{},source{};\n\
    \        std::size_t rank=0;\n    };\n\n    Reduction reduce() const noexcept\
    \ {\n        Reduction r;\n        for (std::size_t i=0;i<width();++i) {\n   \
    \         U x=columns_[i],witness=U{1}<<i;\n            while (x) {\n        \
    \        const auto p=std::bit_width(x)-1;\n                if (r.pivot[p]) {\
    \ x^=r.pivot[p];witness^=r.source[p]; }\n                else { r.pivot[p]=x;r.source[p]=witness;++r.rank;break;\
    \ }\n            }\n        }\n        return r;\n    }\n\npublic:\n    // columns[i]\
    \ is the image of the i-th one-hot bit under the linear part.\n    explicit AffineXorMap(std::vector<U>\
    \ columns,U offset=0):\n        columns_(std::move(columns)),offset_(offset) {\n\
    \        if (width()>64||!fits(offset_)) throw std::invalid_argument(\"invalid\
    \ XOR map width or offset\");\n        for (const auto x:columns_) if (!fits(x))\
    \ throw std::invalid_argument(\"XOR map column outside width\");\n    }\n\n  \
    \  static AffineXorMap identity(std::size_t width) {\n        if (width>64) throw\
    \ std::invalid_argument(\"invalid XOR map width\");\n        std::vector<U> images(width);\n\
    \        for (std::size_t i=0;i<width;++i) images[i]=U{1}<<i;\n        return\
    \ AffineXorMap(std::move(images));\n    }\n\n    std::size_t width() const noexcept\
    \ { return columns_.size(); }\n    U offset() const noexcept { return offset_;\
    \ }\n    const auto& columns() const noexcept { return columns_; }\n\n    U apply(U\
    \ x) const {\n        if (!fits(x)) throw std::out_of_range(\"XOR map argument\
    \ outside width\");\n        return linear(x)^offset_;\n    }\n\n    // this.compose(inner).apply(x)\
    \ == this->apply(inner.apply(x)).\n    AffineXorMap compose(const AffineXorMap&\
    \ inner) const {\n        if (width()!=inner.width()) throw std::invalid_argument(\"\
    XOR map widths differ\");\n        std::vector<U> images;\n        images.reserve(width());\n\
    \        for (const auto x:inner.columns_) images.push_back(linear(x));\n    \
    \    return AffineXorMap(std::move(images),linear(inner.offset_)^offset_);\n \
    \   }\n\n    AffineXorMap power(U k) const {\n        auto result=identity(width()),base=*this;\n\
    \        while (k) {\n            if (k&1) result=result.compose(base);\n    \
    \        k>>=1;\n            if (k) base=base.compose(base);\n        }\n    \
    \    return result;\n    }\n\n    std::size_t rank() const noexcept { return reduce().rank;\
    \ }\n\n    std::optional<AffineXorMap> inverse() const {\n        const auto r=reduce();\n\
    \        if (r.rank!=width()) return std::nullopt;\n        std::vector<U> images(width());\n\
    \        for (std::size_t i=0;i<width();++i) {\n            U x=U{1}<<i;\n   \
    \         while (x) {\n                const auto p=std::bit_width(x)-1;\n   \
    \             x^=r.pivot[p];\n                images[i]^=r.source[p];\n      \
    \      }\n        }\n        AffineXorMap inv(std::move(images));\n        inv.offset_=inv.linear(offset_);\n\
    \        return inv;\n    }\n};\n\n} // namespace eez::daily\n"
  code: "#pragma once  // eez CP Library: https://github.com/28q/eezCPLibrary/blob/main/daily/linear-algebra/AffineXorMap.hpp\n\
    // https://28q.github.io/eezCPLibrary/daily/linear-algebra/AffineXorMap.hpp.html\n\
    #include <array>\n#include <bit>\n#include <cstddef>\n#include <cstdint>\n#include\
    \ <optional>\n#include <stdexcept>\n#include <utility>\n#include <vector>\n\n\
    namespace eez::daily {\n\nclass AffineXorMap {\n    using U=std::uint64_t;\n \
    \   std::vector<U> columns_;\n    U offset_;\n\n    bool fits(U x) const noexcept\
    \ { return width()==64||(x>>width())==0; }\n    U linear(U x) const noexcept {\n\
    \        U y=0;\n        for (;x;x&=x-1) y^=columns_[std::countr_zero(x)];\n \
    \       return y;\n    }\n\n    struct Reduction {\n        std::array<U,64> pivot{},source{};\n\
    \        std::size_t rank=0;\n    };\n\n    Reduction reduce() const noexcept\
    \ {\n        Reduction r;\n        for (std::size_t i=0;i<width();++i) {\n   \
    \         U x=columns_[i],witness=U{1}<<i;\n            while (x) {\n        \
    \        const auto p=std::bit_width(x)-1;\n                if (r.pivot[p]) {\
    \ x^=r.pivot[p];witness^=r.source[p]; }\n                else { r.pivot[p]=x;r.source[p]=witness;++r.rank;break;\
    \ }\n            }\n        }\n        return r;\n    }\n\npublic:\n    // columns[i]\
    \ is the image of the i-th one-hot bit under the linear part.\n    explicit AffineXorMap(std::vector<U>\
    \ columns,U offset=0):\n        columns_(std::move(columns)),offset_(offset) {\n\
    \        if (width()>64||!fits(offset_)) throw std::invalid_argument(\"invalid\
    \ XOR map width or offset\");\n        for (const auto x:columns_) if (!fits(x))\
    \ throw std::invalid_argument(\"XOR map column outside width\");\n    }\n\n  \
    \  static AffineXorMap identity(std::size_t width) {\n        if (width>64) throw\
    \ std::invalid_argument(\"invalid XOR map width\");\n        std::vector<U> images(width);\n\
    \        for (std::size_t i=0;i<width;++i) images[i]=U{1}<<i;\n        return\
    \ AffineXorMap(std::move(images));\n    }\n\n    std::size_t width() const noexcept\
    \ { return columns_.size(); }\n    U offset() const noexcept { return offset_;\
    \ }\n    const auto& columns() const noexcept { return columns_; }\n\n    U apply(U\
    \ x) const {\n        if (!fits(x)) throw std::out_of_range(\"XOR map argument\
    \ outside width\");\n        return linear(x)^offset_;\n    }\n\n    // this.compose(inner).apply(x)\
    \ == this->apply(inner.apply(x)).\n    AffineXorMap compose(const AffineXorMap&\
    \ inner) const {\n        if (width()!=inner.width()) throw std::invalid_argument(\"\
    XOR map widths differ\");\n        std::vector<U> images;\n        images.reserve(width());\n\
    \        for (const auto x:inner.columns_) images.push_back(linear(x));\n    \
    \    return AffineXorMap(std::move(images),linear(inner.offset_)^offset_);\n \
    \   }\n\n    AffineXorMap power(U k) const {\n        auto result=identity(width()),base=*this;\n\
    \        while (k) {\n            if (k&1) result=result.compose(base);\n    \
    \        k>>=1;\n            if (k) base=base.compose(base);\n        }\n    \
    \    return result;\n    }\n\n    std::size_t rank() const noexcept { return reduce().rank;\
    \ }\n\n    std::optional<AffineXorMap> inverse() const {\n        const auto r=reduce();\n\
    \        if (r.rank!=width()) return std::nullopt;\n        std::vector<U> images(width());\n\
    \        for (std::size_t i=0;i<width();++i) {\n            U x=U{1}<<i;\n   \
    \         while (x) {\n                const auto p=std::bit_width(x)-1;\n   \
    \             x^=r.pivot[p];\n                images[i]^=r.source[p];\n      \
    \      }\n        }\n        AffineXorMap inv(std::move(images));\n        inv.offset_=inv.linear(offset_);\n\
    \        return inv;\n    }\n};\n\n} // namespace eez::daily\n"
  dependsOn: []
  isVerificationFile: false
  path: daily/linear-algebra/AffineXorMap.hpp
  requiredBy:
  - tests/daily_affine_xor_map.cpp
  - tests/binary_field_affine_plan.cpp
  - daily/math/BinaryFieldAffinePlan.hpp
  timestamp: '2026-12-21 16:47:17+09:00'
  verificationStatus: LIBRARY_NO_TESTS
  verifiedWith: []
documentation_of: daily/linear-algebra/AffineXorMap.hpp
layout: document
title: "\u30D3\u30C3\u30C8\u5217\u4E0A\u306E\u30A2\u30D5\u30A3\u30F3 XOR \u5199\u50CF"
---

## 問題

固定幅のビット列に対して、XOR 線形写像の後に固定マスクを XOR する写像が与えられる。
写像の適用、合成、多数回の反復、または逆写像を求める。

## API

- `AffineXorMap(columns,offset=0)`: columns[i] は線形部による第 i 単位ビットの像。
  幅は列数で 0〜64。列と offset はその幅に収まる uint64_t。
- `identity(width)` / `apply(x)`: 恒等写像と適用。引数の上位に範囲外ビットがあれば std::out_of_range。
- `outer.compose(inner)`: 先に inner、次に outer を適用する。幅の不一致は std::invalid_argument。
- `power(k)`: 同じ写像を uint64_t の k 回繰り返す。k=0 は恒等写像。
- `rank()` / `inverse()`: 線形部の階数とアフィン写像全体の逆。全階数でなければ std::nullopt。
- `columns()` / `offset()` / `width()`: 線形部の各列、加算マスク、幅を返す。

## 計算量

幅を \\(W\\) とすると、適用は \\(O(W)\\) ワード演算、合成・階数・逆は \\(O(W^2)\\)。
$k>0$ の反復写像は、$k$ のビット長を $B$ とすると二分累乗で $O(W^2B)$ 時間。$k=0$ は恒等写像を初期化するだけ。
保存領域は \\(O(W)\\) 語。逆写像で使う掃き出しは uint64_t 二列の XOR で行う。

## 使用例

~~~cpp
#include "daily/linear-algebra/AffineXorMap.hpp"
#include <cassert>
int main() {
    const eez::daily::AffineXorMap step({2,1},1); // 交換して下位ビットを反転
    assert(step.power(2).apply(0)==3);
    assert(step.power(4).apply(2)==2);
    assert(step.inverse()->apply(step.apply(3))==3);
}
~~~
