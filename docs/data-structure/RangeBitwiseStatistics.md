---
title: 区間ビット演算とビット別・数値集計
documentation_of: ../../daily/data-structure/RangeBitwiseStatistics.hpp
---

固定ビット幅の非負整数列に対し、区間内のすべての値への AND・OR・XOR・代入が与えられる。
各操作後に、区間の数値和、全要素の AND・OR、各ビットが立つ位置の個数を求める。

特定のビットが立つ、または立たない位置を、左から数えて第 $k$ 番目まで探索できる。

## API

- `RangeBitwiseStatistics<Width>(values)`：使用するビット幅 $W$ を指定する。既定は $64$。 `size()` は列長。
- `range_and(l,r,x)`、`range_or(l,r,x)`、`range_xor(l,r,x)`：区間要素ごとに値 $x$ との各ビット演算を行う。
- `assign(l,r,x)`：区間全体に同じ値を代入する。
- `transform(l,r,keep,flip)`： $x$ を $(x\mathbin{\&}keep)\oplus flip$ に置き換える。
- `query(l,r)`：各ビットの個数 `ones`、数値の総和 `sum`、全要素のビット OR `bit_or` と AND `bit_and`。
- `count_bit(l,r,bit,value)`：指定ビットが `value` と等しい位置の個数。 `value` は既定で真。
- `kth_bit(l,r,bit,k,value)`：そのような位置の左から $0$ 始まり第 $k$ 番目の元添字。存在しなければ `nullopt`。
- `Sum::decimal()`：総和の正確な十進文字列。 `hi,lo` は符号なし128ビット相当の上下64ビット。

添字区間は半開。空区間の和・OR・個数は $0$、AND は幅 $W$ の全ビットが $1$。
$1\le W\le64$、列長 $N\le 2^{32}-1$。値・更新マスクは幅 $W$ 内とし、範囲外なら `std::out_of_range`。空区間でもマスクと単一ビット番号を検査する。列長・表の大きさの超過は `std::length_error`。
ビット同士を独立に更新するため、キャリーが発生する通常の加算には対応しない。

## 計算量

構築・領域 $O((N+1)W)$、区間更新・全統計の照会 $O(W(1+\log(N+1)))$。空区間の更新は定数時間、全統計の照会は長さ $W$ の個数配列を初期化するため $O(W)$。
指定した一ビットだけの個数・位置探索は $O(1+\log(N+1))$。
照会は遅延情報を木に書き戻さず、経路に沿って読み取る。

各ビットの変化は「維持・反転・定数 $0$・定数 $1$」の四種類。
区間内の $1$ の個数と遅延操作をビット単位で保てば、これらを合成しつつ区間全体を更新できる。
不要に大きい幅を選ぶと、節点に持つビット別個数の領域が増える。

[Codeforces 242E: XOR on Segment](https://codeforces.com/problemset/problem/242/E) は、区間 XOR と数値和だけを使う場合に対応する。
