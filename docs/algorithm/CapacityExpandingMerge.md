---
title: 0の出現で許容上限が増える二列の順序付きマージ
documentation_of: ../../daily/algorithm/CapacityExpandingMerge.hpp
---

二つの命令列を各列内の順序を保ってマージする。0は容量を1増やし、正の値は現在の容量以下の場合に限り実行できる。全命令を並べる順を求める。

## API

`eez::daily::capacity_expanding_merge(a,b,capacity)`

実行可能な元列識別子 `from_second` と `index` の列。不能なら `nullopt`。 初期容量と命令は非負。正の命令を処理しても容量は消費しない。 実装の添字上限は $N\le\lfloor\mathrm{INT\_MAX}/2\rfloor$（超過は `length_error`）。

**計算量：** $O(N+M)$ 時間・出力を除き $O(1)$ 空間。

## 使用例

~~~cpp
#include "daily/algorithm/CapacityExpandingMerge.hpp"
#include <cassert>
#include <vector>
int main() {
    using namespace eez::daily;
    auto x=capacity_expanding_merge({3},{0,0},1);
    assert(x && x->size()==3 && !x->back().from_second);
}
~~~

## 成立する理由

どの合法な先頭命令も他方を妨げない。ある完了列でその命令を先頭に動かしても、追い越される反対側の命令が観測する容量は減らず、同じ列の順序も保つ。両方の先頭が使えなければ次の一手はない。

**関連問題：** [CF1547C](https://codeforces.com/problemset/problem/1547/C)
