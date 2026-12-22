---
data:
  _extendedDependsOn: []
  _extendedRequiredBy:
  - icon: ':warning:'
    path: tests/blocked_static_fold.cpp
    title: tests/blocked_static_fold.cpp
  _extendedVerifiedWith:
  - icon: ':heavy_check_mark:'
    path: verify/verify-yosupo-ds/blocked_static_fold.test.cpp
    title: verify/verify-yosupo-ds/blocked_static_fold.test.cpp
  _isVerificationFailed: false
  _pathExtension: hpp
  _verificationStatusIcon: ':heavy_check_mark:'
  attributes:
    links:
    - https://28q.github.io/eezCPLibrary/daily/data-structure/BlockedStaticFold.hpp.html
    - https://github.com/28q/eezCPLibrary/blob/main/daily/data-structure/BlockedStaticFold.hpp
  bundledCode: "#line 2 \"daily/data-structure/BlockedStaticFold.hpp\"\n// https://28q.github.io/eezCPLibrary/daily/data-structure/BlockedStaticFold.hpp.html\n\
    #include <algorithm>\n#include <bit>\n#include <cstddef>\n#include <optional>\n\
    #include <stdexcept>\n#include <utility>\n#include <vector>\n\nnamespace eez::daily\
    \ {\ntemplate<class T,class Op>\nclass BlockedStaticFold {\n    using S=std::size_t;\n\
    \    std::vector<T> a_,pre_,suf_,blocks_;\n    std::vector<std::vector<T>> table_;\n\
    \    [[no_unique_address]] Op op_;\n    S width_;\n\npublic:\n    explicit BlockedStaticFold(std::vector<T>\
    \ a,Op op,S block_size=32)\n        : a_(std::move(a)),pre_(a_),suf_(a_),op_(std::move(op)),width_(block_size)\
    \ {\n        if (!width_) throw std::invalid_argument(\"zero fold block size\"\
    );\n        for (S l=0;l<a_.size();) {\n            const S r=l+std::min(width_,a_.size()-l);\n\
    \            for (S i=l+1;i<r;++i) pre_[i]=op_(pre_[i-1],a_[i]);\n           \
    \ for (S i=r-1;i>l;--i) suf_[i-1]=op_(a_[i-1],suf_[i]);\n            blocks_.push_back(pre_[r-1]);\n\
    \            l=r;\n        }\n        const S n=blocks_.size();\n        for (S\
    \ half=1;half<n;) {\n            auto& row=table_.emplace_back(blocks_);\n   \
    \         for (S l=0;l<n;) {\n                const S m=l+std::min(half,n-l),\
    \ r=m+std::min(half,n-m);\n                for (S i=m-1;i>l;--i) row[i-1]=op_(blocks_[i-1],row[i]);\n\
    \                if (m<r) for (S i=m+1;i<r;++i) row[i]=op_(row[i-1],blocks_[i]);\n\
    \                l=r;\n            }\n            if (half>=n-half) break;\n \
    \           half*=2;\n        }\n    }\n\n    S size() const { return a_.size();\
    \ }\n\n    [[nodiscard]] std::optional<T> fold(S l,S r) const {\n        if (l>r\
    \ || r>size()) throw std::out_of_range(\"invalid static fold range\");\n     \
    \   if (l==r) return std::nullopt;\n        --r;\n        const S x=l/width_,\
    \ y=r/width_;\n        if (x==y) {\n            T acc=a_[l];\n            for\
    \ (S i=l+1;i<=r;++i) acc=op_(acc,a_[i]);\n            return acc;\n        }\n\
    \        if (y-x==1) return op_(suf_[l],pre_[r]);\n        const S i=x+1,j=y-1;\n\
    \        if (i==j) return op_(op_(suf_[l],blocks_[i]),pre_[r]);\n        const\
    \ auto& row=table_[std::bit_width(i^j)-1];\n        return op_(op_(suf_[l],op_(row[i],row[j])),pre_[r]);\n\
    \    }\n};\n} // namespace eez::daily\n"
  code: "#pragma once  // eez CP Library: https://github.com/28q/eezCPLibrary/blob/main/daily/data-structure/BlockedStaticFold.hpp\n\
    // https://28q.github.io/eezCPLibrary/daily/data-structure/BlockedStaticFold.hpp.html\n\
    #include <algorithm>\n#include <bit>\n#include <cstddef>\n#include <optional>\n\
    #include <stdexcept>\n#include <utility>\n#include <vector>\n\nnamespace eez::daily\
    \ {\ntemplate<class T,class Op>\nclass BlockedStaticFold {\n    using S=std::size_t;\n\
    \    std::vector<T> a_,pre_,suf_,blocks_;\n    std::vector<std::vector<T>> table_;\n\
    \    [[no_unique_address]] Op op_;\n    S width_;\n\npublic:\n    explicit BlockedStaticFold(std::vector<T>\
    \ a,Op op,S block_size=32)\n        : a_(std::move(a)),pre_(a_),suf_(a_),op_(std::move(op)),width_(block_size)\
    \ {\n        if (!width_) throw std::invalid_argument(\"zero fold block size\"\
    );\n        for (S l=0;l<a_.size();) {\n            const S r=l+std::min(width_,a_.size()-l);\n\
    \            for (S i=l+1;i<r;++i) pre_[i]=op_(pre_[i-1],a_[i]);\n           \
    \ for (S i=r-1;i>l;--i) suf_[i-1]=op_(a_[i-1],suf_[i]);\n            blocks_.push_back(pre_[r-1]);\n\
    \            l=r;\n        }\n        const S n=blocks_.size();\n        for (S\
    \ half=1;half<n;) {\n            auto& row=table_.emplace_back(blocks_);\n   \
    \         for (S l=0;l<n;) {\n                const S m=l+std::min(half,n-l),\
    \ r=m+std::min(half,n-m);\n                for (S i=m-1;i>l;--i) row[i-1]=op_(blocks_[i-1],row[i]);\n\
    \                if (m<r) for (S i=m+1;i<r;++i) row[i]=op_(row[i-1],blocks_[i]);\n\
    \                l=r;\n            }\n            if (half>=n-half) break;\n \
    \           half*=2;\n        }\n    }\n\n    S size() const { return a_.size();\
    \ }\n\n    [[nodiscard]] std::optional<T> fold(S l,S r) const {\n        if (l>r\
    \ || r>size()) throw std::out_of_range(\"invalid static fold range\");\n     \
    \   if (l==r) return std::nullopt;\n        --r;\n        const S x=l/width_,\
    \ y=r/width_;\n        if (x==y) {\n            T acc=a_[l];\n            for\
    \ (S i=l+1;i<=r;++i) acc=op_(acc,a_[i]);\n            return acc;\n        }\n\
    \        if (y-x==1) return op_(suf_[l],pre_[r]);\n        const S i=x+1,j=y-1;\n\
    \        if (i==j) return op_(op_(suf_[l],blocks_[i]),pre_[r]);\n        const\
    \ auto& row=table_[std::bit_width(i^j)-1];\n        return op_(op_(suf_[l],op_(row[i],row[j])),pre_[r]);\n\
    \    }\n};\n} // namespace eez::daily\n"
  dependsOn: []
  isVerificationFile: false
  path: daily/data-structure/BlockedStaticFold.hpp
  requiredBy:
  - tests/blocked_static_fold.cpp
  timestamp: '2026-12-21 16:47:17+09:00'
  verificationStatus: LIBRARY_ALL_AC
  verifiedWith:
  - verify/verify-yosupo-ds/blocked_static_fold.test.cpp
