---
title: 順列の後続遷移の指定歩数以内での最大累積重み
documentation_of: ../../daily/algorithm/CyclicSuccessorWalkPrize.hpp
---

## 問題

後続駅を表す順列と各駅の得点、正の手数上限 $K$ が与えられる。任意の駅から後続へ一歩以上 $K$ 歩以下進み、到着した駅の得点和を最大化する。

## API

`solve(next, score, k)` に 0 始まり順列、符号付き 32 ビット得点、正の 32 ビット手数を渡す。非空の順列に対する最大得点を符号付き 64 ビットで返す。

## 計算量

時間・空間 $O(N)$。$K$ の値には依存しない。

## なぜ正しいか

各閉路で、長さ上限のある空でない円環部分和の最大値は二周の累積和と単調キューで求まる。閉路和が正でなければ一周を超えて得しない。正なら $K=qL+r$ として、$q$ 周と高々 $r$ 手、または $q-1$ 周と高々 $L$ 手のどちらかで最適になる。全閉路の最大を取る。

## 使用例

{% raw %}
~~~cpp
#include "daily/algorithm/CyclicSuccessorWalkPrize.hpp"
#include <cassert>
int main() {
    using namespace eez::daily;
    std::vector<int> p{1,0}; std::vector<std::int32_t> s{10,-7};
    assert(CyclicSuccessorWalkPrize::solve(p,s,3)==13);
}
~~~
{% endraw %}
