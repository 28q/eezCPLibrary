---
title: 複数パターンの出現個数を満たす最短区間
documentation_of: ../../daily/string/MinimumPatternWindow.hpp
---

## 問題

本文と、連続部分文字列として探す各パターンの必要出現数に対して、すべての必要数を満たす最短区間を求める。
出現どうしの重なりを許す。各パターンを個別に見た最短区間も求められる。

## API

- `eez::daily::MinimumPatternWindow<>(requirements)`：`PatternWindowRequirement{pattern,count}` の列を渡す。既定は英小文字、任意バイトは `ByteMinimumPatternWindow`。
- 同じパターンの必要数は加算する。必要数0は無視する。必要数が正の空パターンは `invalid_argument`、合計の桁あふれは `length_error`。
- `shortest_window(text)`：全必要数を同時に満たす最短区間。条件が空なら `[0,0)`。
- `shortest_for_each(text)`：必要数が正の異なる各パターンについて、初出順に個別の最短区間を返す。
- 区間は0始まり半開区間。同長なら左端が最小のもの。区間がなければ `nullopt`。

~~~cpp
#include "daily/string/MinimumPatternWindow.hpp"
#include <cassert>
int main() {
    using namespace eez::daily;
    const PatternWindowRequirement q[]{ {"aa",2}, {"b",1} };
    const MinimumPatternWindow<> index(q);
    const auto w=index.shortest_window("zaaabbaa");
    assert(w && w->first==1 && w->second==5);
}
~~~

## 計算量

Aho–Corasick で右端順に照合する。パターンごとに必要数だけ新しい出現位置を残す。
現在の右端で全条件を満たせる最も右の左端は、残した各パターンの最古の開始位置の最小値。

入力要件数 $W$ と総文字数 $L$、前処理後の状態数 $S$ とアルファベットサイズ $\Sigma$ に対し、構築時間 $O((L+W)\log(W+1)+S\Sigma)$。
本文長 $N$、異なる正の要件数 $D$、一致イベント数 $E$ に対して、同時照会は $O(N+E\log(D+1)+D+1)$、個別照会は $O(N+E+D+1)$。
各照会の追加領域は、保持する出現数と $D$ の和に比例する。

## 検証問題

- [Codeforces 963D: Frequency of String](https://codeforces.com/problemset/problem/963/D)（個別照会）
