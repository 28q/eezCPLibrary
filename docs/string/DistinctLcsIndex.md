---
title: 異なる最長共通部分列の個数と辞書順
documentation_of: ../../daily/string/DistinctLcsIndex.hpp
---

## 問題

2つの列に対して、異なる最長共通部分列の個数と、辞書順での順位・順位選択を求める。同じ内容を異なる位置から選んでも1通りと数える。

## API

- `DistinctLcsIndex(a,b)`：2つのバイト列または符号付き64ビット整数列を前処理する。バイト列には NUL も使え、比較および結果のトークンには符号なしのバイト値を使う。大きすぎる DP 表・遷移表は `std::length_error`。
- `length()`：最長共通部分列の長さ。`count()`：異なる最長共通部分列の個数。長さが0の場合は空列が1通り。
- `kth(k)`：0始まり順位 $k$ の列をトークン列で返す。順位が範囲外なら `nullopt`。
- `rank(word)`：最長共通部分列の0始まり順位。入力は `std::span<const std::int64_t>`。文字列で構築した場合も、順位照会にはバイトを符号なし整数にしたトークン列を渡す。該当しない列は `std::nullopt`。
- `Count` は真の値が符号なし64ビットの上限を超えた場合だけ `overflow=true` で `value` が飽和する。総数が上限を超えた場合でも、`uint64_t` で表せる `kth` の全順位は有効。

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
記号のソートに $O(N\log N+M\log M)$、以降は構築時間 $O((N+1)(M+1)(\sigma+1))$。
領域 $O((N+1)(M+1)+(N+M)\sigma)$、個数照会 $O(1)$、順位選択 $O(1+L\sigma)$、順位は同じ上界（長さが最長でなければ定数時間）。

次の記号は両方の列で最初に現れる位置を使う。この選択は後続の候補を失わず、同じ部分列を重複して数えない。
