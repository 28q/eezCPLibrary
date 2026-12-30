---
title: 整数対の相方照会・現在位置移動・要素の列末または相方直後への移動
documentation_of: ../../daily/algorithm/PartnerMicLineReplay.hpp
---

各対の二要素を最初は隣接させ、先頭を現在位置とする。現在位置を前後へ動かす、相方の番号を出力する、現在の要素を列末か相方の直後へ移して元の後続を現在位置とする操作を実行する。 出力した相方番号列と最終順序を返す。

## API

`partner_mic_line_replay(pairs,commands)`。$2i,2i+1$ が組。F/Bは前後へ、Pは相方を読み上げ、R/Cは後続（端なら先頭）へ渡して列末/相方直後へ移る。

~~~cpp
#include "daily/algorithm/PartnerMicLineReplay.hpp"
#include <cassert>
#include <vector>
int main() {
    using namespace eez::daily;
    auto z=partner_mic_line_replay(2,"PRP");assert((z.first==std::vector<unsigned>{1,0}) && z.second.back()==0);
}
~~~

## 正当性と計算量

各人に安定したリスト位置を持たせる。移動前の後続を先に記録してから一ノードをつなぎ替えると、他の人の順とイテレータは保たれる。

人数 $N$、操作数 $Q$ に対して時間・空間 $O(N+Q)$。
