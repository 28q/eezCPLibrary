---
title: 部分列の埋め込みの個数・辞書順順位・順位選択
documentation_of: ../../daily/string/SubsequenceOccurrenceRank.hpp
---

## 問題

テキスト $S$ に部分列としてパターン $P$ を現す、増加する添字列の個数を求める。添字列を辞書順に並べ、指定した添字列の順位や指定順位の添字列を求める。

## API

- `eez::daily::SubsequenceOccurrenceRank(text,pattern)`：バイト列を前処理する。同じバイト列を選んでも、選んだ位置が異なれば別の埋め込み。
- `count_suffix(i=0,j=0)`：テキストの $i$ 以降にパターンの $j$ 以降を埋め込む個数。末尾位置 $i=N,j=M$ を含めて指定できる。どちらかの位置が末尾を超えると `std::out_of_range`。
- `rank(positions)`：0-indexed 添字列の0始まり順位。不正な埋め込みなら `nullopt`。 `kth(k)`：順位 $k$ の添字列、範囲外なら `nullopt`。
- 個数と順位は `value` に64ビットで保持し、真の値が `UINT64_MAX` を厳密に超えると `overflow=true` で飽和。個数が飽和しても、$0$ から `UINT64_MAX` までの順位で `kth` は有効。空パターンの埋め込みは空の添字列1通り。

~~~cpp
#include "daily/string/SubsequenceOccurrenceRank.hpp"
#include <cassert>
#include <vector>
int main() {
    const eez::daily::SubsequenceOccurrenceRank index("aaaa", "aa");
    assert(index.count_suffix().value == 6);
    const auto p = index.kth(2);
    assert(p && (*p == std::vector<std::size_t>{0, 3}));
}
~~~

## 計算量

テキスト長 $N$、パターン長 $M$ に対して、両方が非空なら構築時間・空間 $O(NM)$。片方だけが空なら高々長い側に対して線形、両方空なら定数。
個数照会 $O(1)$、順位・順位選択は時間 $O(N+M)$。
