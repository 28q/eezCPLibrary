---
title: 複数の評価列と個数上限による段階的な要素選択
documentation_of: ../../daily/algorithm/StageQuotaAdmissions.hpp
---

同じ候補者集合に対して複数段階の得点と定員が与えられる。段階順に、まだ採用されていない人を得点降順・同点なら元番号順で採る。 各候補の採用段階と段階別の採用順を返す。

## API

`stage_quota_admissions(n,stages)`。各段階の得点列は長さ $N$。定員に未選抜者数が足りない段階は全員を採用する。未採用者の段階は `nullopt`。

~~~cpp
#include "daily/algorithm/StageQuotaAdmissions.hpp"
#include <cassert>
#include <vector>
int main() {
    using namespace eez::daily;
    std::vector<AdmissionRound>a{ {1,{8,8,1}},{1,{9,2,7}} }; auto z=stage_quota_admissions(3,a); assert(z.stage[0]==0 && z.stage[2]==1 && !z.stage[1]);
}
~~~

## 正当性と計算量

各段階の直前に未採用者だけをその段階の順序でソートし、必要な先頭部分を確定する。前段階の採用は取り消せず、後段階での比較には含まれない。

段階数 $H$ に対し時間 $O(HN\log N)$、出力以外の空間 $O(N)$。
