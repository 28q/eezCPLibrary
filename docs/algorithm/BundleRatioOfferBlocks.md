---
title: b[i]|x かつ x|a[i]b[i] を満たす共通 x ごとの最小区間分割
documentation_of: ../../daily/algorithm/BundleRatioOfferBlocks.hpp
---

正整数の組 $(a_i,b_i)$ の列を最少個数の連続区間に分ける。各区間では共通の正整数 $x$ を選び、その区間の全ての組に対して $b_i\mid x$ かつ $x\mid a_i b_i$ を満たすこと。

## API

`eez::daily::bundle_ratio_offer_blocks(offers)`

最少区間分割の各右端と、区間ごとの実現可能な共通倍数。 各ペア `(a_i,b_i)` は正の int。0 以下は `invalid_argument`。 実装の添字上限は $N\le\lfloor\mathrm{INT\_MAX}/2\rfloor$（超過は `length_error`）。

**計算量：** $U=\max_i a_i b_i$ として時間 $O(N\log(U+1))$、出力込みの領域 $O(N)$。

## 使用例

~~~cpp
#include "daily/algorithm/BundleRatioOfferBlocks.hpp"
#include <cassert>
#include <vector>
int main() {
    using namespace eez::daily;
    auto p=bundle_ratio_offer_blocks({ {2,3},{3,2},{1,5} }); assert(p.size()==2 && p[0].common==6);
}
~~~

## 成立する理由

共通の値が存在する必要十分条件は、全ての $b_i$ の LCM が全ての $a_i b_i$ の GCD を割ること。伸ばすと LCM は減らず GCD は増えない（整除の意味で単調）ため、初めて失敗する直前で切る貪欲が最少区間数を達成する。LCM は GCD を超えるかを先に除算で判定し、64-bit をはみ出す乗算をしない。

**関連問題：** [CF1798C](https://codeforces.com/problemset/problem/1798/C)
