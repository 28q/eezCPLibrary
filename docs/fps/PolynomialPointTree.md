---
title: 積木による多点評価・補間
documentation_of: //daily/fps/PolynomialPointTree.hpp
---

固定した点列に対し、多項式の積木（product tree）を使い回して多点評価と補間を行います。
係数は定数項から始まる昇順です。空の係数列はゼロ多項式を表します。

## API

- `PolynomialPointTree(points, zero, one, convolve)`：点列をコピーし、積木を構築します。
  `convolve(a, b)` は2つの `std::span<const T>` の畳み込みを返す const 呼び出し可能な関数です。
  返す `std::vector<T>` の長さは、末尾がゼロでも `a.size()+b.size()-1` としてください。
  長さが異なる場合は `std::length_error` を送出します。
  空列の畳み込みは内部で処理します。係数型は可換環（`+`、`-`、`*`）を仮定します。
- `size()`：登録した点数。
- `evaluate(coefficients)`：係数列を各登録点で評価し、元の点順に返します。重複点も利用でき、逆元は不要です。
- `interpolate(values, inverse)`：登録点で指定された値を取る、次数が点数未満の多項式を復元します。
  返す係数列の長さは点数と同じです。係数は体、点は相異なる必要があります。
  空でない場合、`inverse(T)` は非ゼロ元を1回だけ反転します。補間値の個数が違うか、
  根の重複により導関数がいずれかの点でゼロになると `std::invalid_argument` を送出します。
  空の点列に空の入力を渡した場合は空を返します。

```cpp
#include "daily/convolution/ntt998.hpp"
#include "daily/fps/PolynomialPointTree.hpp"
#include <cassert>
#include <span>
#include <vector>

int main() {
    using namespace eez::daily;
    using ntt998::mint;
    const std::vector<mint> x{0, 2, 3}, f{4, 1, 5};
    const PolynomialPointTree tree(std::span<const mint>(x), mint(0), mint(1), ntt998::convolution);
    const auto y = tree.evaluate(f);
    assert(y[1] == 26);
    assert(tree.interpolate(y, [](mint e) { return e.inv(); }) == f);
}
```

## 計算量

点数を n、入力係数数を L、サイズ k の畳み込み時間を M(k) とします。
M(k)/k が非減少なら、構築・補間は `O(M(n) log(n+1))`、
評価は `O(M(n) log(n+1) + M(max(n,L)))` です。保存メモリは `O(n log(n+1))` です。
評価時にはこれに加えて、畳み込み作業領域を除き O(n+L) の一時メモリを使います。

各節の多項式は、その節の点に対する `(X-x_i)` の積です。
評価はモニックな多項式による剰余を下に伝えます。反転すると除数の定数項が 1 なので、
商を Newton 法で計算する段でも係数の逆元は不要です。
補間では積を P として `y_i/P'(x_i)` をまとめて計算し、各節で左右の部分解に反対側の積を掛けて足します。

検証：[Multipoint Evaluation](https://judge.yosupo.jp/problem/multipoint_evaluation)、
[Polynomial Interpolation](https://judge.yosupo.jp/problem/polynomial_interpolation)。
