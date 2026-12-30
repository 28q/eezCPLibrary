---
title: 最大長の極大同値区間を最左優先で反復削除する順序
documentation_of: ../../daily/algorithm/LongestRunRemovalTrace.hpp
---

毎回、連続した同値要素が最も多い連を一つ消す。長さが並ぶなら最左を選び、左右を詰める。空になるまでの消去順を求める。

## API

`eez::daily::longest_run_removal_trace(a)`

各手の値・個数・元列での先頭添字。その手数は記録数に等しい。 つながった同値連は、元の列では途中が空いていても一つの連とみなす。 実装の添字上限は $N\le\lfloor\mathrm{INT\_MAX}/2\rfloor$（超過は `length_error`）。

**計算量：** $O(N\log N)$ 時間、$O(N)$ 空間。

## 使用例

~~~cpp
#include "daily/algorithm/LongestRunRemovalTrace.hpp"
#include <cassert>
#include <vector>
int main() {
    using namespace eez::daily;
    auto p=longest_run_removal_trace({2,5,5,2}); assert(p.size()==2 && p[0].value==5 && p[1].count==2 && p[1].first==0);
}
~~~

## 成立する理由

同値連を圧縮し、長さ降順・元位置昇順に管理する。消去で変わるのは左右隣が結合するかどうかだけなので、双方向の隣接と優先順位を局所的に直せばよい。

**関連問題：** [CF899E](https://codeforces.com/contest/899/problem/E)
