---
title: Newton 恒等式による対称式の変換
documentation_of: ../../daily/math/SymmetricPolynomialIdentities.hpp
---

## 問題

基本対称式の係数または累乗和が与えられる。Newton の恒等式を使い、累乗和・基本対称式・完全対称式に変換する。

## API

`power_sums_from_elementary<T>(e,n), complete_symmetric_from_elementary<T>(e,n), elementary_from_power_sums<F>(p)`

基本対称式と完全対称式は定数項 1 を含む。累乗和の添字 0 は一次の累乗和であり、変数個数は入力しない。
入力にない高次の基本対称式は 0 とみなす。前二者は除算不要。累乗和から基本対称式への逆方向では \(1,\ldots,n\) が単元でなければならない。
\(E\) は定数項を含めた基本対称式の入力長。

## 計算量

前二者 \(O(n\min(n+1,E))\)、逆方向 \(O(n^2)\)、領域 \(O(n+1)\)。

## 使用例

~~~cpp
#include "daily/math/SymmetricPolynomialIdentities.hpp"
#include <cassert>
#include <vector>
int main() {
    const std::vector<long long> e{1,5,6};
    const auto p=eez::daily::power_sums_from_elementary<long long>(e,3);
    const auto h=eez::daily::complete_symmetric_from_elementary<long long>(e,2);
    assert(p==std::vector<long long>({5,13,35}) && h==std::vector<long long>({1,5,19}));
}
~~~
