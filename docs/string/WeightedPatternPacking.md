---
title: 重ならない辞書パターンの最大重み選択
documentation_of: ../../daily/string/WeightedPatternPacking.hpp
---

## 問題

重み付き辞書とテキストに対して、辞書語の出現を、重ならずに互いに必要な間隔を空けて選ぶ。重み合計の最大値と選び方を求める。

## API

- `eez::daily::WeightedPatternPacking<>(words,weights)`：小文字英字版。任意バイトなら `ByteWeightedPatternPacking`。語は空でなく、重みは各語IDに対する `uint64_t`。
- `maximize(text,gap=0)`：最大値の `weight` と、選んだ出現の `matches`（入力語ID、0始まり半開区間）を返す。
- 連続する採用出現の間に少なくとも `gap` バイトを空ける。未採用箇所は任意。真の最適値が `UINT64_MAX` を超えると例外。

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
テキスト長 $N$、辞書出現イベント数 $E$ に対して選択・復元の時間 $O(N+E+1)$、追加空間 $O(N+1)$。
