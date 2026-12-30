---
title: 任意の R 要素を一要素に交換して正整数の初期区間を最大化
documentation_of: ../../daily/algorithm/TradeForPrefixVolumes.hpp
---

正整数の多重集合が与えられる。任意の $R$ 個を削除して任意の正整数を 1 個追加できる。 集合が $1,2,\ldots,K$ をすべて含むようにできる最大 $K$ を求める。

## API

`longest_tradable_book_prefix(volumes,rate=2)`。$R$ は正整数。巻 0 は通読に使えないが交換材料にはできる。巻番号は32ビット、冊数は32ビット未満。

~~~cpp
#include "daily/algorithm/TradeForPrefixVolumes.hpp"
#include <cassert>
#include <vector>
int main() {
    using namespace eez::daily;
    std::vector<std::uint32_t> v{1,1,2,9,9};
    assert(longest_tradable_book_prefix(v)==3);
}
~~~

## 正当性と計算量

目標 $K$ について $1$ から $K$ の所持済み種類数が $s$ なら、残り $K-s$ 巻は交換で作る必要がある。元の $s$ 冊を確保し、他の $N-s$ 冊で買える数は $\lfloor(N-s)/R\rfloor$。この上限は実現可能で、達成可能な $K$ は接頭区間。各目標は前計算した存在表の累積で調べられる。

冊数 $N$ に対して時間・追加空間とも $O(N)$。
