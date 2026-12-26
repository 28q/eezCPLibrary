---
title: 点減速後の追従列車グループを求める
documentation_of: ../../daily/algorithm/PrefixRecordTrainGroups.hpp
---

各列車は前方の全車より速く走れない。指定車の上限速度を順次下げたとき、実速度が等しい連続グループを求める。

## API

`eez::daily::PrefixRecordTrainGroups(a); decrease_to(i,cap); group_count(); speed(i); leaders()`

グループ数・各位置の実速度・先頭位置列。 `decrease_to` は元の上限より大きい値を拒否。符号付き速度は相対的な大小として扱う。不正添字は `out_of_range`。 実装の添字上限は $N\le\lfloor\mathrm{INT\_MAX}/2\rfloor$（超過は `length_error`）。

**計算量：** 構築 $O(N\log N)$、更新列 $Q$ 回で $O((N+Q)\log N)$、速度参照 $O(\log N)$、先頭列の出力 $O(G)$。

## 使用例

~~~cpp
#include "daily/algorithm/PrefixRecordTrainGroups.hpp"
#include <cassert>
#include <vector>
int main() {
    using namespace eez::daily;
    PrefixRecordTrainGroups p({5,3,4,2}); assert(p.group_count()==3); p.decrease_to(0,3); assert(p.group_count()==2 && p.speed(2)==3);
}
~~~

## 成立する理由

実速度は先頭からの累積最小値に一致する。点を下げて新しい最小値になると、その右にある同値以上の記録だけが吸収される。一度除いた記録は次の点更新でしか再追加されない。

**関連問題：** [CF1690G](https://codeforces.com/problemset/problem/1690/G)
