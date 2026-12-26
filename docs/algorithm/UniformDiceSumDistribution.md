---
title: 独立な一様ダイスの合計点が指定範囲に入る確率を求める
documentation_of: ../../daily/algorithm/UniformDiceSumDistribution.hpp
---

各サイコロは1からその面数までを等確率で出す。全てを独立に一回ずつ振る。 合計点の確率分布と、指定した閉区間内に入る確率を返す。

## API

`uniform_dice_sum_distribution(sides,limit=2000000)` の `lower` が最小合計、`masses[i]` が合計 $lower+i$ の確率。`between(l,r)` は区間確率（long double近似）。正面数、状態数が上限を超すと例外。空の袋は合計0に確率1。CSESの厳密な小数第6位までの最近接偶数丸めには、`exact_dice_interval_millionths(sides,l,r)` が確率の100万倍を偶数丸めした整数を返す（150個以下、合計値の幅4096以下）。

~~~cpp
#include "daily/algorithm/UniformDiceSumDistribution.hpp"
#include <cassert>
#include <vector>
int main() {
    using namespace eez::daily;
    std::vector<std::uint32_t>a{6,6}; auto d=uniform_dice_sum_distribution(a); assert(d.between(7,7)>0.166L && d.between(7,7)<0.167L);
}
~~~

## 正当性と計算量

各出目から1を引いた分布を作る。$s$ 面ダイスを追加した後の各係数は、直前の分布の連続する $s$ 個の係数和を $s$ で割ったもの。窓を一つずつずらして更新する。各ダイスが対称なため左半分を計算し右半分へ写せる。

ダイス数 $N$・最終状態数 $W=1+\sum(s_i-1)$ として時間 $O(NW)$、空間 $O(W)$。区間照会は対象状態数に比例する。

厳密版は同じ漸化式で確率ではなく多倍長整数の出目通り数を数える。分母は面数の積。商の偶奇と余りの2倍を調べるので、ちょうど中点でも浮動小数の誤差がない。上記時間の各加減算に分母の桁数分の費用が掛かる。
