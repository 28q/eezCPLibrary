---
title: 既任を含め、全科目を必要人数以上が担当できる最安の採用を求める
documentation_of: ../../daily/algorithm/RedundantSubjectStaffing.hpp
---

教員は担当可能な全科目を兼任できる。必須の既任と追加で雇える候補に給与があり、各科目に必要担当人数が定まる。 全科目の人数を満たす最小給与総額を返す。達成不可能なら解なし。

## API

`redundant_subject_staffing(demand,staff)`。科目数15以下、必要人数は0〜3。混合基数状態20万以下、職員1000人以下。StaffSkillOfferは給与、科目ビットマスク、必須か。

~~~cpp
#include "daily/algorithm/RedundantSubjectStaffing.hpp"
#include <cassert>
#include <vector>
int main() {
    using namespace eez::daily;
    std::vector<unsigned>d{2,2};std::vector<StaffSkillOffer>a{ {10,1,true},{20,2,true},{30,3,false} };assert(redundant_subject_staffing(d,a)==60);
}
~~~

## 正当性と計算量

採用した人が全担当可能科目に同時に貢献する。各科目の担当人数を必要数で打ち切ると、それ以上の人数は将来に影響しない。既任を全採用した初期状態から、任意の候補ごとに採用する場合としない場合の最小費用を比較する。

科目数 $S$、教員数 $N$、状態数 $D=\prod_j(r_j+1)$ として時間 $O(NSD)$、空間 $O(D+S)$。
