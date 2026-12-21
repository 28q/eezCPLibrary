---
title: 編集距離の上限で辞書語を探す
documentation_of: ../../daily/string/ApproximateDictionary.hpp
---

## 問題

固定辞書と照会語 $P$、上限 $K$ に対して、挿入・削除・置換を各1回とする編集距離が $K$ 以下の辞書語をすべて求める。

## API

- `eez::daily::ApproximateDictionary(words)`：バイト列の辞書を `span<const string_view>` で渡す。空語・重複語も 0-indexed 入力IDごとに登録する。辞書はトライにコピーするので、構築後は元のバイト列を保持する必要はない。
- `within(pattern,limit)`： `{id,distance}` を語の辞書順に返す。同一語のIDは昇順。語は返さないので、文字列自体が必要なら元の配列をIDで参照する。
- `for_each_within(pattern,limit,callback)`：同じ結果を `callback(Hit{id,distance})` に1件ずつ渡す。戻り値による早期終了はない。バイトの大小は符号なしとして扱う。隣接交換は操作に含めない。

~~~cpp
#include "daily/string/ApproximateDictionary.hpp"
#include <cassert>
#include <string_view>
int main() {
    const std::string_view words[]{"book", "back", "books", "book"};
    const eez::daily::ApproximateDictionary dictionary(words);
    const auto hits = dictionary.within("boo", 1);
    assert(hits.size() == 2 && hits[0].id == 0 && hits[1].id == 3);
}
~~~

## 計算量

辞書の総長 $L$、語数 $W$、最長語長 $H$ に対して構築時間 $O(L+W(H+1)\log(W+1))$、空間 $O(L+W+1)$。
照会語長 $M$、帯の幅 $B=\min(M+1,2K+1)$、調べる辺数 $V$、結果数 $A$ に対して照会時間 $O((V+1)B+A)$、コールバックを除く作業空間 $O((H+1)B)$。`within` では返す結果の配列に別途 $O(A)$。
