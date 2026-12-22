---
title: 連結結果を辞書順最小・最大にする並びと仮想連結の参照
documentation_of: ../../daily/string/LexicographicConcatenationView.hpp
---

## 問題

バイト列の並べ方を変えて連結した結果のうち、辞書順最小（または最大）のものを求める。
連結した列を丸ごと作らずに、指定位置や区間だけを読む。

## API

- `eez::daily::LexicographicConcatenationView(words,descending=false)`： `span<const string_view>` から順番を決める。 `true` なら最大。辞書順は符号なしバイトで比較する。個々の `string_view` は内部にコピーするが、元の各バイト列は参照中に変更・破棄しない。
- `order()` は0-indexed 入力IDの並び。`groups()` は交換しても連結が変わらない語の組を、この並び上の半開区間で返す。1語だけの組も含む。空語は常に先頭の1組にまとめ、各組の内部は入力順。
- `size()`：連結長。 `at(i)`：0-indexed 位置の `unsigned char`。`slice(l,r)`：指定半開区間のみ生成し、有効な空区間なら空文字列を返す。不正な位置・区間は `std::out_of_range`、連結長が `size_t` に収まらなければ構築時に `std::length_error`。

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

語数 $W$、最長語長 $B$ に対し、$W\ge2$ で構築時間 $O(W(B+1)\log W)$、追加空間 $O(W)$。語が高々1個なら構築・領域は定数。
$W\ge2$ で位置照会は $O(\log W)$、長さ $K$ の非空区間を生成する時間は $O(K+\log W)$。1語なら位置照会は定数時間、非空区間の生成は $O(K)$。空区間の生成は定数時間。
