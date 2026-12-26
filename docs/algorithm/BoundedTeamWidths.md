---
title: 人数に上下限のある班で最大値と最小値の差の合計を最小化する
documentation_of: ../../daily/algorithm/BoundedTeamWidths.hpp
---

技能値つきの全員を、各班が $L$ 人以上 $U$ 人以下になるように分ける。各班の費用は技能の最大値と最小値の差。 最小総費用とその班分けを求める。

## API

`minimum_bounded_team_widths(skill,lo,hi)` は `optional<WidthTeamPlan>`。各班を元配列の 0 始まりの添字で返す。空入力の最適値は 0、未達なら `nullopt`。$1\le L\le U$、人数は $2^{32}-1$ 未満、各技能は非負32ビット。

~~~cpp
#include "daily/algorithm/BoundedTeamWidths.hpp"
#include <cassert>
#include <vector>
int main() {
    using namespace eez::daily;
    std::vector<std::uint32_t> a{1,2,9,10,12};
    auto p=minimum_bounded_team_widths(a,2,3);
    assert(p && p->cost==4 && p->teams.size()==2);
}
~~~

## 正当性と計算量

技能順の各隣接ギャップの長さは、その両側にまたがる班の数だけ総費用に寄与する。どの班もまたがないギャップで切った各部分内で、元の各班人数を保ったまま連続区間に再分割すると、新しい寄与回数は元以下。従って連続班だけでよい。先頭 $j$ 人までの最小費用は、直前の班の開始 $i\in[j-U,j-L]$ に対して $dp_i-a_i$ を最小化すれば得られる。単調キューでこの区間最小と復元先を保持する。

人数 $N$ に対して整列込みで時間 $O(N\log N)$、追加空間 $O(N)$。
