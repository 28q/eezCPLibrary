---
title: Burrows–Wheeler変換と逆変換
documentation_of: ../../daily/string/BurrowsWheelerTransform.hpp
---

## 問題

バイト列の末尾に全バイトより小さい特別な番兵を1つ付け、すべての巡回シフトを辞書順に並べる。
その末尾列と番兵の位置を求める。また、この組から元のバイト列を復元する。

## API

名前空間は `eez::daily`。

- `burrows_wheeler_transform(s)`：番兵を除いた末尾列 `last` と、除く前の番兵の添字 `primary` を返す。入力に任意のバイト（NUL を含む）を使える。
- `inverse_burrows_wheeler({last,primary})`：元の列を返す。範囲外の番兵位置や、復元経路が1周で全行を通らないデータは例外。
- バイトの大小は符号なしとして扱う。番兵なしの巡回版とは形式が異なる。

~~~cpp
#include "daily/string/BurrowsWheelerTransform.hpp"
#include <cassert>
int main() {
    const auto t = eez::daily::burrows_wheeler_transform("banana");
    assert(t.last == "annbaa" && t.primary == 4);
    assert(eez::daily::inverse_burrows_wheeler(t) == "banana");
}
~~~

## 計算量

長さ $N$ に対し、変換は時間 $O(N\log N)$、空間 $O(N+(N/64)\log(N/64+1))$。
逆変換は時間・空間ともに $O(N+256)$。
