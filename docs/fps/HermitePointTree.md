---
title: Hermite 多点評価・補間
documentation_of: ../../daily/fps/HermitePointTree.hpp
---

`daily/fps/HermitePointTree.hpp` は、点 x ごとに `f(x+Z)` の低次係数を求め、
逆にその係数から多項式を復元します。通常の導関数を階乗で割るのではなく、
Hasse 係数を直接扱うので、重複度が標数以上でも利用できます。

## API

- `HermitePointTree<T,Convolve>(points,zero,one,convolve,max_total)`：
  入力は `Point{x,multiplicity}` の列。重複度は正で、総和の既定上限は400万です。
  係数型は厳密な体を想定します。`convolve(a,b)` は const 呼び出し可能で、
  低次から並ぶ `span<const T>` に対して長さ `a.size()+b.size()-1` のベクトルを返します。
- `size()` は点数、`total()` は全重複度、`offsets()` は累積重複度のビューです。
- `evaluate(coefficients)`：点 i の低次係数を `offsets()[i]` から重複度個、入力点順に返します。
  重複座標があっても評価できます。
- `interpolate(jets,inverse)`：同じ形式の係数列から次数が全重複度未満の多項式を復元します。
  返値は低次から全重複度個です。座標は相異なる必要があり、重複座標は例外です。
  `inverse(x)` は非零の体要素の逆元を返します。
  評価だけなら逆元は不要です。空の点列では評価・補間とも空です。

全重複度を D、点数を P、入力多項式の係数数を F、畳み込み費用を M とします。
構築は O(M(D) log P) です。
M(n)/n が非減少で通常の準線形畳み込みを用いる場合、
評価は O(M(max(F,D))+M(D) log D)、補間は
O(M(D) log D) に加え体の逆元1回です。点数 P は重複度の総和 D 以下です。
積木が保持する係数は O(D log P)。畳み込みの作業領域と最大サイズは
呼び出し側のバックエンドに依存します。

```cpp
#include <cassert>
#include <vector>
#include "daily/convolution/ntt998.hpp"
#include "daily/fps/HermitePointTree.hpp"

int main() {
    using namespace eez::daily;
    using ntt998::mint;
    using Tree = HermitePointTree<mint,decltype(&ntt998::convolution)>;
    const Tree::Point points[] = { {2,2}, {3,1} };
    const Tree tree(points,0,1,ntt998::convolution);
    const std::vector<mint> f{0,0,1};
    const auto jets = tree.evaluate(f); // At 2: 4 + 4Z + ...; at 3: 9 + ...
    assert(jets == std::vector<mint>({4,4,9}));
    assert(tree.interpolate(jets,[](mint x){return x.inv();}) == f);
}
```

Library Checker の通常の多点評価・補間はすべての重複度が1の場合です。
重複度2以上や小標数は別の独立テストで確認しています。
