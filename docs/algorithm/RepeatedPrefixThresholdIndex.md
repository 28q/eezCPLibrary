---
title: 同じ列を反復して累積増加・減少が初めてしきい値に達する時刻
documentation_of: ../../daily/algorithm/RepeatedPrefixThresholdIndex.hpp
---

有限の整数列を周期的に繰り返して累積和を更新する。増加または減少が指定量に初めて達する時刻を繰り返し問い合わせる。

## API

`eez::daily::RepeatedPrefixThresholdIndex(a); gain(amount); loss(amount)`

到達なら既に終えた完全周期数と、到達周期内の0始まり位置。届かなければ nullopt。 量は正の int64_t。平坦・逆向きのドリフト、空の列も扱う。時刻を周期と位置に分けるため積のオーバーフローがない。 実装の添字上限は $N\le\lfloor\mathrm{INT\_MAX}/2\rfloor$（超過は `length_error`）。

**計算量：** 構築 $O(N)$ 時間・空間、各問 $O(\log N)$。

## 使用例

~~~cpp
#include "daily/algorithm/RepeatedPrefixThresholdIndex.hpp"
#include <cassert>
#include <vector>
int main() {
    using namespace eez::daily;
    RepeatedPrefixThresholdIndex p({2,-1}); auto r=p.gain(5); assert(r && r->cycles==3 && r->offset==0);
}
~~~

## 成立する理由

一周期での新記録だけを出現順に格納する。最初の周期で届かなければ全周期の増減量から、最初に到達可能となる周期を切り上げ除算で求める。残るしきい値を新記録配列から二分する。減少は符号を反転して同じ手続き。

**関連問題：** [CF1490G](https://codeforces.com/contest/1490/problem/G)
