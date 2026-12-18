---
title: 静的区間の部分集合 XOR 基底
documentation_of: ../../daily/data-structure/StaticRangeXorBasis.hpp
---

非負整数列と区間 $[l,r)$ が与えられる。
区間内の位置を任意個選んだとき、選んだ値の XOR で作れる集合を求める。

## API

- `StaticRangeXorBasis<UInt>(a,stride=16)`：固定配列を受け取る。符号なし整数型と正の `stride` を指定する。
- `query(l,r)`：区間の基底を返す。
- 基底の `rank()`、`contains(x)`：次元、$x$ が作れるか。
- 基底の `maximum(seed=0)`、`minimum(seed=0)`：部分集合 XOR と `seed` の XOR の最大値・最小値。

空集合の XOR は $0$。連続部分列や要素一つだけを選ぶクエリではない。
作れる異なる値の総数は、次元を $k$ とすると $2^k$。
更新や、選択した添字の復元には対応しない。

## 計算量

$W$ を整数のビット幅、$S$ を `stride` とする。
構築 $O(NW)$、基底取得 $O(W\min(S,r)+W)$、基底の各操作 $O(W)$。
領域は $O(N+W(1+N/S))$ ワード。
左端以降の生成元を優先する基底を $S$ ごとに保存する。
