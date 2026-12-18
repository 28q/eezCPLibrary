---
title: 文字置換を伴う部分列埋め込みの区間個数
documentation_of: ../../daily/string/DynamicSubsequenceCount.hpp
---

## 問題

本文 $T$ と固定パターン $P$ に対して、$T$ の指定位置の文字を置換する。
また、$T$ の指定区間から増加する添字を選び、$P$ またはその指定区間の文字列を作る個数を求める。

## API

- `eez::daily::DynamicSubsequenceCount(text,pattern,mod)`：本文とパターンはバイト列。パターンは高々64バイトで、短いパターン向け。法は非零の `uint32_t`。
  `size()` と `pattern_size()` は本文とパターンのバイト数。元の文字列の参照は保持しない。
- `set(i,c)`：本文の位置 $i$ を文字 $c$ に置換する。
- `count(l,r)`：本文 $T[l:r]$ に $P$ が部分列として現れる添字の選び方の個数。`count(l,r,pl,pr)` は対象を $P[pl:pr]$ に限定する。すべて0始まり半開区間。空の対象は1通りとして `1 % mod`。法1では空の対象も含めた全照会が0になる。
- 法が0なら `invalid_argument`。パターン長や領域上限を超えると `length_error`。位置・区間が不正なら `out_of_range`。

~~~cpp
#include "daily/string/DynamicSubsequenceCount.hpp"
#include <cassert>
int main() {
    eez::daily::DynamicSubsequenceCount count("ababa","aba",1000000007);
    assert(count.count(0,5) == 4);
    count.set(2,'b');
    assert(count.count(0,5) == 3 && count.count(1,4,1,2) == 3);
}
~~~

## 計算量

パターン中の位置を状態として、本文の区間ごとの上三角な遷移行列をセグメント木に保存する。
照会では左から順に、必要な区間の行列だけを初期ベクトルへ掛ける。

本文長 $N$、パターン長 $M$ に対して、構築時間 $O((N+1)(M+1)^3)$、保存領域 $O((N+1)(M+1)^2)$。
1点更新は $O((M+1)^3\log(N+1))$、対象区間長 $K$ の照会は $O((K+1)^2\log(N+1)+1)$。
本文全域の照会は根を参照するので $O(1)$。空本文・空パターン・法1では木を確保せず、範囲を検査した後の更新・照会は $O(1)$。

## 検証問題

- [AtCoder ABC211 C: chokudai](https://atcoder.jp/contests/abc211/tasks/abc211_c)（置換なし・本文全域の照会）
