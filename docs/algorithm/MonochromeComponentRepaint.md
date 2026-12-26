---
title: 指定点の単色連を塗り替えて任意色の個数を答える
documentation_of: ../../daily/algorithm/MonochromeComponentRepaint.hpp
---

整数色列に対し、「指定位置を含む極大な同色区間全体を指定色に塗る」と「指定色の点数を返す」を順次行う。

## API

`eez::daily::MonochromeComponentRepaint(a); paint(i, color); count(color); color_at(i)`

`paint(i,v)`、`count(v)`、`color_at(i)` で更新と状態参照を行う。 初期色は任意で重複可。0 始まり、不正位置は `out_of_range`。 実装の添字上限は $N\le\lfloor\mathrm{INT\_MAX}/2\rfloor$（超過は `length_error`）。

**計算量：** 構築 $O(N\log N)$、塗り替え $O(\log N)$ 償却、色数 $O(\log N)$、位置の色 $O(\alpha(N))$ 償却、領域 $O(N)$。

## 使用例

~~~cpp
#include "daily/algorithm/MonochromeComponentRepaint.hpp"
#include <cassert>
#include <vector>
int main() {
    using namespace eez::daily;
    MonochromeComponentRepaint p({1,2,2,1}); p.paint(1,1); assert(p.count(1)==4 && p.color_at(2)==1);
}
~~~

## 成立する理由

同色成分を丸ごと塗るので既存の区間が割れることはなく、両隣とだけ併合が必要になる。Union-Find に端点・大きさ・色を持ち、点数は旧色からその大きさを引き、新色に足す。隣との併合では色別の総数は変わらない。

**関連問題：** [ABC380E](https://atcoder.jp/contests/abc380/tasks/abc380_e)
