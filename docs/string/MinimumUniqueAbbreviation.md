---
title: 同じ長さの他の語と区別できる最短略記
documentation_of: ../../daily/string/MinimumUniqueAbbreviation.hpp
---

## 問題

対象語と辞書に対して、文字を一部残し、連続して省略する区間を十進の長さで置き換える。
同じ長さの辞書語のうち、残した全位置で一致するものがない最短の略記を求める。

## API

- `eez::daily::minimum_unique_abbreviation(target,dictionary)`：最短の略記、または区別不能なら `nullopt`。対象語の長さは $22$ 以下。同一の対象語が辞書にあれば区別不能。
- 結果の `text` は略記、`keep_mask` の下位から第 $i$ ビットは、元の第 $i$ バイトを残すかを表す。同じ長さなら数値として最小のマスク。元の語に数字がある場合も区別条件はマスクで定義する。
- 長さが異なる辞書語は比較の対象外。

~~~cpp
#include "daily/string/MinimumUniqueAbbreviation.hpp"
#include <cassert>
#include <string_view>
int main() {
    const std::string_view d[]{"blade"};
    const auto r = eez::daily::minimum_unique_abbreviation("apple", d);
    assert(r && r->text == "a4" && r->keep_mask == 1);
}
~~~

## 計算量

対象長 $N$、辞書語数 $D$ に対して、時間 $O(D(N+1)+(N+1)2^N)$、追加空間 $O(D+2^N)$。
同じ長さの辞書語との相違位置をマスクにし、部分集合の累積で区別不能な候補を判定する。
