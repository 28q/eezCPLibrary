---
title: 重ならない辞書パターンの最大重み選択
documentation_of: ../../daily/string/WeightedPatternPacking.hpp
---

## 問題

重み付き辞書・テキスト・必要な間隔に対して、重なりを避けて選べる辞書語の出現の重み合計の最大値と選び方を求める。

## API

- `eez::daily::WeightedPatternPacking<>(words,weights)`：小文字英字版。任意バイトなら `ByteWeightedPatternPacking`。語は空でなく、重みは各語IDに対する `uint64_t`。空語・語数と重み数の不一致は `invalid_argument`。同一内容の語でもIDと重みは区別する。
- `maximize(text,gap=0)`：最大値の `weight` と、選んだ出現を本文の順に並べた `matches` を返す。各要素は `word,begin,end` で、`word` は入力辞書の0始まりID、区間は0始まりの半開区間。
- 連続する採用出現の間に少なくとも `gap` バイトを空ける。本文の先頭や末尾には間隔の指定はなく、空の選択も許す。`gap=0` なら隣接してもよい。最大値が `UINT64_MAX` を超えれば `overflow_error`。最大値が同じ場合の選び方は保証しない。

~~~cpp
#include "daily/string/WeightedPatternPacking.hpp"
#include <cassert>
#include <string_view>
int main() {
    const std::string_view p[]{"aa", "a"};
    const std::uint64_t weights[]{5, 2};
    const eez::daily::WeightedPatternPacking matcher(p, weights);
    const auto r = matcher.maximize("aaaaa", 1);
    assert(r.weight == 10 && r.matches.size() == 2);
}
~~~

## 計算量

辞書総長 $D$、文字種数 $\Sigma$、オートマトン状態数 $S$ に対して構築 $O(D+S\Sigma)$。
テキスト長 $N>0$、重複IDを含む辞書出現イベント数 $E$ に対し、選択・復元は時間 $O(N+E)$、追加空間 $O(N)$。空のテキストでは定数時間・空間。
