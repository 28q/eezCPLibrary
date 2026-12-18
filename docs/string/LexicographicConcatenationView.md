---
title: 連結結果を辞書順最小・最大にする並びと仮想連結の参照
documentation_of: ../../daily/string/LexicographicConcatenationView.hpp
---

## 問題

バイト列の並べ方を変えて連結した結果のうち、辞書順最小（または最大）のものを求める。
連結した列を丸ごと作らずに、指定位置や区間だけを読む。

## API

- `eez::daily::LexicographicConcatenationView(words,descending=false)`： `span<const string_view>` から順番を決める。 `true` なら最大。元の各バイト列は参照中に変更・破棄しない。
- `order()` は元の入力IDの並び。 `groups()` は交換しても連結が変わらない非空語のグループを、この並び上の半開区間で返す。同値内は入力順、空語はまとめて常に先頭。
- `size()`：連結長。 `at(i)`：指定位置のバイト。 `slice(l,r)`：指定半開区間のみ生成する。

~~~cpp
#include "daily/string/LexicographicConcatenationView.hpp"
#include <cassert>
#include <string_view>
int main() {
    const std::string_view words[]{"9", "34", "3"};
    const eez::daily::LexicographicConcatenationView view(words, true);
    assert(view.size() == 4 && view.slice(0, 3) == "934");
}
~~~

## 計算量

語数 $W$、最長語長 $B$ に対して構築時間 $O(W(B+1)\log(W+1)+1)$、追加空間 $O(W+1)$。
位置照会は $O(\log(W+1)+1)$、長さ $K$ の区間生成は時間 $O(K+\log(W+1)+1)$。
