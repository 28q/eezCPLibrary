---
title: 容量制限付き複数スタックの指定順削除を実現する最少移し替え
documentation_of: ../../daily/algorithm/RestrictedContainerYard.hpp
---

## 問題

高さ上限がある複数の積み山に番号0からのコンテナがある。番号順に搬出し、次の番号をふさぐ山の最上段だけを他の山へ移す条件で、積み替え回数を最小化する。

## API

`restricted_container_yard(piles,height,max_states=100000)` は可否・最少回数の積み替え元と先を返す。

各山は底から上。全番号は0からの重複なしで16個まで、山も16本まで。露出した次番号は無料で搬出し、その後に返された (元山,先山) を順に実行する。一般の自由な積み替えモデルではない。探索上限超過は length_error。

## 計算量

$S$ は訪れた正規配置数、$K$ は山数、$N$ は箱数。 時間 $O(SK(KN+(K+N)\log(S+1)))$、領域 $O(S(K+N))$。

## なぜ正しいか

無料の搬出が可能なら先に全て行い、次の番号がふさがれた状態だけを正規形として記録する。1遷移ではその山の最上段を空きのある別の山に置く。以後同じ正規配置からは同じ搬出が可能なため、幅優先探索の距離が積み替えの最少回数である。

## 使用例

{% raw %}
~~~cpp
#include "daily/algorithm/RestrictedContainerYard.hpp"
#include <cassert>
int main() {
    using namespace eez::daily;
    std::vector<std::vector<int>> stacks{std::vector<int>{0,1},std::vector<int>{}};
    auto p=restricted_container_yard(stacks,2);assert(p && p->size()==1);
}
~~~
{% endraw %}
