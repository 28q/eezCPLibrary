---
title: 片方の袋の値を更新し、二袋から一品ずつ選んだ和が指定値になる対数を答える
documentation_of: ../../daily/algorithm/ChangingTwoListPairSums.hpp
---

第1列は固定し、第2列では添字を指定して値を変更する。各照会では別々の列から一品ずつ取り和を $T$ にする。 現在の入力に対し条件を満たす添字対の総数を返す。

## API

`ChangingTwoListPairSums(first,second)`、`set(i,x),add(i,delta),count(target)`。値は符号付き32ビット、各列長は32ビット以下。

~~~cpp
#include "daily/algorithm/ChangingTwoListPairSums.hpp"
#include <cassert>
#include <vector>
int main() {
    using namespace eez::daily;
    std::vector<std::int32_t>a{1,1},b{2,3}; ChangingTwoListPairSums m(a,b); assert(m.count(3)==2); m.add(0,1); assert(m.count(4)==4);
}
~~~

## 正当性と計算量

各袋の値ごとの重複数を保持する。片側を変更すると古い値と新しい値の二つの度数だけが変わる。照会では小さい種類数の袋の値 $x$ ごとに、反対の袋の $T-x$ の度数との積を加える。

異なる値の数を $A,B$ として更新 $O(\log(B+2))$、照会 $O(\min(A,B)\log(\max(A,B)+2))$、空間 $O(A+B+N_2)$。
