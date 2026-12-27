---
title: 毎分一台だけ補充できる電源で、全端末が観測時刻まで動く最小出力を求める
documentation_of: ../../daily/algorithm/SharedChargerSurvival.hpp
---

各端末は初期充電と毎分消費量を持つ。毎分、全端末が電力を消費する前に、選んだ高々一台へ固定量だけ補充できる。指定回数の消費直後まで全端末の残量を非負にする。 実現可能な最小の一回補充量を返し、出力をいくら上げても不可能なら解なし。

## API

`shared_charger_survival(devices,steps)`。各端末は64ビット初期量・32ビット毎分消費、ステップ上限100万。CF1132Dの $K$ 分は最終開始時点までなので $steps=K-1$。

~~~cpp
#include "daily/algorithm/SharedChargerSurvival.hpp"
#include <cassert>
#include <vector>
int main() {
    using namespace eez::daily;
    std::vector<std::pair<std::uint64_t,std::uint32_t>> a{ {0,2},{3,1} }; assert(shared_charger_survival(a,3)==2);
}
~~~

## 正当性と計算量

出力 $P$ である端末の第 $j+1$ 回の補充が必要な最終スロットは0始まりで $\lfloor(a_i+jP)/b_i\rfloor$。必要補充を単位時間の期限付き仕事として、期限 $t$ までの件数が $t+1$ 以下かを調べれば必要十分。同一端末の期限は非減少で丸め同率でも先から割当可能。件数が全ステップ数を超えたら列挙を打ち切る。最小出力を二分探索する。

端末数 $N$、ステップ数 $T$、最大消費 $B$ として時間 $O((N+T)\log(TB+2))$、空間 $O(T)$。
