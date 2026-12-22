---
title: 小さな全体集合の最小費用被覆
documentation_of: ../../daily/optimization/MaskSetCover.hpp
---

## 問題

各部分集合と費用に対して、すべての要素を被覆する最小費用と、選んだ部分集合の番号を求める。

## API

- `mask_set_cover(elements, sets)`：各部分集合は `{mask,cost}`。各集合は高々1回採用する。
- 結果は最小費用 `cost` と、昇順の 0-indexed 集合番号列 `indices`。全体を被覆できなければ `std::nullopt`。
- 負の費用にも対応する。既に被覆済みの要素のみを含む集合でも、採用した方が費用が下がる場合がある。$N=0$ でも負費用の空集合を採用する。

## 使用例

全要素を覆う集合に、すでに覆った要素だけを含む負費用の集合を足すと、費用が下がる。

~~~cpp
#include "daily/optimization/MaskSetCover.hpp"
#include <cassert>
#include <cstddef>
#include <vector>

int main() {
    using namespace eez::daily;
    const auto r = mask_set_cover(2, { {0b11,6}, {0b01,-2}, {0b10,8}});
    assert(r && r->cost == 4);
    assert(r->indices == (std::vector<std::size_t>{0,1}));
}
~~~

## 制約（適用条件）

- $0\leq N\leq22$。各マスクの立っているビットは添字 $[0,N)$ に限る。要素数またはマスクが範囲外なら `std::invalid_argument`。任意の集合選択の費用和が `long long` に収まることが前提。加算のオーバーフローを検出する実装ではない。
- 集合数 $M>0$ で時間 $O(M2^N)$。空間は $O(2^N)$ 語と $O(M2^N)$ ビット。集合なしでも状態表の初期化に $O(2^N)$ 時間を使う。
