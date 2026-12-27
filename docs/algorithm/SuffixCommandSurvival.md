---
title: 全ての命令接尾辞に対して盤外に出る直前の実行可能長を求める
documentation_of: ../../daily/algorithm/SuffixCommandSurvival.hpp
---

長方形の同じ始点に毎回戻り、上下左右の命令列の各接尾辞を先頭から実行する。初めて盤外へ出る前に完了する命令数を各接尾辞について求める。

## API

`suffix_command_survival(h,w,start,word)`。命令は U,D,L,R。

名前空間は `eez::daily::board`。座標は0始まり。

{% raw %}
~~~cpp
#include "daily/algorithm/SuffixCommandSurvival.hpp"
#include <cassert>
int main() {
    using namespace eez::daily::board;
    auto v=suffix_command_survival(1,3,{0,1},"RRL"); assert((v==std::vector<int>{1,2,1}));
}
~~~
{% endraw %}

## 正当性

変位の累積値を用いると、開始時の変位から見た盤外の最初の位置は、上下左右の境界を1だけ越えた4本の直線のどれかにある。開始時刻を後ろへずらしながら各行変位・列変位が次に現れる時刻を記録する。

## 計算量・制約

命令数を $L$ として時間・空間ともに $O(L)$。
