---
title: 接頭区間MEXを並べた列を辞書順最大にする
documentation_of: ../../daily/algorithm/LexMaximumMexCut.hpp
---

毎回、非空の接頭区間を一つ取り去り、その MEX を出力する。列が空になるまでの出力を辞書順で最大化し、切れ目を求める。

## API

`eez::daily::lex_maximum_mex_cut(a)`

各区間の MEX と、その区間の直後の添字。 MEX は非負整数のうち現れない最小値。入力中の負値も扱う。 実装の添字上限は $N\le\lfloor\mathrm{INT\_MAX}/2\rfloor$（超過は `length_error`）。

**計算量：** $O(N)$ 時間・空間。

## 使用例

~~~cpp
#include "daily/algorithm/LexMaximumMexCut.hpp"
#include <cassert>
#include <vector>
int main() {
    using namespace eez::daily;
    auto p=lex_maximum_mex_cut({0,1,0,2,0}); assert((p.values==std::vector<int>{3,1}));
}
~~~

## 成立する理由

先頭の出力の最大値は残り全体の MEX。これを達成する最短接頭区間を取ると残りを最も長く保てる。さらに後ろで切った解の次の区間に余剰の先頭を足しても、その区間の MEX は減らない。

**関連問題：** [CF1628A](https://codeforces.com/contest/1628/problem/A)