documentation_of: daily/data-structure/BlockedStaticFold.hpp
layout: document
title: "\u9759\u7684\u533A\u9593\u306E\u9806\u5E8F\u4ED8\u304D\u96C6\u7D04"
---

固定配列と半開区間に対し、要素を左から順に結合した値を求める。
演算には結合則だけが必要で、可換性・冪等性・単位元は不要。

## API

- `BlockedStaticFold(values,op,block_size=32)`：入力は `std::vector<T>`。
  値 T はコピー構築でき、演算の結果を代入できること。デフォルト構築は不要。op は const 呼び出し可能な二項演算。ビルド後は値を内部に所有し、元の配列を編集しても結果は変わらない。
  ブロック長は正であること。0 は `std::invalid_argument`。
- `size()`：要素数。`fold(l,r)`：半開区間の集約。空区間は `nullopt`、
  逆転や範囲外は `std::out_of_range`。長さ 0 の配列でも `fold(0,0)` は有効。

ブロック長 $B$、ブロック数 $K=\lceil N/B\rceil$ に対し、構築と領域は $O(N+K\log K)$（値の操作を定数時間とした場合）。$K=1$ では $O(N)$、空列では定数。
2・3・4 個以上のブロックにまたがる非空照会では、それぞれ演算を1・2・3回行う。
同じブロック内では照会区間長 $L$ に対して厳密に $L-1$ 回（非空の場合）。
演算そのものや値のコピーの費用は型に依存します。

```cpp
#include <cassert>
#include <functional>
#include <string>
#include <vector>
#include "daily/data-structure/BlockedStaticFold.hpp"
int main() {
    const eez::daily::BlockedStaticFold table(
        std::vector<std::string>{"a","b","c"}, std::plus<std::string>{}, 2);
    assert(table.fold(1,3) == "bc");
    assert(!table.fold(1,1));
}
```
