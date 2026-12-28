---
title: 長大な循環待ち行列で、急ぎ客を先頭へ移しながら応対順を返す
documentation_of: ../../daily/algorithm/ExpeditedCyclicServiceQueue.hpp
---

番号 $1,\ldots,P$ の待ち行列で、「先頭を応対し末尾へ戻す」「指定番号を待ち順に無関係に先頭へ移す」を順次実行する。 応対した番号列を返す。

## API

`expedited_cyclic_service_queue(population,commands)`。命令は0が応対、正値は優先番号。人口は64ビット。

~~~cpp
#include "daily/algorithm/ExpeditedCyclicServiceQueue.hpp"
#include <cassert>
#include <vector>
int main() {
    using namespace eez::daily;
    std::vector<std::uint64_t>q{0,99,0,0};auto v=expedited_cyclic_service_queue(100,q);assert(v.size()==3&&v[0]==1&&v[1]==99&&v[2]==2);
}
~~~

## 正当性と計算量

通常応対は高々 $Q$ 回なので、元の先頭 $Q$ 人より後方の人は、明示的に優先指定されない限り現れない。明示されたときにだけ先頭に作成し、残りは双方向リストで順序を保つ。

命令数 $Q$ に対して時間 $O(Q\log Q)$、空間 $O(Q)$。
