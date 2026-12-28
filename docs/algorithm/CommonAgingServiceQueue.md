---
title: 待ち時間に比例して優先度が増す待ち行列を処理する
documentation_of: ../../daily/algorithm/CommonAgingServiceQueue.hpp
---

客が到着時刻・基準優先度・名前付きで到着する。優先度は全員共通の係数で時刻とともに増え、任意に離脱できる。 呼出しのたびに優先度が最大、同点なら辞書順で最小の名前を取り除く。

## API

<code>CommonAgingServiceQueue(rate)</code> に <code>arrive(t,name,base), leave(name), serve()</code>。時刻は呼出し順、到着時刻・優先度・係数は非負31ビット。空の呼出しは nullopt。

~~~cpp
#include "daily/algorithm/CommonAgingServiceQueue.hpp"
#include <cassert>
#include <vector>
int main() {
    using namespace eez::daily;
    CommonAgingServiceQueue q(5);q.arrive(10,"A",5);q.arrive(15,"B",15);assert(q.serve()=="A");
}
~~~

## 正当性と計算量

時刻 $t$ の優先度は $base-rate\cdot arrival+rate\cdot t$。最後の項は全員共通なので、到着時に作った順位キーを変える必要はない。

各操作 $O(\log N)$、空間 $O(N)$。名前の長さは定数とした。
