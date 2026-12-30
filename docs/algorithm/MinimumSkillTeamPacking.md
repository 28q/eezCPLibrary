---
title: グループサイズと最小値の積が閾値以上となるグループ数最大化
documentation_of: ../../daily/algorithm/MinimumSkillTeamPacking.hpp
---

各人の技能と基準値 $T$ に対し、同じ人を二度使わず、人数と最低技能の積が $T$ 以上のチームを作る。 作れる非空チームの最大数を求める。

## API

名前空間は `eez::daily`。`maximum_strong_teams(skills,threshold)`。使わない人がいてよい。$T=0$ なら全員を単独にする。 入力配列の各要素は `uint32_t`、長さは $2^{32}-1$ 以下（超過時は `length_error`）。

~~~cpp
#include "daily/algorithm/MinimumSkillTeamPacking.hpp"
#include <cassert>
#include <vector>
int main() {
    using namespace eez::daily;
    using A = std::vector<std::uint32_t>;
    assert(maximum_strong_teams(A{2,3,4,6},6)==2);
}
~~~

## 正当性と計算量

技能を降順に並べる。任意のチーム族の各チームを最低技能の降順に並べて、そのチームサイズ列の通りに強い側から割り当て直すと、各チームの最低技能は低下しない。従ってこの順で最も早く成立する時点で切ると、他の解の最初のチームより多くの人を消費しない。帰納的に最大となる。

人数 $N$ に対して時間 $O(N\log N)$、追加空間 $O(N)$。
