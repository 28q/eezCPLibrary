---
title: 文字列全体を覆う接頭辞の長さ
documentation_of: ../../daily/string/PrefixCoverIndex.hpp
---

## 問題

固定列に対して、完全に収まる出現を重ねることで列全体を覆える接頭辞の長さをすべて求める。
接頭辞の出現どうしは重なってよいが、列の外にはみ出す出現は使わない。

## API

- `eez::daily::PrefixCoverIndex(s)`：`size()`・添字アクセス・要素の等値比較が使える列を前処理する。元の列は保持しない。
- `cover_lengths()`：全カバー長の昇順の参照。 `shortest_cover()`：最短の長さ。 `is_cover(k)`：長さ $k$ がカバーか。
- `occurrences(k)`：長さ $k$ の接頭辞の開始位置を0始まり昇順で返す。 $k=0$ なら $0$ から $N$ までの境界。$k>N$ なら空列を返す。
- 非空列では長さ0はカバーではない。空列では長さ0だけがカバーで、`occurrences(0)` は `{0}` を返す。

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

長さ $N>0$ に対し、要素の比較が定数時間なら構築時間・空間 $O(N)$。
最短長と配列の参照は $O(1)$。カバー長を $C$ 個格納している場合、判定は $O(\log C)$（$C\le1$ では定数）。出現の列挙は $O(N)$。空列の処理は定数時間・空間。
