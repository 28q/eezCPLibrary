---
title: 山の任意正個数を K 祖先へ移すゲームの全根勝敗
documentation_of: ../../daily/algorithm/FixedAncestorPileGameAllRoots.hpp
---

## 問題

一つの山から好きな正数の荷物を指定段数上の祖先へ移す。全ての根の選択について交互ゲームの勝者を求める。

## API

`first_wins(parent,piles,k)`。個数は非負の 64 ビット整数、$K>0$。

## 計算量

時間・空間 $O(NK)$。$K\ge N$ なら $O(N)$。

## なぜ正しいか

深さを長さ $K$ の帯に分け、奇数番目の帯にある山の XOR を考える。0 なら一手で寄与する山が一つだけ増減し、必ず非零になる。非零なら通常の Nim のように奇数帯の山を一つ減らして 0 にできる。距離の $2K$ による剰余別の XOR を持ち、根を隣に移して全根を求める。

## 使用例

{% raw %}
~~~cpp
#include "daily/algorithm/FixedAncestorPileGameAllRoots.hpp"
#include <cassert>
int main() {
    using namespace eez::daily;
    assert((FixedAncestorPileGameAllRoots::first_wins({-1,0,1},{1,0,0},1)==std::vector<bool>{false,true,false}));
}
~~~
{% endraw %}
