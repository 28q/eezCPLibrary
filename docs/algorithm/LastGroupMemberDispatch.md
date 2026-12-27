---
title: 班の残り一人も呼ぶ規則で必要になる最小の招集集合
documentation_of: ../../daily/algorithm/LastGroupMemberDispatch.hpp
---

## 問題

複数の班と初期参加者が与えられる。班内で未参加が一人になればその人を招集する。全ての班で規則を満たす最小参加集合を求める。

## API

`members(n, groups, seed)` は最小集合を番号昇順で返す。班内の人は相異なる 0 始まりで、各班に二人以上必要。初期招集列の重複は許す。

## 計算量

名簿の記載総数を $L$、班数を $G$、初期列長を $S$ として時間 $O(N+G+L+S)$、空間 $O(N+G+L)$。

## なぜ正しいか

一人の追加で影響されるのは所属班だけである。各班の未招集数と未招集番号の XOR を持つと、人数が一になった瞬間に残る番号が分かる。新たに必要になった人だけをキューに入れる。取り込むのはいずれも規則により強制された人で、最後は規則を満たすため最小集合となる。

## 使用例

{% raw %}
~~~cpp
#include "daily/algorithm/LastGroupMemberDispatch.hpp"
#include <cassert>
int main() {
    using namespace eez::daily;
    std::vector<std::vector<int>> groups{{0,2},{2,3},{0,2,3,1}};std::vector<int> seed{0};
    assert(LastGroupMemberDispatch::members(5,groups,seed).size()==4);
}
~~~
{% endraw %}
