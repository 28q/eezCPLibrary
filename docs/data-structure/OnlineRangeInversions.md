---
title: 点置換付き区間転倒数
documentation_of: ../../daily/data-structure/OnlineRangeInversions.hpp
---

長さ $N$ の整数列が与えられる。
位置を指定する値の置換と、区間 $[l,r)$ 内の転倒数の照会を、入力順に処理する。

転倒数は $l\le i<j<r$ かつ $A_i>A_j$ を満たす位置の組 $(i,j)$ の個数。
同じ値の組は含まない。

## API

- `OnlineRangeInversions(values,allowed,block_width)`：初期列と、将来の置換で使う `{position,value}` を登録する。登録順は任意。初期値は登録済み。ブロック幅 $0$ は自動設定。
- `set(i,x)`：位置 $i$ の値を $x$ に置換する。未登録の組は変更せず `false`。現在値と同じ値への置換は何も変更せず `true`。
- `count(l,r)`：半開区間 $[l,r)$ の現在の転倒数。空区間は $0$。
- `get(i)`、`size()`：現在値と列長。

位置ごとに代入可能な値だけを事前登録する。置換・照会の実行順や照会の区間は事前に与える必要がない。
値は `long long` 全域を使える。列長は $N\le 2^{31}-1$、結果は `uint64_t`。
範囲外の位置・逆順の区間は `std::out_of_range`。初期登録に範囲外の位置を含めた場合も同じです。処理中にロールバックは行わない。

## 計算量

ブロック幅を $B$、ブロック数を $K=\lceil N/B\rceil$、初期値を含む登録組数を $P$ とする。
$L_N=\log(N+1)$、$L_P=\log(P+1)$ とすると、空列を除き次のとおり。

- 構築：$O(N(B+K)+P(L_P+L_N)+NL_NL_P)$。
- 一点置換：$O(B+K(\log(B+1)+\log(K+1))+L_NL_P)$。
- 区間照会：長さ $L$ として $O(1+\min(B,L)L_NL_P+\log(K+1))$。長さが $0,1$ なら定数時間。
- 領域：$O(K^2+PL_N)$。

固定のブロック幅を使うため、既定値は $\sqrt N$ 程度。
置換なしなら `OfflineRangeInversions`、全体の転倒数しか必要なければ `DynamicInversionCount` の方が適する。

## 仕組み

完全ブロックだけからなる区間について、初期状態で転倒数を前計算する。
一点置換で変わる転倒対は、その点を含むものだけ。
置換点のブロックを含む完全ブロック区間では、転倒数の変化を左境界だけに依存する項と、右境界だけに依存する項の和に分けられる。

この二つの項を行別・列別の Fenwick 木で保持し、端の不完全ブロックとの転倒対は登録済み座標の二次元 Fenwick 木で数える。

[Library Checker: Static Range Inversions Query](https://judge.yosupo.jp/problem/static_range_inversions_query) は置換を伴わない部分に対応する。
