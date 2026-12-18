---
title: 桁を点更新した加算・減算の照会
documentation_of: ../../daily/data-structure/DynamicDigitArithmetic.hpp
---

同じ基数 $B$・同じ桁数の二つの非負整数が、下位桁から順番に与えられる。
いずれかの数の一桁を置換しながら、二数の和または差の桁や、指定桁範囲の集計を求める。

長い繰り上がり・借りが発生しても、元の整数全体を作り直さない。

## API

- `DynamicDigitArithmetic(radix,left,right)`：下位桁を添字 $0$ とする二つの桁列で初期化する。 `size()`、`radix()`：桁数と基数。
- `set(i,a,b)`：両方の第 $i$ 桁を置換。 `set_left(i,a)`、`set_right(i,b)`：片方だけ置換。
- `Operation::add` は和、 `Operation::subtract` は左辺から右辺を引いた差。既定は和。
- `digit(i,op)`：下位桁からの繰り上がり・借りを反映した、第 $i$ 桁の値。
- `result_slice(l,r,op)`：下位桁からの繰り上がり・借りを反映した区間 $[l,r)$ の `Slice`。
- `summarize(l,r,op,incoming)`：下位桁と切り離し、 $l$ 桁へ明示的に `incoming` を入れたときの `Slice`。
- `total(op)`：下位 $N$ 桁の `Slice`。 `compare()`：左辺と右辺を比較する `std::strong_ordering`。小・同・大を符号付きの差に変換せず取得する。
- `kth_nonzero(l,r,k,op)`：指定桁範囲で下位側から $0$ 始まりの第 $k$ 非零桁の位置。存在しなければ `nullopt`。
- `Slice`：数値そのものではなく、範囲内の**桁の値の和** `digit_sum`、非零桁数 `nonzero`、次の桁に出る繰り上がりまたは借り `outgoing`。桁和は `digit_sum.hi` と `digit_sum.lo` の符号なし128ビット相当。十進文字列は `digit_sum.decimal()` で取得できる。

$2\le B\le 2^{64}-1$、各桁は $0$ 以上 $B$ 未満、桁数は $N\le 2^{32}-1$。
総和の上位への繰り上がりは `total().outgoing` で取得し、下位 $N$ 桁の桁和には含めない。
差の各桁は $B^N$ を法として下位 $N$ 桁を表す。全桁を通じて借りが出れば、左辺の元の数が右辺より小さい。
空の桁区間では桁和・非零桁数は $0$。`summarize` は指定した入力フラグ、`result_slice` はその境界までの下位桁によるフラグをそのまま返す。基数が $2$ 未満・桁数不一致は `std::invalid_argument`、不正な桁・添字・区間は `std::out_of_range`。`set` は新しい両桁を検査してから書き換える。

## 計算量

構築・領域 $O(N+1)$。桁の更新・桁値の照会・桁範囲の集計・非零桁の順位探索は $O(1+\log(N+1))$。空区間の明示フラグ集計と非零桁順位は定数時間。
全体の集計と二数の比較は $O(1)$。

各区間を「繰り上がり・借りの入力が $0$ または $1$ の場合の、出力フラグと桁集計」の表で表す。
下位側区間の出力フラグを上位側への入力として合成するため、一桁の変更だけなら祖先節点だけを計算し直せばよい。

[HackerRank: Changing Bits](https://www.hackerrank.com/challenges/changing-bits/problem) は、
基数 $2$ の加算・一点更新・結果の桁照会に対応する。
