---
title: 同じ重さを分けずに三階級へ分け、全階級の人数を二冪にする追加人数を最小化する
documentation_of: ../../daily/algorithm/ThreePowerWeightDivisions.hpp
---

重さで整列した参加者を二つの境界で三階級に分ける。同じ重さの人は同じ階級に入り、空の階級も許す。各階級に新しい人を補充し、最終人数を正の二冪にする。 最少追加人数と各階級の元人数・追加人数を返す。

## API

`three_power_weight_divisions(weights)`。整数の重さ、50万人以下。追加した人には好きな階級に合う重さを選べる。

~~~cpp
#include "daily/algorithm/ThreePowerWeightDivisions.hpp"
#include <cassert>
#include <vector>
int main() {
    using namespace eez::daily;
    std::vector<std::int32_t>a{3,1,2,1};assert(three_power_weight_divisions(a).added==0);
}
~~~

## 正当性と計算量

切れ目は種類ごとの累積人数上だけを選べる。中央階級の目標二冪を固定し、左境界ごとにその人数以下で最も右の境界まで取ると、中央の補充後人数は増えず右階級は小さくなる。左右境界はともに単調に動かせる。空でも目標は1人。

人数 $N$、種類数 $D$ に対し時間 $O(N\log N+D\log(N+2))$、空間 $O(N)$。
