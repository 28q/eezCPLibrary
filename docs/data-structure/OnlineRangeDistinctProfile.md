---
title: 点代入ありのオンライン区間種類数と一度だけ現れる値
documentation_of: ../../daily/data-structure/OnlineRangeDistinctProfile.hpp
---

ラベル列に点代入が加わる。
各照会時点の区間 $[l,r)$ に対し、異なるラベルの個数、一度だけ現れるラベルの個数、
二度以上現れるラベルの個数を求める。

## API

- `OnlineRangeDistinctProfile<Key,Less>(a,width,less)`：初期列とブロック長を指定する。既定の `width=0` は $\max(1,\lfloor\sqrt N\rfloor)$ を使う。正の幅は $N$ を超えてもよい。
- `set(i,x)`、`get(i)`：位置のラベルを代入・コピー取得する。比較上同じラベルへの代入では表現も更新せず `false`。別の位置にある比較同値な値は異なる表現を保持できる。
- `query(l,r)`：`{distinct,singletons,repeated}` の順に結果を返す。空区間はすべて $0$。
- `distinct(l,r)`：種類数のみを取得する。新しいラベルの事前登録は不要。
- `size()`：元の配列長。

ここで `repeated` は二度以上現れる**ラベルの種類数**であり、そうしたラベルの出現位置の総数ではない。
比較器は狭義弱順序で、互いを先行としない値を同じラベルとして数える。repeated + singletons = distinct。
位置と境界は 0 始まりで int の範囲内。逆転・範囲外の照会と範囲外の点操作は `std::out_of_range`、負のブロック長は `std::invalid_argument`、入力長が `INT_MAX` を超えると `std::length_error`。

前の答えに基づいて次の操作を復号する場合など、更新や照会を事前に読めない用途に使える。
更新・照会がすべて与えられる場合は `OfflineDynamicDistinctCount`、更新なしなら `OfflineDistinctCount` も使える。

## 計算量

$N>0$ 要素に対し、$B$ を設定した幅と $N$ の小さい方とする。構築 $O(N\log N)$、領域 $O(N)$。キーの比較・コピー・代入を定数時間とする。空列の構築・空区間の照会は定数時間。$N\le1$ の場合は定数時間。
点代入は $O(B+\log(N+1))$、長さ $L>0$ の区間照会は $O(\min(L,B)+(L/B)\log(B+1))$。端の部分だけ直接走査し、完全なブロックごとに二分探索する。
各位置の同値ラベルの直前と二つ前の位置を管理する。
照会区間の左端より前を指すものを数えると、各ラベルにつき最初の一件、または最初の二件だけが残り、両者の差が二度以上現れるラベルの個数になる。
