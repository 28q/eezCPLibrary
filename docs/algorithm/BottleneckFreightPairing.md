---
title: ボトルネック距離を費用とする頂点札の最小費用完全マッチング
documentation_of: ../../daily/algorithm/BottleneckFreightPairing.hpp
---

## 問題

重み付き無向網と同数の出荷札・受取札が与えられる。一組の費用を「経路上の最大辺重みの最小値」として、全札を一対一に対応させる最少総費用を求める。

## API

`minimum(n, roads, senders, receivers)`。各札は駅番号。重複や同駅ペアを許し、同駅間費用は 0。道路の重みは非負 `uint32_t`。二列が同長で、札数が `int` の範囲。同一成分で全札を処理できない場合は `nullopt`。

## 計算量

道路数 $M$、札数 $K$ として時間 $O(N+K+M\log M+M\alpha(N))$、空間 $O(N+M)$。

## なぜ正しいか

道路の重みを小さい順に解禁する。あるしきい値で同じ成分の札同士だけがその値以下で対応できる。その成分内で余っている二種の札はすぐ対応させても、次のしきい値で成分から出ていく札数は増えない。併合で正負の余りが相殺する個数に、その時の辺重みを掛けて足す。全しきい値で対応済み個数を最大化するので総額も最小になる。

## 使用例

{% raw %}
~~~cpp
#include "daily/algorithm/BottleneckFreightPairing.hpp"
#include <cassert>
int main() {
    using namespace eez::daily;
    using P=BottleneckFreightPairing;std::vector<P::Road> e{{0,1,5},{1,2,2}};
    std::vector<int> a{0,1},b{1,2};assert(P::minimum(3,e,a,b)==5);
}
~~~
{% endraw %}
