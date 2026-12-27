---
title: 行走査・列走査の両方で語の出現に含まれるセルを求める
documentation_of: ../../daily/algorithm/DualScanPatternCoverage.hpp
---

文字盤を行優先または列優先につないだ各列から指定語を探す。行末・列末をまたぐ出現も認め、両走査のどこかの出現に含まれるセルを求める。

## API

`dual_scan_pattern_coverage(board,word)`。語は空でないバイト文字列。

名前空間は `eez::daily::board`。座標は0始まり。

{% raw %}
~~~cpp
#include "daily/algorithm/DualScanPatternCoverage.hpp"
#include <cassert>
int main() {
    using namespace eez::daily::board;
    auto p=dual_scan_pattern_coverage({"ab","ba"},"ab"); assert(p.count==1);
}
~~~
{% endraw %}

## 正当性

行優先・列優先それぞれをKMPで走査し、各一致区間の始点終点を差分更新する。累積後、二通りの添字を同じ盤上座標に戻して交差を取るため、重複する出現も正確に扱える。

## 計算量・制約

時間・空間ともに $O(HW+L)$（語長 $L$）。
