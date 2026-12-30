---
title: 費用付き指定区間の一括代入1による二値列変換
documentation_of: ../../daily/algorithm/DictionarySetOneCover.hpp
---

二値列 $P,Q$ と価格付き区間のリストから、区間内をすべて 1 にする操作を選び、目標へ合わせる最小費用を求める。

## API

`eez::daily::dictionary_set_one_cover(p,q,offers)`

SetOneOffer は (left,right,price)。半開区間・非負 int 費用。空区間や重複も可。長さ違い・不正入力・到達不能は `std::nullopt`。初めから 1 のビットを 0 には戻せない。 $N>\lfloor\mathrm{INT\_MAX}/2\rfloor$ は `std::length_error`。

**計算量：** $O(N+M\log(M+N+2))$ 時間、$O(N+M)$ 空間。

## 使用例

~~~cpp
#include "daily/algorithm/DictionarySetOneCover.hpp"
#include <cassert>
#include <vector>
int main() {
    using namespace eez::daily;
    std::vector<int> p{0,1,0}, q{1,1,1};
    std::vector<SetOneOffer> offers{ {0,3,3},{0,1,2},{2,3,2} };
    assert(dictionary_set_one_cover(p,q,offers)->cost==3);
}
~~~

## 成立する理由

目標 0 の位置を含む区間は使用不可。残る各区間を 0→1 が必要な位置の列に射影すると、連番 $[a,b)$ を埋める操作になる。$j$ 番未満を覆った最安値から $a\le j<b$ を満たすものに価格を足して $b$ 番未満まで伸ばす。最適な被覆は右端を厳密に伸ばす順に並べられるので必要十分。右端順の走査と範囲最小木で計算する。
