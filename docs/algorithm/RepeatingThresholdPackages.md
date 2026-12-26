---
title: 円環を順に消費する定量箱詰めの第K箱
documentation_of: ../../daily/algorithm/RepeatingThresholdPackages.hpp
---

正の重さが円環上に並ぶ。位置 0 から順に取り、合計が指定量以上に初めて達したら一箱を終えて、次の位置から続ける。第 $K$ 箱を求める。

## API

`eez::daily::RepeatingThresholdPackages(weights, target); at(k)`

最初の位置（0 始まり）と入った個数。第何箱かは 1 始まり。 円環は非空、重さと目標は正。0 番目の照会や不正入力は `invalid_argument`。目標と照会番号は `uint64_t`。 実装の添字上限は $N\le\lfloor\mathrm{INT\_MAX}/2\rfloor$（超過は `length_error`）。

**計算量：** 構築時間・領域 $O(N)$、1 問 $O(1)$。

## 使用例

~~~cpp
#include "daily/algorithm/RepeatingThresholdPackages.hpp"
#include <cassert>
#include <vector>
int main() {
    using namespace eez::daily;
    RepeatingThresholdPackages p({3,4,1},5); assert(p.at(1).count==2 && p.at(2).count==3);
}
~~~

## 成立する理由

どの開始点からも共通数の完全な周を先に消費でき、残りは 1 周分以下。尺取りで各開始点の箱の個数と次の開始点を線形時間で求める。位置 0 からの遷移は有限な関数グラフの一本の軌道であり、最初の重複で得た前置部と周期により任意の箱番号へ飛べる。

**関連問題：** [ABC258E](https://atcoder.jp/contests/abc258/tasks/abc258_e)
