---
title: 順列の K 乗根の構成
documentation_of: ../../daily/math/PermutationKthRoot.hpp
---

## 問題

順列 \(p\) と非負整数 \(K\) が与えられる。\(q^K=p\) を満たす順列 \(q\) を求める。

## API

`permutation_kth_root(p,k)`

入力は0始まりの行き先を並べた `span<const size_t>` と `uint64_t` の指数。解は同じ形式の `vector<size_t>`。
行き先が範囲外、または重複すれば `std::invalid_argument`。根がなければ `nullopt`。空順列は有効で、根も空。
指数0では入力が恒等順列のときだけ根が存在し、この実装は恒等順列を返す。指数1では入力のコピーを返す。
長さごとに、互除法で \(K\) から該当の素因数をすべて除き、必要な束の大きさを求める。素因数分解は不要。

[Codeforces 612E: Square Root of Permutation](https://codeforces.com/problemset/problem/612/E) は \(K=2\) の例。

## 計算量

固定 64 ビット幅で時間・領域 \(O(N)\)。

## 使用例

~~~cpp
#include "daily/math/PermutationKthRoot.hpp"
#include <cassert>
#include <vector>
int main() {
    const std::vector<std::size_t> p{1,0,3,2};
    const auto q=eez::daily::permutation_kth_root(p,2).value();
    for(std::size_t i=0;i<p.size();++i) assert(q[q[i]]==p[i]);
}
~~~
