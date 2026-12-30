---
title: 多項式の積木（Product Tree）による多点評価・補間
documentation_of: ../../daily/fps/PolynomialPointTree.hpp
---

固定した点列と多項式の係数列に対して、各点での値を求める。逆に、各点での値から所定の次数未満の多項式を求める。点の積木（product tree）を照会間で使い回せる。
係数は定数項から始まる昇順です。空の係数列はゼロ多項式を表します。

## API

- `PolynomialPointTree(points, zero, one, convolve)`：点列をコピーし、積木を構築します。
  `convolve(a, b)` は2つの `std::span<const T>` の畳み込みを返す const 呼び出し可能な関数です。
  返す `std::vector<T>` の長さは、末尾がゼロでも `a.size()+b.size()-1` としてください。
  実際に呼ばれたとき、長さが異なると `std::length_error` を送出します。短い積は組み込みの素朴な積を使います。
  空列の畳み込みは内部で処理します。係数型は可換環（`+`、`-`、`*`）を仮定します。
- `size()`：登録した点数。
- `product()` は全点の一次因子の積を返します。空積は 1 です。
- `difference_product()` は登録順のペア差の積 $\prod_{i<j}(x_i-x_j)$ を返します。
  時間 $O(M(n)\log^2 n)$、一時領域 $O(n)$（畳み込み領域を除く）。係数環の逆元は不要。詳細は [Difference Product](https://28q.github.io/eezCPLibrary/daily/fps/DifferenceProduct.hpp.html)。
- `weighted_sum(w)` は各点の一次因子を一つずつ除いた積の重み付き和を返します。重複点でも使えます。時間は補間と同じ上界です。
- `evaluate(coefficients)`：係数列を各登録点で評価し、元の点順に返します。重複点も利用でき、逆元は不要です。
- `interpolate(values, inverse)`：登録点で指定された値を取る、次数が点数未満の多項式を復元します。
  返す係数列の長さは点数と同じです。点を $x_i$、積を $P(X)=\prod_i(X-x_i)$ とすると、すべての $$P'(x_i)$$ が係数環で可逆である必要があります。体なら相異なる点で十分です。
  点が空でなければ `inverse(T)` を $$\prod_i P'(x_i)$$ に対して1回呼びます。補間値の個数が違うか、いずれかの $$P'(x_i)$$ が0なら `std::invalid_argument` を送出します。
  合成数法などで非零の非可逆元が含まれないことは、呼び出し側で保証してください。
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

点数を $n$、入力係数数を $L$、サイズ $k$ の畳み込み時間を $M(k)$ とします。
$M(k)/k$ が非減少かつ $n\ge2$ なら、構築・補間は $O(M(n)\log n)$、評価は $O(M(n)\log n+M(\max(n,L)))$。積木の保存は $O(n\log n)$。点が1個なら構築・補間は定数時間、評価は空でない係数列の長さに比例し、空の係数列では定数時間。
評価時にはこれに加えて、畳み込み作業領域を除き $O(n+L)$ の一時メモリを使います。点列が空なら構築・評価・空の値列の補間は定数時間です。

各節の多項式は、その節の点に対する `(X-x_i)` の積です。
評価はモニックな多項式による剰余を下に伝えます。反転すると除数の定数項が 1 なので、
商を Newton 法で計算する段でも係数の逆元は不要です。
補間では積を P として `y_i/P'(x_i)` をまとめて計算し、各節で左右の部分解に反対側の積を掛けて足します。

検証：[Multipoint Evaluation](https://judge.yosupo.jp/problem/multipoint_evaluation)、
[Polynomial Interpolation](https://judge.yosupo.jp/problem/polynomial_interpolation)。
