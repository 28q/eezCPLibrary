---
title: 対象全員の登場回数の最小値を最大にし、変更曲数を最少にする
documentation_of: ../../daily/algorithm/BalancedPlaylistQuota.hpp
---

放送表の各枠に一人の歌手番号がある。対象 $1,\ldots,M$ のどの人の登場回数もできるだけ多くするため、各枠の番号を別の任意の番号へ変更できる。 最小登場回数の最大値と、その回数を達成する最少の変更（位置と新番号）を返す。

## API

`balanced_playlist_quota(artists,m)`。対象外の番号も含めてよい。対象数1〜100万。

~~~cpp
#include "daily/algorithm/BalancedPlaylistQuota.hpp"
#include <cassert>
#include <vector>
int main() {
    using namespace eez::daily;
    std::vector<std::int32_t>a{1,2,3,2}; auto z=balanced_playlist_quota(a,2); assert(z.minimum==2 && z.edits.size()==1);
}
~~~

## 正当性と計算量

枠数 $N$ なら全員の登場回数の最小は $\lfloor N/M\rfloor$ を超えない。この回数に足りない総数は必要な置換数の下界。対象外の枠と各対象の超過枠から一枠ずつ不足を埋めれば、枠数の総計から必ず足りて下界に一致する。

時間・空間 $O(N+M)$。
