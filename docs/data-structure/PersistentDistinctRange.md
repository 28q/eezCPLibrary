---
title: 照会を先読みしない静的区間の種類数
documentation_of: ../../daily/data-structure/PersistentDistinctRange.hpp
---

固定数列と、到着順に与えられる区間に対し、各半開区間に現れる異なる値の個数を求める。

## API

- `PersistentDistinctRange(a,less)`：添字で読める入力列を前計算します。比較は狭義弱順序で、比較上同値な値は同じ種類。
- `count(l,r)`：$[l,r)$ に含まれる異なる値の個数。空区間は $0$、逆順・範囲外の端点は `std::out_of_range`。空列なら `count(0,0)` だけが有効。
- `size()`：配列の長さ。

前処理後に元の数列は参照しません。値の更新はできませんが、照会する区間は構築時に決めなくても構いません。
例えば「直前の答えで次の区間を復号する」形式でも使える。

## 計算量

長さ $N\ge 2$ として、構築と領域は $O(N\log N)$、非空区間の照会は $O(\log N)$。空区間の照会は定数時間です。列長が `UINT32_MAX` 以上、または内部ノードの番号が `uint32_t` を超えると `std::length_error`。
