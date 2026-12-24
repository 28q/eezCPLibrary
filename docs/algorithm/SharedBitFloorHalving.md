---
title: 全要素に同じビットを足してから半減する
documentation_of: ../../daily/algorithm/SharedBitFloorHalving.hpp
---

非負 32 ビット整数列 P の全要素に同じ 0 または 1 を足して切り捨て半減し、指定列 Q にする。 最短の共通ビット操作列。

## API

`eez::daily::shared_bit_floor_halving(p,q)`

各回の加算は数学的整数として行い、32 ビットで折り返さない。不可能なら `std::nullopt`。

**計算量：** $O(NW)$ 時間、出力以外 $O(1)$ 空間、$W=32$。

## 使用例

~~~cpp
#include "daily/algorithm/SharedBitFloorHalving.hpp"
#include <cassert>
#include <vector>
int main() {
    using namespace eez::daily;
    std::vector<std::uint32_t> p{1,2,4},q{1,1,2};
    auto a=shared_bit_floor_halving(p,q);
    assert(a && a->size()==1 && a->front()==1);
}
~~~

## 成立する理由

k 手の効果は一つの $0\le B<2^k$ を用いて $x\mapsto\lfloor(x+B)/2^k\rfloor$。最初のビットが B の最下位に対応する。各位置の目標から B の許容区間を作って全交差を取り、最初に空でない k を選ぶ。32 手以降は値が 0 または 1 で、元値に対する一つの閾値でしか分かれない。0 を必ず 0 にする全てのこの閾値は 32 手で既に表現できる。
