---
title: 接頭累積長に対する等差数列報酬を最大化する区間右端
documentation_of: ../../daily/algorithm/DecliningTrackRewardIndex.hpp
---

正整数列 A と開始添字 l、整数 U が与えられる。l≤r を満たす右端 r を選び、区間 [l,r] の総和 S に対する等差数列 U+(U−1)+…+(U−S+1) を最大化する右端を求める。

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
