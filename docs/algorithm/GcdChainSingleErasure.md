---
title: 一点以下を消して隣接 GCD 列を非減少にする
documentation_of: ../../daily/algorithm/GcdChainSingleErasure.hpp
---

正整数列から高々一点を削除し、隣接二項の最大公約数を左から並べた列を非減少にできるか調べる。

## API

`eez::daily::gcd_chain_single_erasure(a)`

削除位置、削除不要なら -1、不能なら nullopt。 正整数のみ。長さ二以下なら隣接 GCD の降下は存在しない。 実装の添字上限は $N\le\lfloor\mathrm{INT\_MAX}/2\rfloor$（超過は `length_error`）。

**計算量：** $O(N\log(V+1))$ 時間、$O(1)$ 作業空間。

## 使用例

~~~cpp
#include "daily/algorithm/GcdChainSingleErasure.hpp"
#include <cassert>
#include <vector>
int main() {
    using namespace eez::daily;
    auto p=gcd_chain_single_erasure({6,10,7}); assert(p && *p>=0);
}
~~~

## 成立する理由

最初の GCD の降下を作る隣接三項をすべて残すと降下は必ず残る。従ってこの三候補だけを実際に飛ばし、変更によって生じた新しい辺を含めて列を検査する。

**関連問題：** [CF1980D](https://codeforces.com/contest/1980/problem/D)
