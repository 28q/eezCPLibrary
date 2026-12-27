---
title: 2本の訪問順を守って全チェック地点を回る
documentation_of: ../../daily/algorithm/OrderedDualChecklist.hpp
---

## 問題

2本の座標列が与えられる。各列の順序を保って1人が全地点をちょうど一度ずつ回る。
出発・帰着は第1列の最初・最後とし、各移動のユークリッド距離の二乗の総和を最小化する。

## API

`ordered_dual_checklist(a,b,budget=5000000)` は最小費用 `cost` と
訪問順 `visits` を返す。各ステップの `stream` は列番号0/1、
`index` はその列内の0始まりの番号。

- 第1列は空でないこと。各座標は絶対値100万以下。
- 第1列の長さが1で第2列が非空なら不能 (`nullopt`)。
- 総地点数が100万を超えるか DP セル上限を超えると `length_error`。
- 第1列と第2列は独立した訪問順を指定する。同一座標の別チェック地点も別個に訪問する。

## 計算量

第1列の長さを $N$、第2列を $M$ とする。時間・領域 $O(N(M+1))$。

## なぜ正しいか

第1列を $i$ 地点、第2列を $j$ 地点まで訪問した時、
現在地は各列の最後に訪問した点のどちらかに限られる。
よって2通りの現在地を区別し、次に第1列を進めるか第2列を進めるかの二択でDPを行えばよい。
最後に第1列を訪問して終わった状態だけを採用し、親状態をたどって順序を復元する。

## 使用例

{% raw %}
~~~cpp
#include "daily/algorithm/OrderedDualChecklist.hpp"
#include <cassert>
int main() {
    std::vector<std::pair<int,int>> a{ {0,0},{2,0} }, b{ {1,0} };
    auto r=eez::daily::ordered_dual_checklist(a,b);
    assert(r && r->cost==2 && r->visits.size()==3);
}
~~~
{% endraw %}
