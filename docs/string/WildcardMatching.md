---
title: ワイルドカード付きの完全一致
documentation_of: ../../daily/string/WildcardMatching.hpp
---

## 問題

本文 $S$ とパターン $P$ に対して、各開始位置 $i$ で $S[i,i+|P|)$ と $P$ が一致するか求める。
指定したワイルドカードは任意の 1 バイトに一致する。挿入・削除・可変長展開は行わない。

## API

名前空間は `eez::daily`。

- `wildcard_matches(text, pattern, wildcard='?', side=WildcardSide::both)`：各開始位置の判定を `vector<bool>` で返す。
- `WildcardSide::pattern_only`：パターンだけでワイルドカードを解釈する。本文に同じバイトがあっても文字として扱う。
- 空パターンは全 $N+1$ 境界に一致し、本文より長いパターンは空の結果を返す。NUL を含むバイト列も扱える。

~~~cpp
#include "daily/string/WildcardMatching.hpp"
#include <cassert>
int main() {
    using namespace eez::daily;
    assert((wildcard_matches("a?caxc", "abc") ==
            std::vector<bool>{true, false, false, false}));
    const auto only = wildcard_matches("a?caxc", "abc", '?', WildcardSide::pattern_only);
    assert(!only[0] && !only[3]);
}
~~~

## 計算量

$N=|S|$、$M=|P|$ とする。時間 $O((N+M)\log(N+M))$、空間 $O(N+M)$。
NTT の結果長 $N+M-1$ が $2^{23}$ 以下であること。
比較するパターン長または開始位置数が 8 以下なら直接比較し、この上限を使わない。

比較対象の両方が通常文字である位置ごとに、符号の差の二乗を加える。
和が NTT の法未満になるよう、必要なら符号を桁に分ける。それぞれの和が 0 かを判定するため、ハッシュ衝突はない。

## 検証

[Library Checker: Wildcard Pattern Matching](https://judge.yosupo.jp/problem/wildcard_pattern_matching)
