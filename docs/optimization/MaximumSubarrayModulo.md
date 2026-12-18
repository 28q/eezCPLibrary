---
title: 部分配列和の剰余の最大値
documentation_of: ../../daily/optimization/MaximumSubarrayModulo.hpp
---

符号付き整数列と正の法に対して、非空部分配列の和を法で割った非負剰余が最大となる区間を求める。

## API

- `maximum_subarray_modulo(a,modulus)`： `residue` が最大剰余、`left,right` が半開区間。空列なら `nullopt`。
- 最大剰余が同じときは $(l,r)$ が辞書順最小の区間。

## 制約（適用条件）

- 要素は符号付き64ビット、法は符号なし64ビットの正値。元の部分配列和が64ビットを超えても、剰余だけを安全に計算する。
- 接頭辞剰余の順序付き集合で、現在値を超える最小の既出剰余を探す。列長 $N$ に対し時間 $O(N\log(N+1))$、空間 $O(N)$。

検索例：部分配列和のmod最大化、負数ありの区間最適化、maximum subarray sum modulo.
