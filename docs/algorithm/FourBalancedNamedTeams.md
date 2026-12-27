---
title: 四つの名前付き非空チームに分け、二組それぞれの戦力を一致させる割当数を求める
documentation_of: ../../daily/algorithm/FourBalancedNamedTeams.hpp
---

各人は正の整数戦力を持つ。全員を四つの区別する非空チームに配り、AとBの戦力合計、CとDの戦力合計をそれぞれ等しくする。 条件を満たす割当数を指定法で返す。

## API

`four_balanced_named_teams(weights,mod,sum_cap)`。正の32ビット戦力、任意の正の32ビット法。全戦力和の既定上限は100万。人数4未満なら0。

~~~cpp
#include "daily/algorithm/FourBalancedNamedTeams.hpp"
#include <cassert>
#include <vector>
int main() {
    using namespace eez::daily;
    std::vector<std::uint32_t>a{1,1,2,2}; assert(four_balanced_named_teams(a)==8);
}
~~~

## 正当性と計算量

各人に二つの独立な符号を付け、$(+,+),(-,-),(+,-),(-,+)$ をA,B,C,Dに対応させる。各符号列の重み付き和が両方0なら二組の等和と同値。等しい二分の符号列数を $Z$ とすれば空許可の答えは $Z^2$。正の戦力なので一組の片側が空なら両側空で、二つの空組の場合を各 $Z$ 通り引く。$Z$ は半分の和の部分集合DPで求まる。

戦力和 $S$ に対し時間 $O(NS)$、空間 $O(S)$。
