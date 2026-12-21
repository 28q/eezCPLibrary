---
data:
  _extendedDependsOn: []
  _extendedRequiredBy:
  - icon: ':warning:'
    path: tests/daily_sparse_and_polynomial.cpp
    title: tests/daily_sparse_and_polynomial.cpp
  _extendedVerifiedWith: []
  _isVerificationFailed: false
  _pathExtension: hpp
  _verificationStatusIcon: ':warning:'
  attributes:
    links:
    - https://28q.github.io/eezCPLibrary/daily/linear-algebra/SparseMatrix.hpp.html
    - https://github.com/28q/eezCPLibrary/blob/main/daily/linear-algebra/SparseMatrix.hpp
  bundledCode: "#line 2 \"daily/linear-algebra/SparseMatrix.hpp\"\n// https://28q.github.io/eezCPLibrary/daily/linear-algebra/SparseMatrix.hpp.html\n\
    #include <algorithm>\n#include <cstddef>\n#include <limits>\n#include <numeric>\n\
    #include <tuple>\n#include <span>\n#include <stdexcept>\n#include <utility>\n\
    #include <vector>\n\nnamespace eez::daily {\n\ntemplate<class T>\nclass SparseMatrix\
    \ {\npublic:\n    struct Entry { std::size_t row, col; T value; };\n    struct\
    \ Cell { std::size_t col; T value; };\nprivate:\n    std::size_t cols_;\n    std::vector<std::size_t>\
    \ offsets_;\n    std::vector<Cell> cells_;\n    static std::size_t offset_count(std::size_t\
    \ rows) {\n        if(rows==std::numeric_limits<std::size_t>::max())\n       \
    \     throw std::length_error(\"CSR row offsets overflow\");\n        return rows+1;\n\
    \    }\n    SparseMatrix(std::size_t rows,std::size_t cols)\n        : cols_(cols),offsets_(offset_count(rows))\
    \ {}\npublic:\n    // Duplicate coordinates are folded in input order; explicit\
    \ zeros may remain.\n    template<class Add>\n    SparseMatrix(std::size_t rows,std::size_t\
    \ cols,std::vector<Entry> entries,Add add)\n        : SparseMatrix(rows,cols)\
    \ {\n        for(const auto& e:entries)\n            if(e.row>=rows||e.col>=cols)\
    \ throw std::out_of_range(\"CSR entry\");\n        std::vector<std::size_t> order(entries.size());\n\
    \        std::iota(order.begin(),order.end(),std::size_t{0});\n        std::sort(order.begin(),order.end(),[&](std::size_t\
    \ i,std::size_t j){\n            return std::tuple{entries[i].row,entries[i].col,i}<\n\
    \                   std::tuple{entries[j].row,entries[j].col,j};\n        });\n\
    \        std::size_t i=0;\n        for(std::size_t r=0;r<rows;++r){\n        \
    \    while(i<order.size()&&entries[order[i]].row==r){\n                auto& e=entries[order[i]];\n\
    \                auto j=i+1;\n                while(j<order.size()&&entries[order[j]].row==r&&entries[order[j]].col==e.col){\n\
    \                    e.value=add(e.value,entries[order[j]].value);\n         \
    \           ++j;\n                }\n                cells_.push_back({e.col,std::move(e.value)});\n\
    \                i=j;\n            }\n            offsets_[r+1]=cells_.size();\n\
    \        }\n    }\n    std::size_t rows() const { return offsets_.size()-1; }\n\
    \    std::size_t cols() const { return cols_; }\n    std::size_t stored() const\
    \ { return cells_.size(); }\n    std::span<const Cell> row(std::size_t r) const\
    \ {\n        if(r>=rows()) throw std::out_of_range(\"CSR row\");\n        return\
    \ std::span<const Cell>(cells_).subspan(offsets_[r],offsets_[r+1]-offsets_[r]);\n\
    \    }\n    SparseMatrix transpose() const {\n        SparseMatrix t(cols_,rows());\n\
    \        for(const auto& cell:cells_) ++t.offsets_[cell.col+1];\n        for(std::size_t\
    \ i=1;i<t.offsets_.size();++i) t.offsets_[i]+=t.offsets_[i-1];\n        auto next=t.offsets_;\n\
    \        std::vector<std::pair<std::size_t,std::size_t>> permutation(cells_.size());\n\
    \        for(std::size_t i=0;i<rows();++i)\n            for(std::size_t k=offsets_[i];k<offsets_[i+1];++k)\n\
    \                permutation[next[cells_[k].col]++]={i,k};\n        t.cells_.reserve(cells_.size());\n\
    \        for(const auto& [i,k]:permutation) t.cells_.push_back({i,cells_[k].value});\n\
    \        return t;\n    }\n    template<class Add,class Mul>\n    std::vector<T>\
    \ multiply(std::span<const T> x,const T& zero,Add add,Mul mul) const {\n     \
    \   if(x.size()!=cols_) throw std::invalid_argument(\"CSR vector shape\");\n \
    \       std::vector<T> result(rows(),zero);\n        for(std::size_t i=0;i<rows();++i)\n\
    \            for(const auto& [j,v]:row(i)) result[i]=add(result[i],mul(v,x[j]));\n\
    \        return result;\n    }\n    template<class Add,class Mul>\n    std::vector<T>\
    \ left_multiply(std::span<const T> x,const T& zero,Add add,Mul mul) const {\n\
    \        if(x.size()!=rows()) throw std::invalid_argument(\"CSR vector shape\"\
    );\n        std::vector<T> result(cols_,zero);\n        for(std::size_t i=0;i<rows();++i)\n\
    \            for(const auto& [j,v]:row(i)) result[j]=add(result[j],mul(x[i],v));\n\
    \        return result;\n    }\n};\n\n} // namespace eez::daily\n"
  code: "#pragma once  // eez CP Library: https://github.com/28q/eezCPLibrary/blob/main/daily/linear-algebra/SparseMatrix.hpp\n\
    // https://28q.github.io/eezCPLibrary/daily/linear-algebra/SparseMatrix.hpp.html\n\
    #include <algorithm>\n#include <cstddef>\n#include <limits>\n#include <numeric>\n\
    #include <tuple>\n#include <span>\n#include <stdexcept>\n#include <utility>\n\
    #include <vector>\n\nnamespace eez::daily {\n\ntemplate<class T>\nclass SparseMatrix\
    \ {\npublic:\n    struct Entry { std::size_t row, col; T value; };\n    struct\
    \ Cell { std::size_t col; T value; };\nprivate:\n    std::size_t cols_;\n    std::vector<std::size_t>\
    \ offsets_;\n    std::vector<Cell> cells_;\n    static std::size_t offset_count(std::size_t\
    \ rows) {\n        if(rows==std::numeric_limits<std::size_t>::max())\n       \
    \     throw std::length_error(\"CSR row offsets overflow\");\n        return rows+1;\n\
    \    }\n    SparseMatrix(std::size_t rows,std::size_t cols)\n        : cols_(cols),offsets_(offset_count(rows))\
    \ {}\npublic:\n    // Duplicate coordinates are folded in input order; explicit\
    \ zeros may remain.\n    template<class Add>\n    SparseMatrix(std::size_t rows,std::size_t\
    \ cols,std::vector<Entry> entries,Add add)\n        : SparseMatrix(rows,cols)\
    \ {\n        for(const auto& e:entries)\n            if(e.row>=rows||e.col>=cols)\
    \ throw std::out_of_range(\"CSR entry\");\n        std::vector<std::size_t> order(entries.size());\n\
    \        std::iota(order.begin(),order.end(),std::size_t{0});\n        std::sort(order.begin(),order.end(),[&](std::size_t\
    \ i,std::size_t j){\n            return std::tuple{entries[i].row,entries[i].col,i}<\n\
    \                   std::tuple{entries[j].row,entries[j].col,j};\n        });\n\
    \        std::size_t i=0;\n        for(std::size_t r=0;r<rows;++r){\n        \
    \    while(i<order.size()&&entries[order[i]].row==r){\n                auto& e=entries[order[i]];\n\
    \                auto j=i+1;\n                while(j<order.size()&&entries[order[j]].row==r&&entries[order[j]].col==e.col){\n\
    \                    e.value=add(e.value,entries[order[j]].value);\n         \
    \           ++j;\n                }\n                cells_.push_back({e.col,std::move(e.value)});\n\
    \                i=j;\n            }\n            offsets_[r+1]=cells_.size();\n\
    \        }\n    }\n    std::size_t rows() const { return offsets_.size()-1; }\n\
    \    std::size_t cols() const { return cols_; }\n    std::size_t stored() const\
    \ { return cells_.size(); }\n    std::span<const Cell> row(std::size_t r) const\
    \ {\n        if(r>=rows()) throw std::out_of_range(\"CSR row\");\n        return\
    \ std::span<const Cell>(cells_).subspan(offsets_[r],offsets_[r+1]-offsets_[r]);\n\
    \    }\n    SparseMatrix transpose() const {\n        SparseMatrix t(cols_,rows());\n\
    \        for(const auto& cell:cells_) ++t.offsets_[cell.col+1];\n        for(std::size_t\
    \ i=1;i<t.offsets_.size();++i) t.offsets_[i]+=t.offsets_[i-1];\n        auto next=t.offsets_;\n\
    \        std::vector<std::pair<std::size_t,std::size_t>> permutation(cells_.size());\n\
    \        for(std::size_t i=0;i<rows();++i)\n            for(std::size_t k=offsets_[i];k<offsets_[i+1];++k)\n\
    \                permutation[next[cells_[k].col]++]={i,k};\n        t.cells_.reserve(cells_.size());\n\
    \        for(const auto& [i,k]:permutation) t.cells_.push_back({i,cells_[k].value});\n\
    \        return t;\n    }\n    template<class Add,class Mul>\n    std::vector<T>\
    \ multiply(std::span<const T> x,const T& zero,Add add,Mul mul) const {\n     \
    \   if(x.size()!=cols_) throw std::invalid_argument(\"CSR vector shape\");\n \
    \       std::vector<T> result(rows(),zero);\n        for(std::size_t i=0;i<rows();++i)\n\
    \            for(const auto& [j,v]:row(i)) result[i]=add(result[i],mul(v,x[j]));\n\
    \        return result;\n    }\n    template<class Add,class Mul>\n    std::vector<T>\
    \ left_multiply(std::span<const T> x,const T& zero,Add add,Mul mul) const {\n\
    \        if(x.size()!=rows()) throw std::invalid_argument(\"CSR vector shape\"\
    );\n        std::vector<T> result(cols_,zero);\n        for(std::size_t i=0;i<rows();++i)\n\
    \            for(const auto& [j,v]:row(i)) result[j]=add(result[j],mul(x[i],v));\n\
    \        return result;\n    }\n};\n\n} // namespace eez::daily\n"
  dependsOn: []
  isVerificationFile: false
  path: daily/linear-algebra/SparseMatrix.hpp
  requiredBy:
  - tests/daily_sparse_and_polynomial.cpp
  timestamp: '2026-12-21 16:47:17+09:00'
  verificationStatus: LIBRARY_NO_TESTS
  verifiedWith: []
