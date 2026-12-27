---
title: 直前二項の和を次項とする最長部分列を復元する
documentation_of: ../../daily/algorithm/AdditiveTripleSubsequence.hpp
---

整数列の添字を順に選ぶ。三項目以降が直前二項の和である長さ 3 以上の列のうち、最長のものを求める。

## API

`eez::daily::additive_triple_subsequence(a)`

選んだ 0 始まり添字を順に返す。有効な三項がなければ空。 入力の整列・正値・相異性は不要。同じ値が複数あっても添字を使い分ける。 実装の添字上限は $N\le\lfloor\mathrm{INT\_MAX}/2\rfloor$（超過は `length_error`）。

**計算量：** $O(N^2\log N)$ 時間、$O(N^2)$ 空間。

## 使用例

~~~cpp
#include "daily/algorithm/AdditiveTripleSubsequence.hpp"
#include <cassert>
#include <vector>
int main() {
    using namespace eez::daily;
    auto q=additive_triple_subsequence({0,0,0,0}); assert(q.size()==4);
}
~~~

## 成立する理由

後ろ二添字 $(j,i)$ を固定し、一つ前の値が $a_i-a_j$ となる長さ最大の状態を $j$ の辞書から取得する。同値の候補は長い方を保持しても、その後の拡張可能性は変わらない。親添字を逆に辿って復元する。

**関連問題：** [LC873](https://leetcode.com/problems/length-of-longest-fibonacci-subsequence/)
