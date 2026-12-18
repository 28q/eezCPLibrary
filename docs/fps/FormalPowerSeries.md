---
title: 形式的冪級数の逆元・対数・指数・冪・平方根
documentation_of: ../../daily/fps/FormalPowerSeries.hpp
---

## 問題

係数列と必要な長さ \(N\) が与えられる。指定した形式的冪級数の演算結果を \(x^N\) 未満の係数で求める。

## API

`FormalPowerSeries<F,Conv>(conv), multiply, inverse, logarithm, exponential, power, square_root`

入力は低次から並べた `std::span<const F>`。省略係数は0で、結果は指定長の `std::vector<F>`。精度0なら各演算は空列を返す。畳み込みは係数の span 2個から通常の積を返し、末尾の零は省略できる。
`inverse` は単元の定数項、`logarithm` は定数項 1、`exponential` は定数項 0 が必要。
対数・指数では精度未満の各正整数が単元であること。冪は `power(a,k,n)` で、指数は `std::uint64_t`。0乗は1、1乗は切り詰め・零詰めだけ。先頭次数 \(v\) の移動後に計算が残る場合は先頭非零係数と、正規化後の精度 \(n-kv\) 未満の正整数が単元であること。
`square_root(a,n,choose)` の `choose` は先頭非零係数の平方根1個を `std::optional<F>` で返す。最初の非零次数が奇数、根なし、またはコールバックが誤った根を返せば `std::nullopt`。非零の入力には2が単元であること、Newton 更新を要する場合には選んだ根も単元であることが必要。零に切り詰まる入力には零列を返す。単元不足と `nullopt` は別扱い。
\(M(N)\) は長さ \(N\) の畳み込み時間。\(M(N)/N\) が非減少のときの計算量で、冪の先頭定数の累乗には別途 \(O(\log(k+2))\) 環演算。

## 計算量

時間 \(O(M(N))\)、補助領域 \(O(N)\) と畳み込み領域。係数型の逆元やスカラー平方根選択の費用は別。

## 使用例

~~~cpp
#include "daily/fps/FormalPowerSeries.hpp"
#include "daily/convolution/ntt998.hpp"
#include <cassert>
#include <vector>
int main() {
    namespace ntt=eez::daily::ntt998;
    eez::daily::FormalPowerSeries<ntt::mint,decltype(&ntt::convolution)> fps(&ntt::convolution);
    const std::vector<ntt::mint> a{1,1};
    assert(fps.power(a,3,4)==std::vector<ntt::mint>({1,3,3,1}));
}
~~~
