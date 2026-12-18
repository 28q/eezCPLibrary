---
title: 辞書内で1文字ずつ置換する最短経路
documentation_of: ../../daily/string/WordLadderIndex.hpp
---

## 問題

同じ長さの辞書語の集合に対して、毎回1バイトだけを置換して別の辞書語に移る。
指定した語から別の語までの最短経路を求める。

## API

- `eez::daily::WordLadderIndex(words)`：同じバイト長の語を `span<const string_view>` で渡す。長さが揃わなければ `std::invalid_argument`。空の辞書も構築できる。
- `shortest_path(start,target)`：0-indexed 入力IDで始点と終点を指定する。最短経路のID列、到達不能なら `std::nullopt`。IDが範囲外なら `std::out_of_range`。置換回数は成功時の返却列の長さから1を引いた値。
- 同じ内容の語は同じ頂点。始点と終点の内容が同じなら始点IDだけを返す。内容が異なる始点・終点では指定したIDをそのまま使い、途中の語だけが、その内容の最初の入力IDになる。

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
構築期待時間 $O(W(L+1)+1)$、格納空間 $O(V(L+1)+W+1)$。
照会時間と追加空間は最悪 $O(V(L+1)+1)$。1位置を除いた残りが等しい語のグループをBFSで1回ずつ処理する。
