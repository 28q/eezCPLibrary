---
title: Newton 恒等式による対称式の変換
documentation_of: ../../daily/math/SymmetricPolynomialIdentities.hpp
---

## 問題

基本対称式の係数または累乗和が与えられる。Newton の恒等式を使い、累乗和・基本対称式・完全対称式に変換する。

## API

`power_sums_from_elementary<T>(e,n), complete_symmetric_from_elementary<T>(e,n), elementary_from_power_sums<F>(p)`

基本対称式を入力する2関数は、`e[0]=1` の非空配列を要求する。$n=0$ でもこの条件を満たさなければ `std::invalid_argument`。
累乗和は、添字0から一次・二次…と並ぶ長さ $n$ の配列（$p_0$ や変数個数は含まない）。
完全対称式と逆変換した基本対称式は、定数項1を含む長さ $n+1$ の配列。
入力にない高次の基本対称式は 0 とみなす。前二者は除算不要。累乗和から基本対称式への逆方向では $$1,\ldots,n$$ が単元でなければならない。零分母や、逆元として得た値を掛け戻して1にならない場合は `std::domain_error`。
$$E$$ は定数項を含めた基本対称式の入力長。

## 計算量

出力の係数数を $L=n+1$ とすると、前二者は $O(L\min(L,E))$、逆方向は $O(L^2)$、領域は $O(L)$。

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
