---
title: 最長の既出因子と LZ77 分解
documentation_of: ../../daily/string/LZFactorization.hpp
---

## 問題

固定列 $S$ と位置 $i$ に対して、$i$ より前に始まる同一の区間を持つ最長の接頭因子 $S[i,i+d)$ を求める。
左からこの因子を貪欲に選ぶと、LZ77 型の分解が得られる。

## API

名前空間は `eez::daily`。

- `LZFactorization(s)`：バイト列の `std::string_view` または整数列の `std::span` を前処理する。長さが `INT_MAX` 以上なら `std::length_error`。
- `previous(i,allow_overlap=true)`：最長因子の参照元 `source` と長さ `length`。なければ `{-1,0}`。位置 $i$ は 0-indexed で、範囲外なら `std::out_of_range`。
- `phrases(allow_overlap=true)`：左から順に `{start,length,source}`。既出因子がなければ `source=-1`、長さ 1 のリテラル。リテラルの値は結果に入らないので、復元用の形式では別途保持する。空入力の分解は空。
- `allow_overlap=false` なら、参照元の区間は因子の開始位置までに終わる。重なりを許す分解を復元するときは 1 要素ずつコピーする。同じ長さでの参照元の選び方は指定しない。

~~~cpp
#include "daily/string/LZFactorization.hpp"
#include <cassert>
int main() {
    const eez::daily::LZFactorization index("aaaaa");
    assert(index.previous(2).length == 3);
    assert(index.previous(2, false).length == 2);
    assert(index.phrases().size() == 2);
}
~~~

## 計算量

$N=|S|$、分解の句数を $K$ とする。
構築は接尾辞配列を含め時間 $O(N\log N)$。
重なりありなら 1 因子 $O(1)$、分解は $O(K)$。
重なりなしなら 1 因子 $O(\log^2 N)$、分解は $O(K\log^2 N)$。
空間は $O(N+(N/64)\log(N/64+1))$。
