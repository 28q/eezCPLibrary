---
data:
  _extendedDependsOn: []
  _extendedRequiredBy:
  - icon: ':warning:'
    path: tests/daily_integer_and_sparse_tools.cpp
    title: tests/daily_integer_and_sparse_tools.cpp
  _extendedVerifiedWith:
  - icon: ':heavy_check_mark:'
    path: verify/verify-yosupo-math/yosupo-daily-packed-bit-product.test.cpp
    title: verify/verify-yosupo-math/yosupo-daily-packed-bit-product.test.cpp
  _isVerificationFailed: false
  _pathExtension: hpp
  _verificationStatusIcon: ':heavy_check_mark:'
  attributes:
    links:
    - https://28q.github.io/eezCPLibrary/daily/linear-algebra/PackedBitMatrixProduct.hpp.html
    - https://github.com/28q/eezCPLibrary/blob/main/daily/linear-algebra/PackedBitMatrixProduct.hpp
  bundledCode: "#line 2 \"daily/linear-algebra/PackedBitMatrixProduct.hpp\"\n// https://28q.github.io/eezCPLibrary/daily/linear-algebra/PackedBitMatrixProduct.hpp.html\n\
    #include <algorithm>\n#include <cstddef>\n#include <cstdint>\n#include <stdexcept>\n\
    #include <vector>\n\nnamespace eez::daily {\n\n// Dense F_2 matrix with a portable\
    \ block-table product.\nclass PackedBitMatrix {\n    using U=std::uint64_t;\n\
    \    std::size_t rows_,cols_,words_;\n    std::vector<U> data_;\n    void check(std::size_t\
    \ i,std::size_t j) const {\n        if(i>=rows_||j>=cols_)throw std::out_of_range(\"\
    bit matrix coordinate\");\n    }\npublic:\n    PackedBitMatrix(std::size_t rows,std::size_t\
    \ cols)\n        :rows_(rows),cols_(cols),words_(cols/64+(cols%64!=0)) {\n   \
    \     if(words_&&rows>data_.max_size()/words_)throw std::length_error(\"bit matrix\
    \ is too large\");\n        data_.resize(rows*words_);\n    }\n    std::size_t\
    \ rows() const{return rows_;}\n    std::size_t cols() const{return cols_;}\n \
    \   bool get(std::size_t i,std::size_t j) const{\n        check(i,j);return (data_[i*words_+j/64]>>(j%64))&1;\n\
    \    }\n    void set(std::size_t i,std::size_t j,bool value=true) {\n        check(i,j);\n\
    \        auto& w=data_[i*words_+j/64];\n        const U b=U{1}<<(j%64);\n    \
    \    if(value)w|=b;else w&=~b;\n    }\n    PackedBitMatrix multiply(const PackedBitMatrix&\
    \ b,unsigned block_bits=8) const {\n        if(cols_!=b.rows_)throw std::invalid_argument(\"\
    bit matrix product dimensions\");\n        if(!block_bits||block_bits>10)throw\
    \ std::invalid_argument(\"block_bits must be in [1,10]\");\n        PackedBitMatrix\
    \ c(rows_,b.cols_);\n        if(!rows_||!cols_||!c.words_)return c;\n        std::vector<U>\
    \ table;\n        const auto k=std::size_t{1}<<std::min<std::size_t>(block_bits,cols_);\n\
    \        if(c.words_>table.max_size()/k)throw std::length_error(\"bit product\
    \ work table too large\");\n        table.resize(k*c.words_);\n        for(std::size_t\
    \ first=0;first<cols_;){\n            const auto bits=std::min<std::size_t>(block_bits,cols_-first);\n\
    \            const auto masks=U{1}<<bits;\n            for(std::size_t j=0;j<bits;++j){\n\
    \                const auto power=std::size_t{1}<<j;\n                const auto*\
    \ row=b.data_.data()+(first+j)*c.words_;\n                for(std::size_t h=0;h<power;++h){\n\
    \                    const auto* from=table.data()+h*c.words_;\n             \
    \       auto* to=table.data()+(h+power)*c.words_;\n                    for(std::size_t\
    \ w=0;w<c.words_;++w)to[w]=from[w]^row[w];\n                }\n            }\n\
    \            const auto shift=first%64;\n            const auto w=first/64;\n\
    \            for(std::size_t i=0;i<rows_;++i){\n                U mask=data_[i*words_+w]>>shift;\n\
    \                if(shift+bits>64)mask|=data_[i*words_+w+1]<<(64-shift);\n   \
    \             mask&=masks-1;\n                if(!mask)continue;\n           \
    \     auto* to=c.data_.data()+i*c.words_;\n                const auto* from=table.data()+mask*c.words_;\n\
    \                for(std::size_t j=0;j<c.words_;++j)to[j]^=from[j];\n        \
    \    }\n            first+=bits;\n        }\n        return c;\n    }\n};\n\n\
    } // namespace eez::daily\n"
  code: "#pragma once  // eez CP Library: https://github.com/28q/eezCPLibrary/blob/main/daily/linear-algebra/PackedBitMatrixProduct.hpp\n\
    // https://28q.github.io/eezCPLibrary/daily/linear-algebra/PackedBitMatrixProduct.hpp.html\n\
    #include <algorithm>\n#include <cstddef>\n#include <cstdint>\n#include <stdexcept>\n\
    #include <vector>\n\nnamespace eez::daily {\n\n// Dense F_2 matrix with a portable\
    \ block-table product.\nclass PackedBitMatrix {\n    using U=std::uint64_t;\n\
    \    std::size_t rows_,cols_,words_;\n    std::vector<U> data_;\n    void check(std::size_t\
    \ i,std::size_t j) const {\n        if(i>=rows_||j>=cols_)throw std::out_of_range(\"\
    bit matrix coordinate\");\n    }\npublic:\n    PackedBitMatrix(std::size_t rows,std::size_t\
    \ cols)\n        :rows_(rows),cols_(cols),words_(cols/64+(cols%64!=0)) {\n   \
    \     if(words_&&rows>data_.max_size()/words_)throw std::length_error(\"bit matrix\
    \ is too large\");\n        data_.resize(rows*words_);\n    }\n    std::size_t\
    \ rows() const{return rows_;}\n    std::size_t cols() const{return cols_;}\n \
    \   bool get(std::size_t i,std::size_t j) const{\n        check(i,j);return (data_[i*words_+j/64]>>(j%64))&1;\n\
    \    }\n    void set(std::size_t i,std::size_t j,bool value=true) {\n        check(i,j);\n\
    \        auto& w=data_[i*words_+j/64];\n        const U b=U{1}<<(j%64);\n    \
    \    if(value)w|=b;else w&=~b;\n    }\n    PackedBitMatrix multiply(const PackedBitMatrix&\
    \ b,unsigned block_bits=8) const {\n        if(cols_!=b.rows_)throw std::invalid_argument(\"\
    bit matrix product dimensions\");\n        if(!block_bits||block_bits>10)throw\
    \ std::invalid_argument(\"block_bits must be in [1,10]\");\n        PackedBitMatrix\
    \ c(rows_,b.cols_);\n        if(!rows_||!cols_||!c.words_)return c;\n        std::vector<U>\
    \ table;\n        const auto k=std::size_t{1}<<std::min<std::size_t>(block_bits,cols_);\n\
    \        if(c.words_>table.max_size()/k)throw std::length_error(\"bit product\
    \ work table too large\");\n        table.resize(k*c.words_);\n        for(std::size_t\
    \ first=0;first<cols_;){\n            const auto bits=std::min<std::size_t>(block_bits,cols_-first);\n\
    \            const auto masks=U{1}<<bits;\n            for(std::size_t j=0;j<bits;++j){\n\
    \                const auto power=std::size_t{1}<<j;\n                const auto*\
    \ row=b.data_.data()+(first+j)*c.words_;\n                for(std::size_t h=0;h<power;++h){\n\
    \                    const auto* from=table.data()+h*c.words_;\n             \
    \       auto* to=table.data()+(h+power)*c.words_;\n                    for(std::size_t\
    \ w=0;w<c.words_;++w)to[w]=from[w]^row[w];\n                }\n            }\n\
    \            const auto shift=first%64;\n            const auto w=first/64;\n\
    \            for(std::size_t i=0;i<rows_;++i){\n                U mask=data_[i*words_+w]>>shift;\n\
    \                if(shift+bits>64)mask|=data_[i*words_+w+1]<<(64-shift);\n   \
    \             mask&=masks-1;\n                if(!mask)continue;\n           \
    \     auto* to=c.data_.data()+i*c.words_;\n                const auto* from=table.data()+mask*c.words_;\n\
    \                for(std::size_t j=0;j<c.words_;++j)to[j]^=from[j];\n        \
    \    }\n            first+=bits;\n        }\n        return c;\n    }\n};\n\n\
    } // namespace eez::daily\n"
  dependsOn: []
  isVerificationFile: false
  path: daily/linear-algebra/PackedBitMatrixProduct.hpp
  requiredBy:
  - tests/daily_integer_and_sparse_tools.cpp
  timestamp: '2026-12-21 16:47:17+09:00'
  verificationStatus: LIBRARY_ALL_AC
  verifiedWith:
  - verify/verify-yosupo-math/yosupo-daily-packed-bit-product.test.cpp
