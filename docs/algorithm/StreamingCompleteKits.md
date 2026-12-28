---
title: 必要数が種類ごとに決まったキットを、入荷のたびに完成させる
documentation_of: ../../daily/algorithm/StreamingCompleteKits.hpp
---

各種類の必要個数と、一点ずつ入荷する種類列が与えられる。全部の種類がそろうと即座に一組を作り、使わなかった在庫を繰り越す。 各入荷直後までに完成したキットの累積個数を返す。

## API

`streaming_complete_kits(need,arrivals)`。一種類以上、必要個数は全て正、種類IDは0始まり。

~~~cpp
#include "daily/algorithm/StreamingCompleteKits.hpp"
#include <cassert>
#include <vector>
int main() {
    using namespace eez::daily;
    std::vector<std::uint32_t> n{2,1};std::vector<std::size_t>a{0,1,0};auto z=streaming_complete_kits(n,a);assert(z[1]==0 && z[2]==1);
}
~~~

## 正当性と計算量

各種類の累積入荷数を必要個数で割った商の最小値が、その時点で作れる個数。一入荷で一種類の商だけが高々1増える。商別に種類数を持つと、現在の最小の種類がなくなる瞬間に最小商を一つ進められる。

種類数 $C$、入荷数 $N$ で時間・空間 $O(C+N)$。
