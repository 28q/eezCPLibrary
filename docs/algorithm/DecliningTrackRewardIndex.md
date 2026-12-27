---
title: 得点が一歩ずつ下がる練習の最適終了区間を引く
documentation_of: ../../daily/algorithm/DecliningTrackRewardIndex.hpp
---

各トラックは正の区画数を持つ。指定トラックから連続して一つ以上を最後まで走り、最初の区画で $U$ 点、以後は前区画より一点ずつ少なく得る。最適な終了位置を求める。

## API

`eez::daily::DecliningTrackRewardIndex(a); finish(start,u)`

最適な0始まりの最終トラックと通過区画数。同点なら最左。 トラック長は正、最初の報酬は任意の int。非常に長い場合でも二次得点を直接乗算しない。 実装の添字上限は $N\le\lfloor\mathrm{INT\_MAX}/2\rfloor$（超過は `length_error`）。

**計算量：** 構築 $O(N)$ 時間・空間、問い合わせ $O(\log N)$。

## 使用例

~~~cpp
#include "daily/algorithm/DecliningTrackRewardIndex.hpp"
#include <cassert>
#include <vector>
int main() {
    using namespace eez::daily;
    DecliningTrackRewardIndex p({2,3,2}); auto q=p.finish(0,4); assert(q.first==1 && q.second==5);
}
~~~

## 成立する理由

通過数 $t$ の得点は $t(2U+1-t)/2$ なので、$2t$ が $2U+1$ に最も近い終了候補が最適。累積区画数は厳密増加であり、境界の前後二つだけを比較すればよい。

**関連問題：** [CF1933E](https://codeforces.com/contest/1933/problem/E)
