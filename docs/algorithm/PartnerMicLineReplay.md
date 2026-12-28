---
title: 相方の後ろや列末へ移るダンス列で、発言履歴と最終順序を求める
documentation_of: ../../daily/algorithm/PartnerMicLineReplay.hpp
---

各組の二人を隣接させ、先頭がマイクを持つ。マイクを前後に渡す、相方を読む、後続へ渡して本人を列末か相方直後へ移す指示を実行する。 発言した相方番号列と最終の列を返す。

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
