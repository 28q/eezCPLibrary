---
title: 待てる人数の違う客の到着順を選び、実際に並ぶ人数を最小化する
documentation_of: ../../daily/algorithm/PatienceLineMinimum.hpp
---

各客は到着時に並んでいる人数が自身の上限以下なら必ず列に入り、超えていれば立ち去る。列からは誰も出ない。 到着順を任意に選べるときの最少入列人数と、それを達成する到着順を返す。

## API

`patience_line_minimum(tolerance)`。上限は非負64ビット。0始まりの元添字の到着順を返す。

~~~cpp
#include "daily/algorithm/PatienceLineMinimum.hpp"
#include <cassert>
#include <vector>
int main() {
    using namespace eez::daily;
    std::vector<std::uint64_t>a{7,1,400,2,2}; assert(patience_line_minimum(a).joined==3);
}
~~~

## 正当性と計算量

許容人数の大きい順に並べると、最初の拒否以降は誰も加わらない。この順で $m$ 人が入ったなら、上限が少なくとも $m-1$ の人が $m$ 人以上いる。どの順でも最終人数が $m-1$ 以下なら彼らは全員入ってしまうので矛盾する。

時間 $O(N\log N)$、空間 $O(N)$。
