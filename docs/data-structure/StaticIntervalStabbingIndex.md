---
title: 指定点を含む区間の優先度順位
documentation_of: ../../daily/data-structure/StaticIntervalStabbingIndex.hpp
---

区間とそれぞれの優先度が与えられる。
照会点 $x$ を含む区間について、個数や優先度順で $k$ 番目の区間番号を求める。

## API

- `StaticIntervalStabbingIndex<Coord,Priority,PosLess,PriLess>(intervals,pos_less,pri_less)`：各要素は `{l,r,priority}`。区間は座標の比較順で $[l,r)$。照会点は左端を含み、右端を含まない。比較順が逆の端点は std::invalid_argument。
- `count(x)`：点を含む区間数。
- `count_better(x,p)`：点を含み、比較関数 `pri_less` で優先度 $p$ より前になる区間数。
- `kth(x,k)`：点を含む区間の順位 $k$ の入力番号。順位は $0$ 始まりで、範囲外は `nullopt`。
- `active_rank(x,id)`：区間番号の順位。点を含まない場合（空区間も含む）は `nullopt`。存在しない入力番号なら std::out_of_range。
- `interval(id)`、`size()`：入力の区間と区間数。区間は内部の `const Interval&`。存在しない番号は `std::out_of_range`。一時オブジェクトから取得できず、本体の破棄・移動・代入後には使用しない。

優先度が比較上同値なら入力番号が小さい区間から並べる。count_better は厳密に前の優先度だけを数える。
空区間も interval と size の対象だが、順位・個数には含めない。
比較器にはそれぞれ狭義弱順序を指定し、照会で `const` から呼び出せること。座標の差や長さは使わない。
上下関係の既定値は両方とも昇順。区間は更新せず、照会点の事前登録は不要。

## 計算量

登録入力 $N$ 件のうち非空の区間が $P$ 件なら、$P\ge2$ では構築・領域 $O(N+P\log P)$、照会 $O(\log P)$。$P\le1$ なら構築・領域 $O(N)$（空入力は定数）、照会は定数時間。`interval(id)` と `size()` は定数時間。登録入力が空なら定数時間・領域。
端点で区間を追加・削除して永続セグメント木の版を作り、各照会では、比較順で照会点以前の最後の端点の版を使う。同じ座標なら、その座標での追加と削除をすべて終えた版を参照する。
入力区間数は `UINT32_MAX` 以下。保存ノード番号も 32 ビットで、区間数またはノード数の許容範囲を超えると `std::length_error`。比較や座標のコピーを定数時間とする。
