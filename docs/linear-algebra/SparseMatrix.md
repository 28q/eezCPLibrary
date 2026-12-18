---
title: 疎行列の圧縮とベクトル積
documentation_of: ../../daily/linear-algebra/SparseMatrix.hpp
---

疎行列を座標と値の列で与えたとき、行単位で圧縮し、転置・行ベクトル積・列ベクトル積を求める。

## API

- `SparseMatrix<T>(n,m,entries,add)`：各入力 `Entry{row,col,value}` をまとめる。同じ座標は入力順で `add`。
- `row(i)`：行内を列の昇順に `Cell{col,value}` の読み取り用ビューとして返す。
- `transpose()`：明示成分だけを転置する。格納された零は残る。
- `multiply(x,zero,add,mul)` と `left_multiply(x,zero,add,mul)`：それぞれ $Ax$ と $xA$。`mul` の左右を保存する。

## 計算量

入力数 $E$、格納数 $K$ として、構築は $O(N+E\log(E+1))$。転置は $O(N+M+K)$。右積は $O(N+K)$、左積は $O(N+M+K)$。永続領域は $O(N+K)$。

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
