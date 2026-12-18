---
title: 木の距離区間を更新・集約用の添字列に変換 (TreeContourIndex)
documentation_of: ../../daily/tree/TreeContourIndex.hpp
---

固定の単位辺木で、中心からの距離が区間に入る頂点を
平坦化した添字列の区間に変換します。
セグメント木と組み合わせれば、和だけでなく最小値・最大値も扱えます。
使う演算は可換モノイドであればよく、逆元は不要です。

```cpp
#include "daily/tree/TreeContourIndex.hpp"

int main() {
    std::vector<std::pair<int, int>> edges;
    edges.emplace_back(0, 1);
    edges.emplace_back(1, 2);
    eez::daily::TreeContourIndex c(3, edges);
    std::vector<int> values(c.slots().size(), 1);
    c.for_each_position(2, [&](int i) { values[i] = 4; });
    int sum = 0;
    c.for_each_range(1, 1, 2, [&](int l, int r) {
        for (int i = l; i < r; ++i) sum += values[i];
    });
    return sum != 5; // 中心から距離 1 の頂点は 0 と 2
}
```

## API

型名は `eez::daily::TreeContourIndex` です。頂点番号は 0 始まりです。

- `TreeContourIndex(int n, std::span<const std::pair<int,int>> edges)`:
  無向の単位辺を渡します。空の木も構築できます。
  頂点番号や木の構造が正しくなければ `std::invalid_argument`、内部の頂点数・スロット数が上限を超えれば `std::length_error`。
- `slots() const`: 添字ごとに対応する元の頂点番号の `std::span<const int>`。参照先の寿命はインデックスに従います。
  呼び出し側の配列は各添字に対応する頂点の値で初期化します。
- `for_each_position(v, emit) const`: v の値を保持する全添字を
  `emit(i)` で列挙します。v を更新するときはこれらすべてを更新します。
- `for_each_range(v, l, r, emit) const`: v からの距離が半開区間
  `[l,r)` に入る頂点を、添字の半開区間 `emit(a,b)` で列挙します。
  対象の各頂点は、列挙された全区間でちょうど一度現れます。
  頂点の列挙順は保証しません。

l と r は `long long`。負の下限も指定でき、距離 0 を含む場合は中心自身を 1 回数える。
空区間や負距離しか含まない区間ではコールバックを呼ばないが、中心の妥当性は先に検査する。
空の木に有効な中心はなく、範囲外の頂点は `std::out_of_range`。
添字列の大きさと列挙される添字は `int` で表現できる範囲に限ります。
グラフ構造は固定で、値や集約のデータ構造は呼び出し側で管理する。
slots は同じ元頂点を複数含むため、全平坦化配列をそのまま集約すると二重に数え得る。

高次数の頂点を長さ 0 の補助辺でつなぎ、頂点間の距離を変えず次数を 3 以下にします。
成分の重心から最も大きい枝へ向かう辺で切ります。
次数が最大 3 なので、その枝には残りの頂点の少なくとも 3 分の 1 が含まれます。
切断後の両側で、端点からの距離順に元の頂点を並べます。
異なる 2 頂点を初めて分ける切断は一意で、両頂点間の距離は
端点までの距離と切断辺の長さから求まります。自分自身には別の添字を割り当てます。

頂点数 N に対し構築 O(N log² N)、領域 O(N log N) です。
更新先は O(log N) 個、距離区間の列挙は O(log² N) 時間で
O(log N) 個の区間を返します。集約側の演算時間は別です。
