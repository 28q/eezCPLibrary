---
title: 指定点を含む区間の優先度順位
documentation_of: ../../daily/data-structure/StaticIntervalStabbingIndex.hpp
---

区間とそれぞれの優先度が与えられる。
照会点 $x$ を含む区間について、個数や優先度順で $k$ 番目の区間番号を求める。

## API

- `StaticIntervalStabbingIndex<Coord,Priority,PosLess,PriLess>(intervals,pos_less,pri_less)`：各要素は `{l,r,priority}`。区間は $[l,r)$。
- `count(x)`：点を含む区間数。
- `count_better(x,p)`：点を含み、比較関数 `pri_less` で優先度 $p$ より前になる区間数。
- `kth(x,k)`：点を含む区間の順位 $k$ の入力番号。順位は $0$ 始まりで、範囲外は `nullopt`。
- `active_rank(x,id)`：区間番号の順位。点を含まない場合は `nullopt`。
- `interval(id)`、`size()`：入力の区間と区間数。区間を参照する結果は本体の破棄・移動・代入後には使用しない。

優先度が同値なら入力番号が小さい区間から並べる。空区間は順位には含めない。
座標・優先度は比較できればよく、座標の差や長さは使わない。
上下関係の既定値は両方とも昇順。区間は更新せず、照会点の事前登録は不要。

## 計算量

$N$ 区間について構築・領域 $O(N\log(N+1))$、照会 $O(1+\log(N+1))$。
端点で区間を追加・削除して永続セグメント木の版を作り、各照会では座標の直前の版を参照する。
入力番号と保存ノード番号は 32 ビット。比較や座標のコピーを定数時間とする。
