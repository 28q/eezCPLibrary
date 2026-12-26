---
title: 要素を別の要素に加える操作で非減少列を構成する
documentation_of: ../../daily/algorithm/SourceAddNondecreasingPlan.hpp
---

整数列で、ある位置の現在値を別の位置へ加算できる。高々 $2N$ 回の加算だけで列を非減少にする具体的な手順を求める。

## API

`eez::daily::source_add_nondecreasing_plan(a)`

0 始まりの `(加算元,加算先)` のリストと 64-bit の最終値列。手数は最少とは限らない。 空列を許す。入力は int、各加算は数学上の整数として 64-bit で実行する。 実装の添字上限は $N\le\lfloor\mathrm{INT\_MAX}/2\rfloor$（超過は `length_error`）。

**計算量：** 時間・出力込みの領域 $O(N)$。

## 使用例

~~~cpp
#include "daily/algorithm/SourceAddNondecreasingPlan.hpp"
#include <cassert>
#include <vector>
int main() {
    using namespace eez::daily;
    auto p=source_add_nondecreasing_plan({-4,3,-1}); assert(std::is_sorted(p.values.begin(),p.values.end()) && p.steps.size()<=6);
}
~~~

## 成立する理由

絶対値最大の要素を、反対符号の各要素へ足すと全てが同符号になる。非負なら左から、非正なら右から走査して、順序が崩れた隣接対では直前に確定した値を隣へ加える。既に処理した部分を変えず、各辺一回以内で非減少になる。

**関連問題：** [ARC086D](https://atcoder.jp/contests/arc086/tasks/arc086_b)
