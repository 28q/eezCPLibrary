---
title: 辞書内で1文字ずつ置換する最短経路
documentation_of: ../../daily/string/WordLadderIndex.hpp
---

## 問題

同じ長さの辞書語の集合に対して、毎回1バイトだけを置換して別の辞書語に移る。
指定した語から別の語までの最短経路を求める。

## API

- `eez::daily::WordLadderIndex(words)`：同じバイト長の語を `span<const string_view>` で渡す。
- `shortest_path(start,target)`：入力順のIDで始点と終点を指定する。最短経路のID列、到達不能なら `nullopt`。
- 同じ内容の語は同じ頂点。始点と終点の内容が同じなら始点IDだけを返す。それ以外の途中の語には、その内容の最初のIDを使う。

~~~cpp
#include "daily/string/WordLadderIndex.hpp"
#include <cassert>
#include <string_view>
int main() {
    const std::string_view words[]{"hit", "hot", "dot", "dog", "cog"};
    const eez::daily::WordLadderIndex index(words);
    const auto path = index.shortest_path(0, 4);
    assert(path && path->size() == 5);
}
~~~

## 計算量

入力語数 $W$、異なる語数 $V$、語長 $L$ とする。
$L>0$ の場合、構築期待時間 $O(WL)$、格納空間 $O(VL+W)$。$L=0$ の場合は時間・空間とも $O(W)$。$W=0$ の場合は定数時間・領域。
照会時間と追加空間は最悪 $O(VL)$。1位置を除いた残りが等しい語のグループをBFSで1回ずつ処理する。$V=0$ または $L=0$ の場合は定数時間・領域。
