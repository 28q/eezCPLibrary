---
title: 小さい値域の区間ラベル置換・ペア数
documentation_of: ../../daily/data-structure/SmallAlphabetRangePairs.hpp
---

ラベルが $0$ 以上 $K$ 未満の列と、区間内のラベルを一括で写す操作が与えられる。
任意の添字区間で、各ラベルの個数と、先にラベル $a$、後にラベル $b$ が現れる添字の組の個数を求める。

例えば、2 値の反転は写像 $0\mapsto1,\;1\mapsto0$ で表せる。その後の転倒数は
「$1$ が先で $0$ が後」の組の個数である。同じラベルへの統合・区間一律代入もできる。

## API

- `SmallAlphabetRangePairs(K,values,block_size=32)`：ラベル列を構築する。 $1\le K\le64$、 $N\le2^{32}-1$、ブロック幅は正。
- `size()`、 `alphabet_size()`：列長とラベル数。
- `relabel(l,r,mapping)`： $[l,r)$ 内の全ての値 $x$ を同時に `mapping[x]` に置き換える。写像は $K$ 要素で、全単射でなくてもよい。
- `fill(l,r,x)`： $[l,r)$ 内の全ての要素を $x$ にする。
- `query(l,r)`： $[l,r)$ の集計 `Summary` を返す。
- `summary.counts()[x]`： $x$ の出現数。
- `summary.pairs(a,b)`： $l\le i<j<r$、 $A_i=a$、 $A_j=b$ をすべて満たす $(i,j)$ の数。同一ラベル同士も照会できる。
- `summary.inversions()`： $l\le i<j<r$、 $A_i>A_j$ を満たす添字の数。

空区間の個数はすべて $0$。計数は `uint64_t`。
取得済みの集計は、その後の列の変更の影響を受けない。
`query` は内部の遅延情報を伝播するため、非 `const`。

## 計算量

ブロック幅を $S$、ブロック数を $M=\lceil N/S\rceil$ とする。

- 構築 $O(NK+(M+1)K^2)$、領域 $O(N+(M+1)K^2)$。
- 区間ラベル置換・集計取得 $O(SK+K^2\log(M+2))$。
- 集計取得後、1 種類のラベル数・組の数は $O(1)$、転倒数は $O(K^2)$。

連続する二つの区間をつなぐと、既存の組に加え、
左の $a$ の個数と右の $b$ の個数の積だけ $(a,b)$ が増える。
区間置換ではペア表の両軸を写し、しばらく子には伝えない。
ブロック化で領域を抑えているが、 $K$ が大きいとペア表は重くなる。

## Verify

[AtCoder Library Practice Contest L](https://atcoder.jp/contests/practice2/tasks/practice2_l)
は二値の区間反転と転倒数照会の場合。
