---
title: 接頭辞と接尾辞を書き換えて合計を最小にする
documentation_of: ../../daily/algorithm/TwoEndReplacementSum.hpp
---

整数列の接頭辞を左の代替列の同位置の値にし、続いて接尾辞を右の代替列で置換する。どちらも空にできるとき、最小総和を求める。

## API

`eez::daily::two_end_replacement_sum(a,left,right)`

最小和と、置き換える接頭辞の長さ・接尾辞の開始位置。定数値での一括置換にも対応。 左・右は元と同長の整数列またはそれぞれ単一の int。戻る区間は重ならない一例。 実装の添字上限は $N\le\lfloor\mathrm{INT\_MAX}/2\rfloor$（超過は `length_error`）。

**計算量：** $O(N)$ 時間、代替列版は $O(1)$ 作業空間。

## 使用例

~~~cpp
#include "daily/algorithm/TwoEndReplacementSum.hpp"
#include <cassert>
#include <vector>
int main() {
    using namespace eez::daily;
    auto p=two_end_replacement_sum({5,9,1},2,0); assert(p.sum==0 && p.suffix_begin==0);
}
~~~

## 成立する理由

両区間が重なっても後の接尾辞が上書きするので、接頭辞を重なりの直前で止めてよい。接尾辞の開始位置を固定すると、左側での最小の接頭辞変更額を累積最小値として維持できる。

**関連問題：** [ABC263D](https://atcoder.jp/contests/abc263/tasks/abc263_d)
