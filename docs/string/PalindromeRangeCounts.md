---
title: 区間内に収まる回文部分列の個数
documentation_of: ../../daily/string/PalindromeRangeCounts.hpp
---

## 問題

固定列と複数の区間が与えられる。各区間に完全に収まる非空の連続部分列のうち、回文であるものの個数を求める。同じ内容でも位置が違えば別々に数える。

## API

- `palindrome_range_counts(s,queries)`：列と0始まり半開区間の列を渡す。各区間の答えを入力順の `uint64_t` 列で返す。
- 列は `size()` と添字アクセスを持ち、要素は `==` で比較する。既に構築した `Manacher` を列の代わりに渡してもよい。
- 空区間の答えは0。区間が不正なら例外。列長は $2^{31}-1$ 以下。

~~~cpp
#include "daily/string/PalindromeRangeCounts.hpp"
#include <cassert>
#include <string_view>
int main() {
    const std::pair<std::size_t,std::size_t> queries[] = { {0,3}, {0,2} };
    const auto r=eez::daily::palindrome_range_counts(std::string_view("aba"),queries);
    assert(r[0]==4 && r[1]==2);
}
~~~

## 計算量

列長を $N$、照会数を $Q$ として、時間 $O((N+Q)\log(N+2))$、追加領域 $O(N+Q)$。

Manacher の各半径を左半分では左端、右半分では右端で切る。完全な半径の和からの減少分を、事前にまとめた境界ごとに Fenwick 木で集計する。
