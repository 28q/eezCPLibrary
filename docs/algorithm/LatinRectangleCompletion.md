---
title: ラテン長方形に行を足して正方形を完成させる
documentation_of: ../../daily/algorithm/LatinRectangleCompletion.hpp
---

各行で記号 $0,\ldots,N-1$ を一度ずつ使い、各列に重複がない $R\times N$ の接頭行列に対し、既存行を変えずに行を追加してラテン方陣を完成させる。

## API

`latin_rectangle_completion(n,prefix)`（名前空間 `eez::daily::board`）

`optional<Matrix>`。範囲外、行列内の重複、幅不一致などで元の入力がラテン長方形でない場合は `nullopt`。空の接頭部を許す。任意の穴あき部分ラテン方陣の補完ではない。 添字は 0 始まり。

{% raw %}
~~~cpp
#include "daily/algorithm/LatinRectangleCompletion.hpp"
#include <cassert>
int main(){
    using namespace eez::daily::board;
    auto q=latin_rectangle_completion(3,{{0,1,2},{2,0,1}});
    assert(q && (*q)[2][0]==1);
}
~~~
{% endraw %}

## 判定の根拠

列と記号を頂点にし、その列で未使用の記号に辺を結ぶ。各列に欠けた数と、各記号が現れない列数はともに $N-R$ である。残りの正則二部グラフは Hall の定理で完全マッチングを持つ。その一つを次の行とし、使用した辺を取り除けば残余グラフも正則。

## 計算量と契約

時間 $O(N^2+(N-R)N^2\sqrt N)$、空間 $O(N^2)$。 幅ゼロの行も形状検査を行う。盤面の各辺とセル数は `INT_MAX-1` 以下。
