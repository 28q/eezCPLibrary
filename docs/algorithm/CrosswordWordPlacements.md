---
title: クロスワードの一枠に単語を挿す
documentation_of: ../../daily/algorithm/CrosswordWordPlacements.hpp
---

黒マス、空白、既知文字の盤面と単語に対し、水平または垂直の黒で区切られた最大区間をちょうど使う合法な書き込み位置をすべて求める。逆読みも許す。

## API

`crossword_word_placements(p,word)`（名前空間 `eez::daily::board`）

`#` は黒、`.` は空き、それ以外は既存の 1 バイト文字。返す `{start,dr,dc}` は先頭位置と進行方向。長さ一や回文の場合でも、別の向きでの読みは別の位置付けとして列挙する。空単語は不正。 添字は 0 始まり。

{% raw %}
~~~cpp
#include "daily/algorithm/CrosswordWordPlacements.hpp"
#include <cassert>
int main(){
    using namespace eez::daily::board;
    auto p=crossword_word_placements({"#a.#"},"ab");
    assert(p.size()==1 && p[0].start.c==1);
}
~~~
{% endraw %}

## 判定の根拠

各行・列を黒マスで最大区間に分割する。長さが一致する区間だけ、両方向について既知文字がすべて一致するか調べる。一方向の走査で各セルが候補区間に含まれる回数は高々一。

## 計算量と契約

時間 $O(HW+L)$（単語長 $L$）、出力を除く追加空間 $O(1)$。 幅ゼロの行も形状検査を行う。盤面の各辺とセル数は `INT_MAX-1` 以下。
