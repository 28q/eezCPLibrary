---
title: 現在の MEX を一点に代入して順列を作る
documentation_of: ../../daily/algorithm/MexPointPermutationRepair.hpp
---

現在の列にない最小の非負整数を一点に代入し、指定した順列に一致させる。 2N 手以下の構成。最小回数は保証しない。

## API

`eez::daily::mex_point_permutation_repair(p,q)`

P の値域は 0～N。Q は 0～N−1 の順列であること。不正入力は `std::nullopt`。各手 (index,value) は代入前の MEX を含む。 $N\ge\mathrm{INT\_MAX}$ は `std::length_error`。

**計算量：** $O(N\log(N+1))$ 時間、$O(N)$ 空間。

## 使用例

~~~cpp
#include "daily/algorithm/MexPointPermutationRepair.hpp"
#include <cassert>
#include <vector>
int main() {
    using namespace eez::daily;
    std::vector<int> p{1,0,2}, q{0,1,2};
    auto a=mex_point_permutation_repair(p,q);
    assert(a && a->size()<=6 && a->front().value==3);
}
~~~

## 成立する理由

MEX が $N$ 未満なら、その値の目標位置を埋める。正しく置いた位置を以降崩す必要はない。MEX が $N$ なら現在も順列であり、不一致位置に $N$ を置くと元の値が欠ける。その値の正しい位置が次に必ず確定するので、補助手数は確定手数以下。出現回数と欠けた値、不一致位置の集合で更新する。

**関連問題：** [CF 1375D: Replace by MEX](https://codeforces.com/problemset/problem/1375/D)（昇順を目標とする場合）
