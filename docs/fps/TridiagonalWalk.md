---
title: 数直線上の重み付き歩道・初到達・初帰還の母関数
documentation_of: ../../daily/fps/TridiagonalWalk.hpp
---

## 問題

有限区間の各点から左右への移動と足踏みを許す。移動の重みは出発点や方向によって変えてよい。
長さ K の経路ごとに重みを掛け、全経路で足した値を K が非常に大きい場合にも計算する。

## API

- `TridiagonalWalk w(stay,up,down)` は点 0 から N−1 を使う。N は正。
  `stay[i]` は足踏み、`up[i]` は i から i+1、`down[i]` は i+1 から i の重み。長さは順に N, N−1, N−1。
- `w.walks(s,t)` は s から t への全歩道。`w.first_hit(s,t)` は t に初めて着いたところで終わる歩道。
  s=t の初到達は長さ 0 だけ。
- `w.first_return(s)` は正の長さで初めて s に戻る歩道。1 歩の足踏みも含む。
- いずれも `auto [p,q]` として受け取り、`p.nth(q,K)` で長さ K の答え、`p.div(q,m)` で最初の m 項を得る。
- `w.characteristic()` は重み付き遷移行列 T の特性多項式 $\det(XI-T)$。

## 計算量

構築と各母関数の取得は $O(N\log^2(N+2))$ 時間、追加領域 $O(N)$。
特性多項式の取得は $O(N)$。第 K 項の抽出は $O(N\log(N+2)\log(K+2))$ 時間。
各畳み込みの全長は $2^{23}$ 以下。

## 使用例

~~~cpp
#include "daily/fps/TridiagonalWalk.hpp"
#include <cassert>
int main() {
    using namespace eez::daily::fps998;
    TridiagonalWalk w({0,0,0},{1,1},{1,1});
    auto [p,q]=w.walks(0,2);
    assert(p.nth(q,4)==2);
    auto [a,b]=w.first_hit(0,2);
    assert(a.nth(b,4)==1);
}
~~~
