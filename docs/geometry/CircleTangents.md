---
title: 円への接点と二円の共通接線
documentation_of: ../../daily/geometry/CircleTangents.hpp
---

正の半径を持つ円と点に対して接点を、正の半径を持つ2つの円に対して共通接線を求める。

## API

名前空間は `eez::daily::planar`。点型は `PlanarProjection.hpp` の `Point`。

- `tangent_points(center,r,source,eps)`：点 `source` を通る接線の接点を0～2個返す。中心では空。円の内外・円上の判定に相対許容値を使う。
- `common_tangents(a,r,b,s,eps)`：2円の共通接線を0～4本列挙する。同一円では `infinite=true` かつ `lines` は空。同心で半径が異なる場合は `infinite=false` かつ空。
- `lines` の要素は第1・第2円との接点 `first,second` と、接線の単位法線 `normal`。接点が一致しても、単位法線 $n$ と第1接点 $p$ を使った $n\cdot(X-p)=0$ で直線を復元できる。`external` は両円の中心が接線の同じ側にある接線を表す。

各操作の時間・空間は $O(1)$。座標は有限、半径は有限かつ正で、座標と半径の絶対値は $10^{12}$ 以下を想定。
`eps` は比較対象ごとの相対許容値（既定は機械イプシロンの $64$ 倍、$0\leq\texttt{eps}<1$）。非有限・正でない半径、または範囲外・非有限の `eps` に `invalid_argument`。誤差域では厳密な本数判定を保証しない。

## 使用例

~~~cpp
#include "daily/geometry/CircleTangents.hpp"
#include <cassert>
int main() {
    using namespace eez::daily::planar;
    const auto result = common_tangents(Point(0, 0), 1, Point(2, 0), 1);
    assert(!result.infinite && result.lines.size() == 3);
    auto same_contact = 0;
    for (const auto& line : result.lines)
        same_contact += line.first == line.second && !line.external;
    assert(same_contact == 1);
}
~~~
