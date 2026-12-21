---
title: 連続区間をつないだ仮想列の比較
documentation_of: ../../daily/string/SubstringConcatenation.hpp
---

## 問題

固定列 $S$ の半開区間を並べた2つのリストに対して、各リストの連続区間を順に連結した仮想列の共通接頭辞長と辞書順を求める。
仮想列自体は生成しない。

## API

名前空間は `eez::daily`。

- `SubstringConcatenation(s,descending=false)`：バイト列、または整数の `span` を前処理する。 `descending=true` では要素の大小関係だけを逆にし、接頭辞なら短い列が先。
- `compare(a,b)`：各区間は 0-indexed 半開区間の `std::pair<int,int>`。空区間・繰り返し・任意の順序を許す。結果の `lcp` は共通接頭辞長、`order` は辞書順比較の $-1,0,1$。
- 最初に両リストの全区間を検査する。不正な区間は、先頭で比較結果が分かる場合も `std::out_of_range`。仮想列の長さが `size_t` を超えるか、元の固定列が `INT_MAX` 以上なら `std::length_error`。

~~~cpp
#include "daily/string/SubstringConcatenation.hpp"
#include <cassert>
int main() {
    const eez::daily::SubstringConcatenation index("abcxyz");
    using I = eez::daily::SubstringConcatenation::Interval;
    const I a[]{ {0, 2}, {4, 6}};
    const I b[]{ {0, 1}, {1, 2}, {4, 5}};
    const auto result = index.compare(a, b);
    assert(result.lcp == 3 && result.order == 1);
}
~~~

## 計算量

$N$ を固定列長として、構築は時間 $O(N\log N)$、空間 $O(N+(N/64)\log(N/64+1))$。
区間数の合計 $K$ に対し、照会は時間 $O(K+1)$、追加空間 $O(1)$。
