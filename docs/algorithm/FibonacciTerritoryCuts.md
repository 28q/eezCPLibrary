---
title: フィボナッチ頂点数の二部分木への再帰分割
documentation_of: ../../daily/algorithm/FibonacciTerritoryCuts.hpp
---

## 問題

木を一本ずつ切り、切るたびにできる各区域の駅数をフィボナッチ数に保ちながら、一駅ずつに分割できるかと切断順を求める。

## API

`FibonacciTerritoryCuts::solve(parent)` は `optional<vector<int>>`。根を `-1` とする親列に対し、返す各駅番号はその駅から親へ伸びる辺の切断を表す。空でない木専用。

## 計算量

時間 $O(N\log N)$、空間 $O(N)$。

## なぜ正しいか

サイズ $F_k$ を分けるには $F_{k-1},F_{k-2}$ の二部が必要。候補の辺を任意に選べることをサイズの帰納法で示す。異なる候補二辺の小さい側は等サイズで交差せず、両辺を切ると二端と中央のサイズは $F_{k-2},F_{k-3},F_{k-2}$ になる。どちらを先にしても大きい側には他方の合法な切断が残り、帰納法でその切断を選べる。従って成功条件は三部分全ての分割可能性で共通。二駅以下は直接処理できる。各分割レベルで全体を線形走査する。

## 使用例

{% raw %}
~~~cpp
#include "daily/algorithm/FibonacciTerritoryCuts.hpp"
#include <cassert>
int main() {
    using namespace eez::daily;
    const std::vector<int> p{-1,0,1,2,3};
    auto r=FibonacciTerritoryCuts::solve(p);
    assert(r && r->size()==4);
}
~~~
{% endraw %}
