---
title: 集計途中の票を既存・新規項目へ配分して四捨五入した割合合計を最大化する
documentation_of: ../../daily/algorithm/RoundedSurveyShares.hpp
---

総投票数 $N$ と既存の各選択肢の票数が与えられる。残りの票を任意に配り、新しい選択肢も作ってよい。各項目の百分率はちょうど半分なら切り上げる。 丸めた百分率の最大合計とそれを達成する最終票数を返す。

## API

`rounded_survey_shares(total,initial)`。$1\le N\le10^9$、既投票数合計は $N$ 以下。既存項目を先に、新項目を後に返す。

~~~cpp
#include "daily/algorithm/RoundedSurveyShares.hpp"
#include <cassert>
#include <vector>
int main() {
    using namespace eez::daily;
    auto z=rounded_survey_shares(8,{1,1,1}); assert(z.published_sum==104 && z.counts.size()==8);
}
~~~

## 正当性と計算量

各票の固定寄与 $\lfloor100/N\rfloor$ を除くと、残りは $r=100\bmod N$ による四捨五入だけである。$r>0$ のとき新項目が最初の1点を得るのに $F=\lceil N/(2r)\rceil$ 票かかる。同じ項目で次の1点までの連続する閾値間隔は少なくとも $\lfloor N/r\rfloor\ge F$。したがって既存各項目の最初の1点のうち $F$ より安いものを先に得て、残りは新項目を $F$ 票ずつ作れば最適。整数式だけで境界を扱う。

既存数 $L$、返す新項目数 $K$ に対して時間 $O(L\log L+K)$、空間 $O(L+K)$。
