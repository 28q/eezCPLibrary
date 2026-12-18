---
title: 動的なビットマスク多重集合の条件付き個数・順位
documentation_of: ../../daily/data-structure/DynamicMaskPatternCount.hpp
---

$W$ ビット整数の多重集合と、値の追加・削除が与えられる。
各ビットを必須の $1$、必須の $0$、自由のいずれかに指定し、
条件を満たす要素の個数と、昇順の第 $k$ 値を求める。

例えば、あるマスクの部分マスク・上位マスクの個数や、ビット AND の結果が指定値に等しい要素数を求められる。
数えるのは現在の多重集合の要素であり、要素を複数選ぶ部分集合の数ではない。

## API

- `DynamicMaskPatternCount(W,frequencies={})`： $0\le W\le22$。初期個数表を省略すると空。渡す場合は長さ $2^W$ で、値順に並べる。
- `insert(x,copies=1)`：値 $x$ を追加。総数が `uint64_t` を超える場合は `overflow_error` を送出し、変更しない。
- `erase(x,copies=1)`：指定個数を削除。足りない場合は変更せず `false`。
- `frequency(x)`、 `size()`：指定値の個数と全要素数。 `bits()`、 `universe_mask()`：ビット幅とその全 $1$ マスク。
- `count(required,allowed)`： $\mathrm{required}\subseteq x\subseteq\mathrm{allowed}$ を満たす要素数。
  マスクを集合とみなす。必須ビットが許容されていなければ $0$。
- `count_subsets(x)`、 `count_supersets(x)`： $x$ の部分マスク・上位マスクの要素数。
- `count_intersection(fixed,value)`： $x\mathbin{\&}\mathrm{fixed}=\mathrm{value}$ を満たす要素数。
- `kth(required,allowed,k)`：同条件の値を重複込みで昇順に並べた $0$ 始まり第 $k$ 値。範囲外なら `nullopt`。

マスクの型は `uint32_t` で、 $W$ ビット幅を超えるマスクは使用できない。計数は `uint64_t`。

## 計算量

- 空での構築 $O(2^W)$、初期個数表からの構築 $O((W+1)2^W)$。
- 追加・削除の最悪 $O(2^{\lceil W/2\rceil})$、条件付き個数の最悪 $O(2^{\lfloor W/2\rfloor})$。
- 第 $k$ 値 $O((W+1)2^{\lfloor W/2\rfloor})$。一点の個数・全要素数は $O(1)$。
- 領域 $O(2^W)$。個数表を3個保持するため、幅22で約96 MiBを使う。

ビットを二分し、下位側の部分マスク集計と上位側の上位マスク集計を持つ。
照会では、自由ビットの全列挙・二つの集計表を使った包除から列挙数が最も少ない方法を選ぶ。
更新がなければ、通常の全幅 SOS DP の方が多数の部分マスク・上位マスク照会に適している。

## Verify

[CSES SOS Bit Problem](https://cses.fi/problemset/task/1654/) の三種類の個数は、
部分マスク数、上位マスク数、総数から非交差の個数を引いた値に対応する。
