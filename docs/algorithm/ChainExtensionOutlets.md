---
title: 電源タップをつないで必要口数を確保する
documentation_of: ../../daily/algorithm/ChainExtensionOutlets.hpp
---

初期の空きコンセントに、未使用の電源タップを一つずつ挿せる。タップは空き口を一つ消費し、そのタップの全口が使えるようになる。 指定数以上の空き口を得る最少タップ数を求める。

## API

`minimum_extension_strips(sockets,initial,need)` は最小個数か `nullopt`。すでに達成なら 0、初期口が 0 なら新たにはつなげない。口数は32ビット、目標は64ビット。

~~~cpp
#include "daily/algorithm/ChainExtensionOutlets.hpp"
#include <cassert>
#include <vector>
int main() {
    using namespace eez::daily;
    std::vector<std::uint32_t> a{2,5,3};
    assert(minimum_extension_strips(a,1,7)==2);
}
~~~

## 正当性と計算量

口数 $x$ のタップによる純増は $x-1$。正の純増のみを大きい順に選ぶと、どの個数でも最大の空き口数を得る。最初に目標に達した個数が最少。

タップ数 $N$ に対して時間 $O(N\log N)$、追加空間 $O(N)$。
