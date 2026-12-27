---
title: どの右下単調経路でも合計が等しくなる数字盤を補完する
documentation_of: ../../daily/algorithm/EqualScorePathCompletion.hpp
---

0〜9または未定?の長方形盤で、左上から右下へ進む全単調経路の数字の和を同じにできるかを判定し、可能なら具体的に補完する。

## API

`equal_score_path_completion(board)`。すべて未定の層には最小の0を選ぶ。

名前空間は `eez::daily::board`。座標は0始まり。

{% raw %}
~~~cpp
#include "daily/algorithm/EqualScorePathCompletion.hpp"
#include <cassert>
int main() {
    using namespace eez::daily::board;
    std::vector<std::string> b; b.emplace_back("1?"); b.emplace_back("23");
    auto v=equal_score_path_completion(b); assert(v && v->board[0]=="12" && v->score==6);
}
~~~
{% endraw %}

## 正当性

2×2の対角を通る任意の経路で右下と下右を交換すると、経路和の差はその2個の中間セルの差だけ。全経路が等しいには各反対角線の隣接セルが等しく、連鎖して同じ層全体で同値になることが必要。各経路が各層から1セルずつ通るため十分でもある。

## 計算量・制約

時間 $O(HW)$、出力外の空間 $O(H+W)$。
