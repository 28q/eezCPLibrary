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
- `shortest_for_each(text)`：各パターンの最短区間を、必要数が正の入力要件での初出順に返す。必要数0の先行行は順序に影響しない。`pattern_count()` はこの異なるパターン数。
- 区間は0始まり半開区間。同長なら左端が最小のもの。区間がなければ `std::nullopt`。小文字版では有効なパターンと照会本文は英小文字のみ。ただし要件が空なら本文を検査せずに返す。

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

入力要件数 $W$ と総文字数 $L$、前処理後の状態数 $S$ とアルファベットサイズ $\Sigma$ に対し、$W\ge2$ で構築時間 $O((L+W)\log W+S\Sigma)$。要件が高々1行なら構築は $O(L+S\Sigma)$。
本文長 $N$、異なる正の要件数 $D$、一致イベント数 $E$ に対し、$D\ge2$ で同時照会 $O(N+E\log D+D)$、個別照会 $O(N+E+D)$。$D=1$ ではどちらも本文と一致イベントを線形に処理する。
要件が空ならどちらの照会も定数時間で返す。追加領域は $O(D+\sum_i\min(c_i,e_i))$（$c_i$ は必要数、$e_i$ は本文での出現数）。必要数が巨大でもその分の領域を前もって確保しない。

## 検証問題

- [Codeforces 963D: Frequency of String](https://codeforces.com/problemset/problem/963/D)（個別照会）
