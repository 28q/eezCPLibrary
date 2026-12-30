---
title: 円環上の各始点で容量 K の同値グループ M 個への最大割当数
documentation_of: ../../daily/algorithm/RotatingMonochromeBoxIntake.hpp
---

色番号列を円環上の任意の始点から1周走査する。到着した値を、同じ値だけを持つ空き容量のある群、なければ未使用群に割り当て、いずれもなければ除外する。容量 K の群 M 個への割当数を全始点について求める。

## API

`eez::daily::rotating_monochrome_box_intake(a,m,k)`

出力 i は元の i 番目を先頭にしたときの個数。 箱数は 0 以上、容量は正。色は任意の整数。 実装の添字上限は $N\le\lfloor\mathrm{INT\_MAX}/2\rfloor$（超過は `length_error`）。

**計算量：** $O(N\log N)$ 時間、$O(N)$ 空間。

## 使用例

~~~cpp
#include "daily/algorithm/RotatingMonochromeBoxIntake.hpp"
#include <cassert>
#include <vector>
int main() {
    using namespace eez::daily;
    auto q=rotating_monochrome_box_intake({1,2,1,1},1,2); assert(q==std::vector<int>({2,1,2,2}));
}
~~~

## 成立する理由

箱を使い切るまでの接頭区間内にある各色 $c$ 個には $\lceil c/K\rceil$ 箱が確保される。一周後の収容は、確保した容量とその色の全個数の小さい方。右端を単調に動かし、左端の色の箱数と寄与だけを更新する。

**関連問題：** [ABC337F](https://atcoder.jp/contests/abc337/tasks/abc337_f)