documentation_of: daily/linear-algebra/SparseMatrix.hpp
layout: document
title: "\u758E\u884C\u5217\u306E\u5727\u7E2E\u3068\u30D9\u30AF\u30C8\u30EB\u7A4D"
---

疎行列を座標と値の列で与えたとき、行単位で圧縮し、転置、列ベクトルとの積 $Ax$、行ベクトルとの積 $xA$ を求める。

## API

- `SparseMatrix<T>(n,m,entries,add)`：各入力 `Entry{row,col,value}` をまとめる。添字は0始まり。同座標は入力順の左畳み `add(add(v0,v1),v2)` で統合する。結果が零でも明示成分として残る。
- `row(i)`：行内を列の昇順に `Cell{col,value}` の読み取り用ビューとして返す。所有する行列の破棄・代入後にビューを使わない。`rows()`、`cols()`、`stored()` は形状と格納成分数（明示的な零も含む）。
- `transpose()`：明示成分だけを転置する。格納された零は残る。
- `multiply(x,zero,add,mul)` と `left_multiply(x,zero,add,mul)`：それぞれ $Ax$（入力長 $M$、出力長 $N$）と $xA$（入力長 $N$、出力長 $M$）。`mul` の左右を保存し、未格納成分は処理しない。半環として使う場合、`zero` は加法単位元かつ乗法の吸収元。範囲外の座標・行番号は `std::out_of_range`、ベクトル長の不一致は `std::invalid_argument`。

## 計算量

形状を $N\times M$、入力数を $E$、格納数を $K$ とする。$E\ge2$ で構築は $O(N+E\log E)$、$E\le1$ では行オフセットの初期化が主。転置は $O(N+M+K)$。右積は $O(N+K)$、左積は $O(N+M+K)$。永続領域は $O(N+K)$。

~~~cpp
#include "daily/linear-algebra/SparseMatrix.hpp"
#include <array>
#include <cassert>
#include <functional>
int main() {
    eez::daily::SparseMatrix<int> a(2,3,{ {0,2,4},{1,0,2},{0,2,1}},std::plus<>{});
    const std::array x{2,3,7};
    auto y = a.multiply(x,0,std::plus<>{},std::multiplies<>{});
    assert(y[0]==35 && y[1]==4 && a.transpose().stored()==2);
}
~~~
