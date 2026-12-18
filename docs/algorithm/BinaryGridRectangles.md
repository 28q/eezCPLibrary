---
title: 二値グリッドの長方形・正方形
documentation_of: ../../daily/algorithm/BinaryGridRectangles.hpp
---

使用可能なマスと使用できないマスからなる $H\times W$ グリッドが与えられる。
使用可能なマスだけからなる長方形・正方形について、個数と最大面積の座標を求める。

行は上から順に読み込む。各行の読み込み直後は、その行を下端とする図形だけについても同じ情報を求められる。

## API

- `BinaryGridRectangles(w)`：幅 $W$ の空グリッドを作る。
- `append_row(row)`：長さ $W$ の行を追加する。要素を `bool` に変換し、真なら使用可能。
- `append_mask(f)`：列 $c$ に対する `f(c)` の真偽値から次の行を追加する。文字列の `'0'` や `'.'` などを使用可能とする場合に使える。`append_row` では文字が `bool` に変換されるため、`'0'` も真です。
- `total()`：読み込んだ全行の結果。 `rows()`、`width()`：読み込んだ行数と幅。
- `Profile`：`rectangle_count`、`square_count`、`largest_rectangle`、`largest_square`。行追加の返り値は、その行を下端とする図形だけの結果。
- `Box`：`top,left,bottom,right` の半開座標。 `area()` で面積を返す。

長方形の個数には正方形も含む。最大面積が等しい場合は、座標の四つ組が辞書順最小のものを返す。
該当図形がない場合の座標はすべて $0$。
個数が `uint64_t` に収まらないときは、その個数だけ `nullopt` になり、最大図形は引き続き求められる。

行長が不一致なら `std::invalid_argument`。次の行を含めてマス総数が `uint64_t` に、行数が `size_t` に収まらなければ `std::overflow_error`。
マスの判定や値の取り出しは例外を投げないものとする。

## 計算量

幅 $W\geq 1$ なら、構築 $O(W)$、各行 $O(W)$、領域 $O(W)$。幅 $0$ では、構築・各行・領域はそれぞれ $O(1)$。
累計結果の取得は $O(1)$。

各列で下端から連続する使用可能マスの高さを求め、単調スタックで区間最小値の和と最大長方形を計算する。
正方形は右下隅ごとの最大辺長で数える。最大辺長が $s$ なら、その隅に終わる正方形はちょうど $s$ 個。

## 対応する問題

- [AOJ DPL_3_A: Largest Square](https://onlinejudge.u-aizu.ac.jp/problems/DPL_3_A)
- [AOJ DPL_3_B: Largest Rectangle](https://onlinejudge.u-aizu.ac.jp/problems/DPL_3_B)
