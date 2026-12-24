---
title: すべての単調経路が回文になるように塗る
documentation_of: ../../daily/algorithm/PalindromicPathRecolor.hpp
---

二値盤面とセル別反転費用に対し、左上から右下への右・下だけの**すべての経路**が回文を読むようにする最小費用を求める。

## API

`palindromic_path_recolor(p,price={})`（名前空間 `eez::daily::board`）

`PathRecolorPlan{cost,flips}` に最適費用と変更セル。同一セルを二度反転しない。費用省略時は単位費用。経路長が奇数のとき中央のセルは任意。 添字は 0 始まり。

{% raw %}
~~~cpp
#include "daily/algorithm/PalindromicPathRecolor.hpp"
#include <cassert>
int main(){
    using namespace eez::daily::board;
    auto p=palindromic_path_recolor({"01","11"});
    assert(p.cost==1);
}
~~~
{% endraw %}

## 判定の根拠

深さ $d=i+j$ と反対側の深さ $L-d$ を対応させる。$d<L-d$ のとき、深さ $d$ 上で斜めに隣り合う二セルは共通の次のセルを持ち、そこから深さ $L-d$ まで進める。この二通りの経路がともに回文なら二セルの色は同じ。反対側も逆向きに同様で、深さの対全体が一色であれば十分でもある。対ごとに安い方の色を選ぶ。

## 計算量と契約

時間 $O(HW)$、出力を除く追加空間 $O(H+W)$。 幅ゼロの行も形状検査を行う。盤面の各辺とセル数は `INT_MAX-1` 以下。
