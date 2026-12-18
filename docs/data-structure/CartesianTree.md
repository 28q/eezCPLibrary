---
title: 直列データの Cartesian 木
documentation_of: ../../daily/data-structure/CartesianTree.hpp
---

数列 $A$ に対して、中順巡回が元の添字順で、各部分木の根がその区間の最小値になる二分木を求める。

## API

- `cartesian_tree(a,less)`：添字付きの数列から `CartesianTree` を構築する。既定比較は昇順。
- `root`、`parent[i]`、`left[i]`、`right[i]` はそれぞれ根・親・左の子・右の子の添字。存在しない頂点は $N$。
- 逆順の比較関数を渡すと最大値を根にする。同値では常に小さい添字を優先する。

## 計算量

$O(N)$ 時間、$O(N)$ 領域。再帰は使わない。
