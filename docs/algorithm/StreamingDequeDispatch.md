---
title: Deque の片端挿入・両端削除による指定列変換
documentation_of: ../../daily/algorithm/StreamingDequeDispatch.hpp
---

## 問題

番号が異なる車両の到着順 $P$ と出庫順 $Q$ が与えられる。右端からの入庫と両端からの出庫を交互に行って $Q$ を作れるか求める。

## API

`streaming_deque_dispatch(p,q)` は可否・入庫と左右出庫の手順を返す。

P は次車の右端への入庫、L/R は左端/右端からの出庫。最初から全車が入っている問題ではない。重複番号には対応しない。

車両番号は各列内で相異なること。長さまたは番号集合の不一致は `nullopt`。

## 計算量

$N$ は入力要素数。 時間 $O(N\log N)$、領域 $O(N)$。

## なぜ正しいか

次の必要車が現れるまでの入庫は強制。必要車が既に端なら、他車を先に入れる利点はなく、必要車を先に出してよい。内部に埋まった必要車は右端に追加するだけでは露出しない。

## 使用例

{% raw %}
~~~cpp
#include "daily/algorithm/StreamingDequeDispatch.hpp"
#include <cassert>
int main() {
    using namespace eez::daily;
    std::vector<int> p{0,1,2,3}, q{2,0,3,1};
    auto ops=streaming_deque_dispatch(p,q); assert(ops && ops->size()==8);
}
~~~
{% endraw %}
