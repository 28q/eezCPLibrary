---
title: 小さい素数を法とする大きな Stirling 数
documentation_of: ../../daily/math/SmallPrimeStirling.hpp
---

## 問題

固定の小さな素数 \\(p\\) と複数の \\((n,k)\\) に対して、
第 1 種または第 2 種 Stirling 数を \\(p\\) で割った余りを求める。
\\(n,k\\) は uint64_t まで扱う。

## API

- `SmallPrimeStirling(p,tables=StirlingPrimeTables::both,max_cells=25000000)`:
  \\(p\\) は 2 以上 65535 以下の素数。tables で first、second、both を選ぶ。
  選んだ三角表は1種類あたり $p(p+1)/2$ 個の `uint16_t`。合計係数数が `max_cells` を超えると `std::length_error`。
  予算に含めない階乗・逆階乗の長さ $p$ の表も使う。素数でない法や範囲外の法は `std::invalid_argument`。
- `signed_first(n,k)` / `unsigned_first(n,k)`: 符号付き・符号なし第 1 種。どちらも first の表を使う。
- `second(n,k)`：第2種。`modulus()` は法を返す。構築していない種類への照会は、値が0になる引数でも `std::logic_error`。

値は \\([0,p)\\) の最小非負剰余で返す。\\(k>n\\) はゼロ、\\(n=k=0\\) は 1。
前計算の大きさは \\(p\\) に依存し、大きな素数に対して二次サイズの表を避けるアルゴリズムではない。

## 計算量

前計算・保存領域は \\(O(p^2)\\)。各クエリは Lucas の定理で
\\(O(1+\log_p(n+1))\\) 時間。\\(p\\) 未満の細かな係数だけを漸化式で表にする。

第 1 種では下降階乗の長さ \\(p\\) のブロックが \\(x^p-x\\) になる。
\\(n=qp+r\\) とすると \\(x^q(x^{p-1}-1)^q\\) と長さ \\(r\\) の下降階乗の積なので、
求める指数に一致する尾部係数は高々二つ。第 2 種の生成関数
\\(\sum_{n\ge k}S(n,k)x^{n-k}=\prod_{j=1}^{k}(1-jx)^{-1}\\) では、
長さ \\(p\\) の分母ブロックを \\(1-x^{p-1}\\) に置き換える。
残りの分母を補完すると、同じく小さな係数と二項係数だけで照会できる。

[Library Checker: 第 1 種](https://judge.yosupo.jp/problem/stirling_number_of_the_first_kind_small_p_large_n) と
[第 2 種](https://judge.yosupo.jp/problem/stirling_number_of_the_second_kind_small_p_large_n) の公式生成ケースで確認した。

## 使用例

~~~cpp
#include "daily/math/SmallPrimeStirling.hpp"
#include <cassert>
int main() {
    const eez::daily::SmallPrimeStirling plan(5);
    assert(plan.signed_first(3,2)==2); // -3 mod 5
    assert(plan.unsigned_first(3,2)==3);
    assert(plan.second(5,2)==0);      // 15 mod 5
}
~~~
