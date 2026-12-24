---
title: 0 と 1 が同数の接頭辞だけ反転する
documentation_of: ../../daily/algorithm/BalancedPrefixComplement.hpp
---

現在の 0 と 1 が同数の接頭辞を補数反転し、目標の二値列を作る。 最小回数の接頭辞長の列。

## API

`eez::daily::balanced_prefix_complement(p,q)`

先頭から長さ t の全ビットを一手で反転する。長さ違い・非二値・到達不能は `std::nullopt`。

**計算量：** $O(N)$ 時間、出力を除き $O(1)$ 空間。

## 使用例

~~~cpp
#include "daily/algorithm/BalancedPrefixComplement.hpp"
#include <cassert>
#include <vector>
int main() {
    using namespace eez::daily;
    std::vector<int> p{0,1,1,0}, q{1,0,1,0};
    auto a=balanced_prefix_complement(p,q);
    assert(a && a->size()==1 && a->front()==2);
}
~~~

## 成立する理由

釣り合う接頭辞を反転しても、各接頭辞が釣り合うかどうかは不変である。選んだものより短ければ差の符号が変わるだけで、長ければ変わらない。右端から、現在値と目標が違う場所でだけその長さの接頭辞を使う。この長さの操作の偶奇は境界ごとに強制され、二回分は消せるので最短。

**関連問題：** [CF 1504B: Flip the Bits](https://codeforces.com/problemset/problem/1504/B)
