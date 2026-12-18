---
title: 疎行列の圧縮とベクトル積
documentation_of: ../../daily/linear-algebra/SparseMatrix.hpp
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
