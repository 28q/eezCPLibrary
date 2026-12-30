---
title: 方向付き一次元伝播で指定最終状態を作る最少初期追加点数
documentation_of: ../../daily/algorithm/DominoPushCompletion.hpp
---

## 問題

初めに倒す向きが一部指定されたドミノ列 $P$ と、静止後の目標 $Q$ が与えられる。時刻0に追加で倒す枚数を最小にして $Q$ を作る。

## API

`domino_push_completion(fixed,target)` は可否・最少追加枚数・完成した初期配置を返す。

文字は L/R/.。同時に両側から逆向きに押されたドミノは直立を保つ。固定済みの初動を消したり反転したりできない。最終的に倒れたかを計算するだけでなく逆問題を解く。

## 計算量

N は入力要素数。 時間 $O(N^2)$、領域 $O(N)$。

## なぜ正しいか

隣接する2つの初動の間はその向きだけで決まる。同向きなら全てその方向、外向きなら全て直立、内向きなら左右から半分ずつ倒れ奇数長なら中央だけ直立する。目標と合い固定初動を飛ばさない区間を辺とする最短路を取る。端は外向きの仮想初動で扱う。

## 使用例

{% raw %}
~~~cpp
#include "daily/algorithm/DominoPushCompletion.hpp"
#include <cassert>
int main() {
    using namespace eez::daily;
    auto s=domino_push_completion("....","RRLL");
    assert(s && s->extra==2 && s->initial=="R..L");
}
~~~
{% endraw %}
