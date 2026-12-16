---
title: 単項式基底と Newton 基底の相互変換
documentation_of: ../../daily/fps/NewtonBasisPlan.hpp
---

## API

- `NewtonBasisPlan<T,Convolve>(nodes,zero,one,convolve,max_nodes=4000000)`：
  固定した節点列を前処理します。順序が基底を決め、節点は重複しても構いません。
  第 i 基底は先頭 i 個の節点についての積 ∏(X−nodes[j]) です。
- `to_newton(coefficients)` は単項式基底から Newton 基底へ、
  `to_monomial(coefficients)` はその逆です。係数は低次順で、短い入力は末尾を0で埋めます。
  返値は常に節点数と同じ長さです。`size()` で節点数を取得できます。
- T は単位元つき可換環です。除算・階乗・節点差の逆元は不要です。
  `convolve(a,b)` は const 呼び出し可能で、結果長を `a.size()+b.size()-1` とします。
  場合により小さい積を直接計算します。

積木の左半分のモニック多項式で商と余りに分けて変換します。
逆方向では左半分の積と右側の係数多項式を掛け、左側を足します。
準線形な多項式積 M(N) を使うと構築・各変換は O(M(N) log(N+1))。
計画が保持する積木は O(N log(N+1)) 係数です。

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
