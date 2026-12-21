---
title: 森の有効頂点の距離範囲・順位問い合わせ (DynamicTreeRadiusCount)
documentation_of: ../../daily/tree/DynamicTreeRadiusCount.hpp
---

単位長の森上で頂点の有効・無効が切り替わる。指定頂点からある距離範囲にある有効頂点数、または距離順で指定順位の距離を求める。

## 問題例

開閉する施設がある木状の道路網で、一定距離内で営業中の施設数と、近い方から指定番目の施設までの距離を求める。

## API

- `DynamicTreeRadiusCount(n,edges)`: 単位長の無向森を渡す。初期状態では全頂点が無効。
- `set_active(v,on=true)`: 状態を設定し、変化したときに真。状態は `active(v)` で取得できる。
- `count_within(v,r)`: 距離 $r$ 以下の有効頂点数。`count_between(v,lo,hi)`: 両端を含む距離帯の有効頂点数。
- `kth_distance(v,k)`: 有効頂点までの距離を昇順に並べた 0 始まりの $k$ 番目。同距離の頂点は別々に数え、不足時は `nullopt`。
- 同じ連結成分だけを数える。有効な中心自身は距離 0。上限が負の区間や `lo>hi` は、中心を検査してから個数 0 を返す。下限が負なら距離 0 以上の頂点だけを含む。
- kth_distance は距離だけを返し、頂点 ID を選ぶ機能ではない。空の森は構築できるが、すべての頂点照会で有効な中心がない。中心や更新頂点が範囲外なら std::out_of_range。

## 計算量

構築・領域 $O(N\log N)$、状態更新・個数 $O(\log^2 N)$、順位 $O(\log^3 N)$。

頂点数 $1$ 以下では、構築と有効な各操作の時間・領域は定数。
状態が変わらない更新と空の距離帯は定数時間。順位が範囲外の場合でも、まず全有効頂点数を $O(\log^2 N)$ 時間で調べます。
$N$ は頂点数です。一般の可換モノイドを距離帯で集約する場合は `TreeContourIndex` と任意の集約構造を組み合わせます。 C++20、AVX2 不要です。

重心とその枝ごとに距離ヒストグラムを Fenwick 木で持ち、問い合わせ元と同じ枝の個数を引く。距離に対する個数の単調性を使って順位を二分探索する。

```cpp
#include "daily/tree/DynamicTreeRadiusCount.hpp"
#include <cassert>

int main() {
    using namespace eez::daily;
    const std::vector<std::pair<int,int>> edges{ {0, 1}, {1, 2}, {2, 3} };
    DynamicTreeRadiusCount index(4, edges);
    index.set_active(1);
    index.set_active(3);
    assert(index.count_within(0, 2) == 1 && index.kth_distance(0, 1) == 3);
}
```
