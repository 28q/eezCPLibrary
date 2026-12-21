---
title: 辞書パターンのストリーミング部分列照合
documentation_of: ../../daily/string/StreamingSubsequenceDictionary.hpp
---

## 問題

固定したバイト列パターンの集合に対して、本文を1バイトずつ受け取る。各パターンが最初に部分列として現れる位置と、対応する本文の添字列を求める。

## API

- `StreamingSubsequenceDictionary(words)`：`string_view` の列を渡す。重複パターンは 0-indexed 入力番号ごとに数える。
- `push(byte)`：今回初めて一致したパターンの入力番号を返す。処理済みバイト数が `SIZE_MAX-1` に達した後の追加は `std::length_error`。順序は未規定。本文を保持しない。
- `completion(id)`：一致に必要な最短接頭辞の長さ。未一致なら `nullopt`。
- `embedding(id)`：辞書順で最小の0始まり添字列。未一致なら `std::nullopt`、空パターンなら空の添字列を返す。範囲外の ID は `completion`, `embedding` ともに `std::out_of_range`。
- `matched()`：一致済みの件数。`processed()`：入力済みバイト数。`reset()`：本文を空に戻す。
- 空パターンの一致時点は0。初期状態から件数には含み、`push` の結果には現れない。

~~~cpp
#include "daily/string/StreamingSubsequenceDictionary.hpp"
#include <cassert>
int main() {
    const std::string_view patterns[] = {"aa","ab",""};
    eez::daily::StreamingSubsequenceDictionary d(patterns);
    assert(d.matched()==1 && d.push('a').empty());
    const auto ids=d.push('b');
    assert(ids.size()==1 && ids[0]==1 && d.completion(1)==2);
}
~~~

## 計算量

辞書の総長 $D$、パターン数 $P$、接頭辞トライの節点数 $V$、文字種数 $\sigma\le256$ とする。
構築は $O(D\sigma+P)$、領域は $O(V+P)$。
リセット間に入力した本文長 $T$ に対し、全 `push` の合計は $O(T+V+P)$。
時点・件数照会は $O(1)$、未一致の照会は定数時間。一致の添字復元はパターン長 $L$ に対して $O(L)$（空なら定数時間）、リセットは $O(V+P)$。

各接頭辞が初めて実現したときに、子が待つバイトを登録する。同じ入力バイトは、そのバイトの処理中に登録された待機には使わない。
