---
title: 記号ごとの選択数を指定した辞書順最小部分列
documentation_of: ../../daily/string/LexicographicQuotaSubsequence.hpp
---

## 問題

列 $S$ と記号ごとの選択数に対して、各記号をちょうど指定回数だけ含む部分列のうち、辞書順最小のものを求める。
各記号を1回ずつ指定すれば重複を除いた辞書順最小の部分列を求められる。

## API

- `eez::daily::lexicographic_quota_subsequence<T>(text,quotas,cmp)`：`span<const T>` と `span<const pair<T,size_t>>` を渡す。元の0始まりの添字を昇順で返す。構成できなければ `nullopt`。 `cmp` は厳密弱順序、既定は `std::less<T>`。
- 指定は `pair<T,size_t>` の列で渡す。比較で同値の記号を区別せず、同じ記号の指定は足し合わせる。指定されていない記号や、合計指定数が0の記号は選ばない。指定総数が入力長を越えるか、各記号の出現数が不足すれば `nullopt`。
  正の指定がなければ、`nullopt` ではなく空の添字列を返す。

~~~cpp
#include "daily/string/LexicographicQuotaSubsequence.hpp"
#include <cassert>
#include <string_view>
int main() {
    const std::string_view s = "cbacdcbc";
    const std::pair<char, std::size_t> counts[] = {
        {'a', 1}, {'b', 1}, {'c', 1}, {'d', 1}
    };
    const auto p = eez::daily::lexicographic_quota_subsequence<char>(s, counts);
    assert(p && (*p == std::vector<std::size_t>{2, 3, 4, 6}));
}
~~~

## 計算量

列の長さ $N$、指定数 $Q$、異なる正の指定記号数 $D$、出力長 $K$ として、
時間 $O((N+Q)\log(D+2))$、追加空間 $O(D+K+1)$。
