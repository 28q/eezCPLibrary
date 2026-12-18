---
title: 照会を先読みしない静的区間の種類数
documentation_of: ../../daily/data-structure/PersistentDistinctRange.hpp
---

固定数列と、到着順に与えられる区間に対し、各半開区間に現れる異なる値の個数を求める。

## API

- `PersistentDistinctRange(a,less)`：添字で読める入力列を前計算する。比較上同値とされる値は同じ種類。
- `count(l,r)`：$[l,r)$ に含まれる異なる値の個数。空区間は 0。
- `size()`：配列の長さ。

数列の更新はない。照会の区間を構築時に渡す必要はない。
例えば「直前の答えで次の区間を復号する」形式でも使える。

## 計算量

長さ $N$ として、構築と領域は $O(N\log N)$、照会は $O(\log N)$（$N\ge 2$）。
