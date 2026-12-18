---
title: 文字列全体を覆う接頭辞の長さ
documentation_of: ../../daily/string/PrefixCoverIndex.hpp
---

## 問題

固定列 $S$ の接頭辞 $P$ に対して、$S$ の内側に完全に入る $P$ の出現をすべて重ねたとき、全位置を覆えるかを判定する。
覆える長さをすべて求める。

## API

- `eez::daily::PrefixCoverIndex(s)`：添字と等値比較が使える列を前処理する。
- `cover_lengths()`：全カバー長の昇順の参照。 `shortest_cover()`：最短の長さ。 `is_cover(k)`：長さ $k$ がカバーか。
- `occurrences(k)`：長さ $k$ の接頭辞の開始位置を0始まり昇順で返す。 $k=0$ ならすべての境界。空列のカバー長は $0$ のみ。

~~~cpp
#include "daily/string/PrefixCoverIndex.hpp"
#include <cassert>
#include <string_view>
int main() {
    const eez::daily::PrefixCoverIndex index(std::string_view("ababa"));
    assert(index.shortest_cover() == 3); // "aba" at 0 and 2
    assert(index.is_cover(5) && !index.is_cover(2));
}
~~~

## 計算量

長さ $N$ に対して構築時間・空間 $O(N+1)$。最短長と全長配列の参照は $O(1)$、判定は $O(\log(N+1)+1)$、出現の列挙は $O(N+1)$。
