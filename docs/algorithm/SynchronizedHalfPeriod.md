---
title: 開始時刻が異なる同周期の点灯器すべてがオンになる最初の区間を求める
documentation_of: ../../daily/algorithm/SynchronizedHalfPeriod.hpp
---

各装置は指定された整数時刻に点灯し、その後は $K$ 時刻オン、$K$ 時刻オフを繰り返す。全装置設置後の整数時刻を考える。 全装置が点灯する最初の閉区間を返す、存在しなければ解なし。

## API

`synchronized_half_period(starts,k)`。開始時刻と $K$ は $10^{18}$ 以下、装置は一台以上、$K$ は正。

~~~cpp
#include "daily/algorithm/SynchronizedHalfPeriod.hpp"
#include <cassert>
#include <vector>
int main() {
    using namespace eez::daily;
    std::vector<std::uint64_t>a{1,2,3}; auto t=synchronized_half_period(a,3); assert(t && t->first==3 && t->second==3);
}
~~~

## 正当性と計算量

最後の開始時刻 $T$ の装置が点灯する最初の半周期 $[T,T+K-1]$ で十分。以後は全体が周期 $2K$ で繰り返す。この範囲で他装置のオン時刻は必ず一つの接頭区間か接尾区間になるため、位相差から両端だけを交差させる。

時間 $O(N)$、空間 $O(1)$。
