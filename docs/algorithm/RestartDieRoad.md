---
title: 指定位置で0に戻る一様正整数加算の閾値到達期待回数
documentation_of: ../../daily/algorithm/RestartDieRoad.hpp
---

## 問題

公平なM面サイコロで前進し指定マスで開始点へ戻る。ゴール以上で終了する期待手数。

## API

`restart_die_road(trap,faces)`。マス $0,\ldots,N-1$ の罠を 0/1 で指定し、0 は安全とする。$N$ 以上に進むと終了。到達不能は `nullopt`、正だが数値範囲を超える場合は `overflow_error`。

## 計算量

時間 $O(N)$、空間 $O(\min(N,M))$（$M$ は面数）。

## なぜ正しいか

一度の帰還またはゴールまでを一区切りとする。各マスから一区切りに要する平均手数 $C$ とゴール確率 $p$ を後方から求めると答えは $C_0/p_0$。遷移は先の $M$ 個の正量の平均なので、二つのスタックによる区間和で減算による桁落ちを避ける。連続する罠が $M$ 個あればそこで完全に遮断され、なければ安全マスを辿る経路がある。

## 使用例

{% raw %}
~~~cpp
#include "daily/algorithm/RestartDieRoad.hpp"
#include <cassert>
int main() {
    using namespace eez::daily;
    std::vector<int> trap{0,1,0};auto ans=restart_die_road(trap,2);
    assert(ans && std::abs(*ans-3.L)<1e-12L);
}
~~~
{% endraw %}
