---
title: スライド窓内の頻度上位 K ラベル列挙（境界同頻度を含む）
documentation_of: ../../daily/algorithm/RollingFrequencyCutoff.hpp
---

日ごとの語の多重集合と窓幅に対し、窓より古い日誌を除外する。 最短文字数を満たす語を出現数降順・同数なら辞書順で返し、境界と同数の語もすべて含める。

## API

<code>RollingFrequencyCutoff(days,min_length)</code> に <code>add_day(words)</code> で追加し、<code>top(k)</code> を照会する。日数は正。文字数はバイト数。

~~~cpp
#include "daily/algorithm/RollingFrequencyCutoff.hpp"
#include <cassert>
#include <vector>
int main() {
    using namespace eez::daily;
    RollingFrequencyCutoff f(2);std::vector<std::string>w{"aa","bb"};f.add_day(w);assert(f.top(1).size()==2);
}
~~~

## 正当性と計算量

語ごとに現在の総数を保ち、頻度と語の組を順序集合に一つずつ置く。日が期限切れになる時にその日の頻度を引くので、残るのは窓内だけ。

異なる語数 $D$、新規・失効した語の延べ数 $W$ に対し更新 $O(W\log D)$、照会は出力 $K$ 件に対して $O(K)$（語の比較・コピーを除く）。空間は窓内の語数に比例。
