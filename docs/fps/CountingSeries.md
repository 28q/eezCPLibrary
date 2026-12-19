---
title: 部分和の個数・Euler 変換・Stirling 数・Bell 数と母関数
documentation_of: ../../daily/fps/CountingSeries.hpp
---

## 問題

部分和ごとの選び方や、順列の巡回数・集合分割のブロック数ごとの個数を法 998244353 で一括して求める。

## API

名前空間は `eez::daily::fps998`。個数の列挙は上限 S または n を含む。戻り値は `Series`。

- `subset_sum_count(w,S)` は各品物を 0/1 個選ぶ Sharp P Subset Sum。同じ重さでも添字で区別する。
- `weighted_subset_sum_count(w,S,take,skip=1)` は各品物を取る重みと見送る重みを指定し、$\\prod_i(\\mathrm{skip}+\\mathrm{take}\\,x^{w_i})$ を S 次まで求める。重さは非負。skip が 0 の場合も使える。
- `bounded_subset_sum_count(w,cap,S)` は各種類を 0 から cap[i] 個まで選ぶ。同じ種類の個体は区別しない。重さと上限は非負の整数 vector。重さ 0 も扱える。
- `unbounded_subset_sum_count(w,S)` は個数無制限で、重さは正に限る。
- `stirling_first_row(n[,signed_first]), stirling_second_row(n)` は k=0 から n までの第 1 種・第 2 種 Stirling 数。第 1 種は既定で符号なし、true で符号付き。
- `stirling_first_column(n,k[,signed_first]), stirling_second_column(n,k)` は k 固定で行 0 から n を列挙する。
- `partition_numbers(n), bell_numbers(n)` は整数分割数と集合分割数。
- `to_egf(a), from_egf(a)` は係数 i を i! で割る操作と掛ける操作。
- 以下の母関数操作は入力長で打ち切る。入力の定数項は 0、逆 Euler 変換のみ 1。
- `euler_transform(a)` または `mset(a)` は $\\prod_{i\\ge1}(1-x^i)^{-a_i}$。`inverse_euler_transform(f)` はこの f から a を復元する。
- `pset(a)` は $\\prod_{i\\ge1}(1+x^i)^{a_i}$。`seq(a)` は空列を含む列、`cycle(a)` は回転を同一視した空でない巡回列の通常母関数。
- `labeled_set(a), labeled_cycle(a)` は指数型母関数 a から集合と空でない巡回列の指数型母関数を返す。

## 計算量

重みが M 個なら部分和は $O(M+S\\log S)$ 時間、$O(S)$ 追加領域。
EGF 変換は線形。ほかは長さ N に対して $O(N\\log N)$ 時間、$O(N)$ 追加領域。
個数列挙の上限は $2^{22}-1$。一般の母関数も各畳み込みの全長が $2^{23}$ 以内であること。

## 使用例

~~~cpp
#include "daily/fps/CountingSeries.hpp"
#include <cassert>
int main() {
    using namespace eez::daily::fps998;
    std::vector<int> w{1,1,2};
    assert(subset_sum_count(w,4)==Series({1,2,2,2,1}));
    assert(stirling_first_row(4)==Series({0,6,11,6,1}));
    assert(bell_numbers(4)[4]==15);
}
~~~
