---
title: 混在する駒の配置から一手で捕獲できる有向対を列挙する
documentation_of: ../../daily/algorithm/ChessCapturePairs.hpp
---

8×8盤に各種類のチェス駒を置いた配置に対し、他の駒を飛び越えられない長距離駒と通常の単手移動規則で、攻める駒と攻められる駒の全有向対を求める。

## API

`chess_capture_pairs(board)`。空きは .、駒は KQRBNP、ポーンは行番号が増える向きに取る。

名前空間は `eez::daily::board`。座標は0始まり。

{% raw %}
~~~cpp
#include "daily/algorithm/ChessCapturePairs.hpp"
#include <cassert>
int main() {
    using namespace eez::daily::board;
    Bits b(8,std::string(8,'.')); b[0][0]='P'; b[1][1]='K'; assert(chess_capture_pairs(b).size()==2);
}
~~~
{% endraw %}

## 正当性

候補の二駒がその種類の移動形に合うかを分類する。直線または対角線の長距離駒では開線分に第三の駒がなければ捕獲可能。相互に攻め合える場合は向きの異なる2対である。

## 計算量・制約

固定8×8なので時間・追加空間は $O(1)$。
