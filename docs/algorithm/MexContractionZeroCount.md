---
title: 区間を MEX 一個に縮めて指定個数の 0 を残す
documentation_of: ../../daily/algorithm/MexContractionZeroCount.hpp
---

任意の非空区間を一個の MEX に縮約し、最終列をちょうど M 個の 0 にする。 最小手数と、各 0 に対応する元区間・手数。

## API

`eez::daily::mex_contraction_zero_count(p,m,cell_budget)`

一点区間も選べる。MEX は含まれない最小非負整数。0 手の区間は元から 0 一個、1 手なら区間丸ごと、2 手なら丸ごと縮めてからその一個に再び MEX を取る。不正・不能は `std::nullopt`。表の既定予算 8,000,000 セルを超えると `std::length_error`。

**計算量：** $O(NM)$ 時間・空間。空列は定数。

## 使用例

~~~cpp
#include "daily/algorithm/MexContractionZeroCount.hpp"
#include <cassert>
#include <vector>
int main() {
    using namespace eez::daily;
    std::vector<int> p{0,2,0,3};
    auto a=mex_contraction_zero_count(p,2);
    assert(a && a->moves==2 && a->blocks.size()==2);
}
~~~

## 成立する理由

各最終 0 の由来は連続区間。最短手数は、単独の 0 は 0、0 を含まない区間は 1、それ以外は 2。0 を含む区間の MEX は正、次にその単独値の MEX が 0 になる。分割 DP の最終区間の左端候補を「最後の 0 より前か後か」で分け、各最小値を走査中に更新して二次の切れ目全探索を避ける。

**関連問題：** [Codeforces 2049A](https://codeforces.com/problemset/problem/2049/A)（元問題は最終個数を選んでよい）
