---
title: 異なる最長共通部分列の個数と辞書順
documentation_of: ../../daily/string/DistinctLcsIndex.hpp
---

## 問題

2つの列に対して、異なる最長共通部分列の個数と、辞書順での順位・順位選択を求める。同じ内容を異なる位置から選んでも1通りと数える。

## API

- `DistinctLcsIndex(a,b)`：2つのバイト列または符号付き64ビット整数列を前処理する。バイト列の比較には符号なしのバイト値を使う。
- `length()`：最長共通部分列の長さ。`count()`：異なる最長共通部分列の個数。長さが0の場合は空列が1通り。
- `kth(k)`：0始まり順位 $k$ の列をトークン列で返す。順位が範囲外なら `nullopt`。
- `rank(word)`：最長共通部分列の0始まり順位。該当しない列は `nullopt`。
- `Count` は真の値が符号なし64ビットの上限を超えた場合だけ `overflow=true` で `value` が飽和する。

~~~cpp
#include "daily/string/DistinctLcsIndex.hpp"
#include <cassert>
int main() {
    const eez::daily::DistinctLcsIndex index("aca","caa");
    assert(index.length()==2 && index.count().value==2);
    const auto first=index.kth(0);
    assert(first && (*first)[0]=='a' && (*first)[1]=='a');
}
~~~

## 計算量

列の長さを $N,M$、共通する記号の種類数を $\sigma$、最長共通部分列の長さを $L$ とする。
記号のソートに $O(N\log N+M\log M)$、両方が非空なら、ソート後の構築時間は $O(NM(\sigma+1))$。
領域 $O(NM+(N+M)\sigma)$、個数照会 $O(1)$、順位・順位選択 $O(L\sigma)$。片方だけが空なら、ソート後の構築は長い側に対して線形時間・領域。両方が空なら定数。

次の記号は両方の列で最初に現れる位置を使う。この選択は後続の候補を失わず、同じ部分列を重複して数えない。
