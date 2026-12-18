---
title: 以前の語が接頭辞かつ接尾辞になる組
documentation_of: ../../daily/string/PrefixSuffixPairs.hpp
---

## 問題

入力順の語の列に対して、各語の接頭辞でもあり接尾辞でもある以前の語を数え、該当する最初の入力位置も求める。
接頭辞と接尾辞は重なってよい。

## API

- `eez::daily::prefix_suffix_pairs(words)`：バイト列の `span<const string_view>` を渡す。入力順に `PrefixSuffixPairInfo{count,earliest}` を1件ずつ返す。`count` の型は `size_t` で、現位置と後続の語は含めない。
- `earliest` は0始まりで、該当なしなら `nullopt`。同一の全長の語も条件を満たし、重複語は入力位置ごとに数える。空語は任意の語の接頭辞・接尾辞とし、現在の語が空なら以前の空語だけを数える。

~~~cpp
#include "daily/string/PrefixSuffixPairs.hpp"
#include <cassert>
#include <string_view>
int main() {
    const std::string_view w[]{"", "a", "aba", "aa", "aba"};
    const auto result = eez::daily::prefix_suffix_pairs(w);
    assert(result[4].count == 3 && result[4].earliest == 0);
}
~~~

## 計算量

語数 $W$、総長 $L$ として、先頭と末尾から同時に読んだ文字対のトライを使う。ハッシュ表を用いるので期待時間 $O(L+W+1)$。追加空間 $O(L+W+1)$。各照会で辞書全体を走査するわけではない。
