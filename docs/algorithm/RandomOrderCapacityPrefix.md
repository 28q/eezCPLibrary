---
title: 無作為な到着順で、初めて容量を超えるまでに受け入れる個数分布を求める
documentation_of: ../../daily/algorithm/RandomOrderCapacityPrefix.hpp
---

非負の個別使用量を持つ客を一様な無作為順で受け入れる。次の客が残り容量に収まらなければ、その時点で打ち切る。 少なくとも各人数を受け入れられる確率と人数の期待値を返す。

## API

`random_order_capacity_prefix(weights,cap)`。人数60以下、容量5000以下。tail[0]=1。

~~~cpp
#include "daily/algorithm/RandomOrderCapacityPrefix.hpp"
#include <cassert>
#include <vector>
int main() {
    using namespace eez::daily;
    std::vector<std::uint32_t>a{0,3};auto z=random_order_capacity_prefix(a,0);assert(z.mean==0.5L && z.tail[2]==0);
}
~~~

## 正当性と計算量

先頭の $k$ 人の集合は全てのサイズ $k$ の部分集合で一様。非負なので先頭 $k$ 人全てを受け入れる条件はその合計が容量以下であることと同値。個数と使用量で部分集合を数え、全体の組合せ数で割る。期待値は裾確率の和。

人数 $N$、容量 $C$ に対して時間 $O(N^2(C+1))$、空間 $O(N(C+1))$。整数で数え上げ、確率の除算のみlong doubleを使う。
