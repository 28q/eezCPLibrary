---
title: 任意部分集合への同時 mod 加算で非減少列にする
documentation_of: ../../daily/algorithm/ParallelModuloIncrementSorting.hpp
---

一ラウンドに選んだ全ての点を 1 ずつ M を法として増加させ、列 P を非減少にする。 最短ラウンド数・各点の増加回数・完成列。

## API

`eez::daily::parallel_modulo_increment_sorting(p,mod)`

0≤P[i]<M、M>0。出力 uses[i] 回だけ最初のラウンドから各点を増やせばよい。不正値は std::nullopt。

**計算量：** $O(N\log(M+1))$ 時間、出力込み $O(N)$ 空間。

## 使用例

~~~cpp
#include "daily/algorithm/ParallelModuloIncrementSorting.hpp"
#include <cassert>
#include <vector>
int main() {
    using namespace eez::daily;
    std::vector<int> p{3,0,2};
    auto a=parallel_modulo_increment_sorting(p,4);
    assert(a && a->rounds==1 && a->uses[0]==1);
}
~~~

## 成立する理由

k ラウンドなら各位置の候補は x から時計回りに k 個進むまでの円弧。左から直前値以上の最小候補を選べば、後続の選択肢を最も多く残せる。折り返し部分を含むときだけ x より小さい値を選べることに注意して、この線形判定で k を二分探索する。
