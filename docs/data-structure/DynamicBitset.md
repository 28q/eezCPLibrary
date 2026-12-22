---
title: 動的 bitset・シフト・共通要素数
documentation_of: ../../daily/data-structure/DynamicBitset.hpp
---

実行時に長さが決まるビット列を 64 ビットずつ処理する。
入力から決まる上限までの部分和を管理したり、グラフの隣接集合をまとめて更新したりできる。
途中で長さを変えるときは下位ビットを残す。

## API

`#include "daily/data-structure/DynamicBitset.hpp"` で `eez::daily::DynamicBitset` を使う。

- `DynamicBitset(n, value = false)` は全 $n$ ビットを同じ値で初期化。引数なしなら長さ 0。
  `DynamicBitset(s)` と `to_string()` は 01 文字列と相互変換する。右端が添字 0。
- `size()` は長さ、`empty()` は長さが 0 かを返す。
  `resize(n, value = false)` は新しく増えた部分だけを指定値で埋める。
- `b[i]` で読み書きできる。値を保存するときは `bool x = b[i];` とする。
  非 const の `b[i]` は参照用のオブジェクトで、長さ変更をまたいで保持しない。
- `test(i)` で取得、`set(i, value = true)` で代入、`reset(i)` で 0、`flip(i)` で反転。
  `set()`、`reset()`、`flip()` は全体を更新する。
- `&`、`|`、`^`、`~` は積集合・和集合・対称差・補集合。`<< k` は添字を $k$ 増やし、`>> k` は $k$ 減らす。
  範囲外のビットは捨て、空いた位置を 0 にする。複合代入と `==`、`!=` にも対応する。
- `or_shift_left(k)` は `b |= b << k`、`or_shift_right(k)` は `b |= b >> k` と同じ更新を一時配列なしで行う。
- `count()` は全体、`count(l, r)` は半開区間 $[l,r)$ の 1 の個数。
  `a.count_and(b)` は `(a & b).count()` と同じ値を一時配列なしで返す。
- `any()` は 1 が存在するか、`none()` はすべて 0 か、`all()` はすべて 1 かを返す。
  空なら `none()` と `all()` はともに真。
- `find_first()`、`find_last()` は 1 の最小・最大位置。
  `find_next(i)` は $i$ **より大きい**最小位置、`find_prev(i)` は $i$ **より小さい**最大位置。
  いずれも見つからなければ `size()` を返す。

添字は 0 始まり。点・区間の範囲違反は `std::out_of_range`。
異なる長さの集合間の演算・`count_and` と不正な文字列は `std::invalid_argument`。
等値比較は長さが異なれば偽。シフト量は非負で、長さ以上ならシフト結果はすべて 0。

## 部分和 DP

非負の重みから各要素を高々 1 回選び、和が $S$ になるかを判定する。
更新前のビットだけを読むため、大きい添字から処理する。

```cpp
eez::daily::DynamicBitset dp(S + 1);
dp[0] = true;
for (auto w : weights) dp.or_shift_left(w);
bool possible = dp[S];
```

## 計算量

長さを $N$、ワード数を $W=\lceil N/64\rceil$ とする。

- 長さ取得・空判定・点操作は $O(1)$。全体操作、集合演算、シフト、全体の個数、比較は最悪 $O(W)$。
- 長さ $L$ の区間の個数は $O(\lceil L/64\rceil)$（空なら定数時間）。前後検索は調べたワード数に比例し、
  `find_first()` と `find_next(i)` による全列挙は 1 の個数を $K$ として $O(W+K)$。
- 長さ指定の構築は $O(W)$、文字列変換は $O(N)$。
  `resize` は変更前後のワード数を $$W,W'$$ として最悪 $$O(W+W')$$。同じワード数なら $O(1)$。
- 保持領域は過去の最大ワード数に比例する。複合代入とシフト付き OR の追加領域は $O(1)$。
