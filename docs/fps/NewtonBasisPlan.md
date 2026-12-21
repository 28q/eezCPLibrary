---
title: 単項式基底と Newton 基底の相互変換
documentation_of: ../../daily/fps/NewtonBasisPlan.hpp
---

## 問題

固定した節点列と多項式の係数列に対して、単項式基底と Newton 基底の間で係数を変換する。

## API

- `NewtonBasisPlan<T,Convolve>(nodes,zero,one,convolve,max_nodes=4000000)`：
  固定した節点列を前処理します。順序が基底を決め、節点は重複しても構いません。
  第 $i$ 基底は $\prod_{j=0}^{i-1}(X-\mathrm{nodes}[j])$。節点数が予算を超えると `std::length_error`。
- `to_newton(coefficients)` は単項式基底から Newton 基底へ、
  `to_monomial(coefficients)` はその逆です。係数は低次順で、短い入力は末尾を0で埋めます。
  返値は常に節点数と同じ長さ。もっと長い係数列は、末尾の余分な項が0でも `std::invalid_argument`。節点数0なら空の係数列だけを受け付け、結果も空。`size()` で節点数を取得できます。
- T は単位元つき可換環です。除算・階乗・節点差の逆元は不要です。
  `convolve(a,b)` は const 呼び出し可能で、結果長を `a.size()+b.size()-1` とします。
  小さい積を直接計算することがある。実際に呼んだ畳み込みの結果長が異なる場合は `std::length_error`。

積木の左半分のモニック多項式で商と余りに分けて変換します。
逆方向では左半分の積と右側の係数多項式を掛け、左側を足します。
節点数 $N\ge2$ とし、多項式積の時間を $M(N)$ とする。準線形な積では構築・各変換は $O(M(N)\log N)$ 時間、積木の保存は $O(N\log N)$ 係数。$N\le1$ はいずれも定数。

節点 0,1,2,… を選ぶと下降階乗基底になり、第1種・第2種 Stirling 数は
それぞれ逆方向・順方向の特殊例です。

```cpp
#include <cassert>
#include "daily/convolution/ntt998.hpp"
#include "daily/fps/NewtonBasisPlan.hpp"
int main(){
    using namespace eez::daily;
    using ntt998::mint;
    const mint nodes[] = {1,1,2};
    const mint a[] = {1,-2,1};
    const NewtonBasisPlan<mint,decltype(&ntt998::convolution)> plan(nodes,0,1,ntt998::convolution);
    const auto b=plan.to_newton(a);
    assert(b[0]==0 && b[1]==0 && b[2]==1);
}
```
