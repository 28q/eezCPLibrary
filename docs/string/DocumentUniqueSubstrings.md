---
title: 他の文書に現れない最短の部分文字列
documentation_of: ../../daily/string/DocumentUniqueSubstrings.hpp
---

## 問題

複数のバイト列に対して、各列の中から、他のどの入力にも現れない最短の非空部分文字列を求める。同じ列の中で複数回現れてもよい。

## API

- `DocumentUniqueSubstrings(documents)`：`string_view` の列。内容が同じ入力も別文書とし、空文書も許す。区切り込みの総長は `INT_MAX` 未満。
- `shortest(document)`：最短の区間。長さが同じなら符号なしバイト順で辞書順最小、同じ内容なら左端が最小。
- `shortest_at(document,begin)`：指定した位置から始まる最短の区間。開始位置は文書内の有効なバイト位置。
- 区間は0始まり半開。該当なしは `nullopt`。不正な入力番号や開始位置は例外。

~~~cpp
#include "daily/string/DocumentUniqueSubstrings.hpp"
#include <cassert>
int main() {
    const std::string_view docs[] = {"cab","ad","bad","c"};
    const eez::daily::DocumentUniqueSubstrings index(docs);
    const auto r=index.shortest(0);
    assert(r && r->first==1 && r->second==3 && !index.shortest(1));
}
~~~

## 計算量

区切り込みの総長 $N$ に対し構築時間 $O(N\log N)$、保持領域 $O(N)$。各照会 $O(1)$。

接尾辞配列上で対象の接尾辞に最も近い別文書の接尾辞を左右から調べる。それらとの最長共通接頭辞より1バイト長い部分列が、元の文書内に収まれば最短の候補になる。
