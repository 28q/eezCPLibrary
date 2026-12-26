---
title: 未整列の末尾をまとめて安定整列できる待ち行列
documentation_of: ../../daily/algorithm/StableSortTailQueue.hpp
---

待ち行列への末尾追加、現在の全列の値順安定ソート、先頭取り出しをオンラインで処理する。ソートの後に足された値は次のソートまでは末尾に留まる。

## API

`eez::daily::StableSortTailQueue(); push(value); sort_all(); pop()`

取り出した値とその通算追加番号。空なら `nullopt`。 通算挿入数が INT_MAX/2 を超える場合は `length_error`。同値は通算追加番号の若い順。 実装の添字上限は $N\le\lfloor\mathrm{INT\_MAX}/2\rfloor$（超過は `length_error`）。

**計算量：** 総操作数 $Q$ に対して時間 $O(Q\log Q)$、領域 $O(Q)$。追加は $O(1)$、各要素がヒープへ移るのは高々一度。

## 使用例

~~~cpp
#include "daily/algorithm/StableSortTailQueue.hpp"
#include <cassert>
#include <vector>
int main() {
    using namespace eez::daily;
    StableSortTailQueue q; q.push(4); q.push(2); q.sort_all(); q.push(1); assert(q.pop()->value==2 && q.pop()->value==4);
}
~~~

## 成立する理由

既にソート済みの接頭部は値・追加番号の最小ヒープ、前回ソート以降の末尾は FIFO に分ける。ソート時は末尾の各要素をヒープへ移すだけで全体が整列する。取り出しは接頭部を優先すれば定義どおりである。

**関連問題：** [ABC217E](https://atcoder.jp/contests/abc217/tasks/abc217_e)
