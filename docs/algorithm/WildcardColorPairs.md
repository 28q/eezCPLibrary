---
title: 任意ラベルに一致する要素を含む二集合の最大マッチング
documentation_of: ../../daily/algorithm/WildcardColorPairs.hpp
---

左と右から一品ずつ使う。通常は同じ色だけ組めるが、無色の品はどの色・無色ともペアにできる。各品は一度しか使えない。 作れる最大個数のペアを元添字で返す。

## API

`wildcard_color_pairs(left,right)`。各要素は `optional<uint32_t>` で、`nullopt` はワイルドカード。出力は0始まりの左・右添字対。

~~~cpp
#include "daily/algorithm/WildcardColorPairs.hpp"
#include <cassert>
#include <vector>
int main() {
    using namespace eez::daily;
    using C=std::optional<std::uint32_t>;
    std::vector<C> l{1,std::nullopt,2},r{2,3,std::nullopt};
    assert(wildcard_color_pairs(l,r).size()==3);
}
~~~

## 正当性と計算量

まず普通色同士の同色を最大限組む。この二品が別々に無色と組んでいた場合、二つの無色同士を組めば個数を保って同色ペアを作れる。以後は異なる側に同じ普通色はない。無色と相手側の普通色を優先して組み、最後に残る無色同士を組めば最大。

両袋の合計個数 $N$、色数 $D$ に対し時間 $O(N\log(D+2))$、追加空間 $O(N)$。
