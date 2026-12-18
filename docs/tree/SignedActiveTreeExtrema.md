---
title: 符号付き辺の森での有効頂点までの最小・最大重み (SignedActiveTreeExtrema)
documentation_of: ../../daily/tree/SignedActiveTreeExtrema.hpp
---

辺に正負の重みが付いた森が与えられる。頂点の有効・無効を切り替えながら、指定頂点から有効頂点までの単純パスの重みの最小値と最大値を求める。

## 問題例

経路に費用となる辺と割引となる辺がある。出発点から利用可能な目的地までの最小費用・最大費用と、その目的地を求める。途中は無効頂点も通ってよい。

## API

- `SignedActiveTreeExtrema(n,edges)`: 無向森の `SignedActiveTreeEdge{u,v,weight}` から構築する。符号付き辺重みの絶対値の合計は、全連結成分を合わせて `LLONG_MAX` 以下。超過は `std::overflow_error`。自己ループ・平行辺・閉路のある入力は `std::invalid_argument`、範囲外の辺端点・照会頂点は `std::out_of_range`。全頂点は初期状態で無効。
- `set_active(v,enabled=true)`: 有効状態を設定し、変更したかを返す。`active(v)` は現在の状態。
- `query(v,exclude_self=false)`: 同じ連結成分にある有効頂点から `minimum` と `maximum` を返す。それぞれ目的地 `vertex` とパスの `weight` を持つ。`exclude_self` が真なら `v` を除く。候補がなければ `nullopt`。照会元が有効で除外しなければ、重み $0$ の自分自身へのパスも候補。同じ重みの目的地の選択は未規定。
- 重みは単純パス上の総和であり、負の値も返る。対象の有効・無効のみ変えられ、辺は固定。

## 計算量

構築 $O(N\log(N+2))$、更新 $O(\log^2(N+2))$、取得 $O(\log(N+2))$、領域 $O(N\log(N+2))$。
$N$ は頂点数。非負の距離を仮定する三角不等式には頼らない。同じ有効状態の再設定は定数時間。空の森は構築可能だが、有効な頂点照会・更新はない。 C++20、AVX2 不要です。

重心分解の重心ごとに、枝別の有効頂点までの最小・最大重みを持つ。照会点と同じ枝は除外し、その重心を必ず通るパスだけを比較するので、負辺があっても正確に求められる。

```cpp
#include "daily/tree/SignedActiveTreeExtrema.hpp"
#include <cassert>

int main() {
    using namespace eez::daily;
        const std::vector<SignedActiveTreeEdge> edges{ {0,1,-3}, {1,2,5}, {1,3,1} };
        SignedActiveTreeExtrema x(4,edges);
        x.set_active(0);
        x.set_active(2);
        const auto a = x.query(3);
        assert(a && a->minimum.weight==-2 && a->maximum.weight==6);
}
```
