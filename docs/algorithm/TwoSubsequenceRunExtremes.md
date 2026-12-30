---
title: 二部分列への分割における同値連続区間数の和の最小・最大
documentation_of: ../../daily/algorithm/TwoSubsequenceRunExtremes.hpp
---

整数列を二色に分け、各色だけを元の順番で読む。同じ値の連続を一個と数えた二列の連数の合計について、その最小と最大を求める。

## API

`eez::daily::two_subsequence_run_extremes(a)`

最小連数・最大連数の組。各色は空でもよい。 値の範囲に制約はなく、空入力は (0,0)。 実装の添字上限は $N\le\lfloor\mathrm{INT\_MAX}/2\rfloor$（超過は `length_error`）。

**計算量：** $O(N\log N)$ 時間、$O(N)$ 空間。

## 使用例

~~~cpp
#include "daily/algorithm/TwoSubsequenceRunExtremes.hpp"
#include <cassert>
#include <vector>
int main() {
    using namespace eez::daily;
    assert((two_subsequence_run_extremes({1,2,1})==std::pair<int,int>{2,3}));
}
~~~

## 成立する理由

最後に使った列の末尾は直前の値なので、もう一方の末尾だけが状態になる。同じ列へ次の値を足す費用は全状態共通。別の列を選ぶ場合は、保存末尾が次の値に一致する場合とそうでない場合の両極値を集める。

**関連問題：** [CF1480D2](https://codeforces.com/contest/1480/problem/D2)
