---
title: 反復訪問時の状態反転で左方遷移を行う一次元経路の到達時刻
documentation_of: ../../daily/algorithm/TogglePortalLineCrossing.hpp
---

## 問題

右への単位移動中、開いているポータルでは所定の左方に戻る。各ポータルを踏む度に状態を反転するとき、最後を越える時刻を法付きで求める。

## API

`toggle_portal_line_crossing(portals, mod=998244353)`。`LineTogglePortal{at,back,active}`。位置は正に厳密昇順、$0\le back<at$。着地した位置にもポータルがあれば到着とみなす。ポータルが無ければ位置 1 の到着時刻。任意の正の 32 bit 法を指定可。

## 計算量

$N$ 個に対して時間 $O(N\log N)$、空間 $O(N)$。

## なぜ正しいか

初めてポータルを右へ抜けた時点で、そのポータルは必ず有効である。有効状態から発動して同じ場所を右へ抜けるまでの余分な時間は、戻る距離と、着地点以上・今の位置未満にある全ポータルの余分時間の和。これを位置順の累積和で得る。初回通過で追加されるのは初期状態が有効だったポータルの分だけなので、通常の歩行時間にそれらを足す。

## 使用例

{% raw %}
~~~cpp
#include "daily/algorithm/TogglePortalLineCrossing.hpp"
#include <cassert>
int main() {
    using namespace eez::daily;
    assert(toggle_portal_line_crossing({{2,0,true},{5,1,true}},100)==14);
}
~~~
{% endraw %}