documentation_of: daily/linear-algebra/PackedBitMatrixProduct.hpp
layout: document
title: "\u30D3\u30C3\u30C8\u8A70\u3081\u3057\u305F\u4E8C\u5143\u884C\u5217\u306E\u7A4D"
---

$\mathbf F_2$ 上の2つの行列に対して、その積を求める。

## API

- `PackedBitMatrix(rows,cols)`：全要素を0で作る。`get(i,j)` と `set(i,j,value)` で読み書きする。
- `a.multiply(b,block_bits=8)`：排他的論理和を加算とする行列積。ブロック幅は1～10。
- 長方形や空の行列を扱う。サイズ不一致は例外。SIMD命令に依存しない。

## 計算量

$N\times M$ と $M\times K$ の積に対し、幅 $B$ の区間ごとに行の排他的論理和を表にする。$W=\lceil K/64\rceil$ として時間 $O((1+M/B)(N+2^B)W)$、作業表は $O(2^B W)$ ワード。

~~~cpp
#include "daily/linear-algebra/PackedBitMatrixProduct.hpp"
#include <cassert>
int main() {
    eez::daily::PackedBitMatrix a(1,3),b(3,1);
    a.set(0,0);a.set(0,1);a.set(0,2);b.set(0,0);b.set(1,0);
    auto c=a.multiply(b);
    assert(!c.get(0,0));
}
~~~
