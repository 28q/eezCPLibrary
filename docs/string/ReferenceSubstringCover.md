---
title: 参照文字列の連続区間による最小分割
documentation_of: ../../daily/string/ReferenceSubstringCover.hpp
---

## 問題

参照となるバイト列の集合と対象列が与えられる。参照列の連続部分列を何度でも使い、対象列を表す最小個数の分割を求める。各部分を逆順で使用できる場合にも対応する。

## API

- `ReferenceSubstringCover(documents, allow_reverse=false)`：参照列を `string_view` の列で渡す。文書境界をまたいだ区間は使わない。逆順を許すかは構築時に指定し、各断片で独立に正順・逆順を選べる。
- `longest_prefix(text)`：使える最長の非空接頭辞の参照箇所。接頭辞がないか入力が空なら `std::nullopt`。
- `decompose(target)`：最小個数の分割を左から順に返す。不可能なら `nullopt`。空の対象列の分割は0個。
- `Piece` の `document` は参照列の 0-indexed 入力番号、`begin,end` は元の列での半開区間。`reversed` が真ならその区間を逆順で使用する。

~~~cpp
#include "daily/string/ReferenceSubstringCover.hpp"
#include <cassert>
int main() {
    const std::string_view docs[] = {"abc"};
    const eez::daily::ReferenceSubstringCover index(docs,true);
    const auto parts=index.decompose("cbaabc");
    assert(parts && parts->size()==2 && (*parts)[0].reversed);
}
~~~

## 計算量

参照列・区切り・有効なら逆順コピーを含めた合計長 $D$（`INT_MAX` 未満）に対して、構築時間 $O(D\log D)$、索引領域 $O(D)$。
照会は長さ $M>0$ の対象列に対して $O(M\log(D+2))$、$M=0$ なら定数。最長接頭辞照会は照合できた長さを $L$ として $O((L+1)\log(D+2))$。構築中だけ接尾辞索引の作業領域が追加で必要。

各位置から使える最長部分を選ぶ。より短い部分で区切った最適解があっても、最長部分の終端まで覆うパーツを捨て、最後のパーツの残りを使えば個数は増えない。
