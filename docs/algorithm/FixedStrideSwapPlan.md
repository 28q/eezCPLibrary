---
title: 距離 k の交換による列の変形（最小回数・圧縮手順）
documentation_of: ../../daily/algorithm/FixedStrideSwapPlan.hpp
---

## 問題

同じ長さの整数列 $P,Q$ と間隔 $k$ が与えられる。1 回の操作で $P_i$ と $P_{i+k}$ を交換できる。$P$ を $Q$ に変える最小回数と、最短の手順を求める。指定した辺だけ交換禁止にしてもよい。

例えば $P=(3,8,1,9,2),\ Q=(1,8,2,9,3),\ k=2$ なら、添字 $(0,2)$、$(2,4)$ の順に交換して **2 回**。辺 $(0,2)$ が禁止なら到達不能となる。

## API

- `FixedStrideSwapPlan::build(p,q,k,blocked={})`：`optional<FixedStrideSwapPlan>`。列長が異なるか、到達不能なら `nullopt`。同じ整数要素型の列を使う（`vector<int>`、`string`、`vector<bool>` など）。
- `blocked` は空なら制限なし。$0<k<N$ のとき、制限を渡す場合は長さ $N-k$ の `unsigned char` 列とし、`blocked[i]!=0` は辺 $(i,i+k)$ の禁止を表す。その他の長さは `invalid_argument`。$k=0$ または $k\ge N$ では何も動かせず、空のマスクのみ受け付ける。
- `count()` は最小回数（`uint64_t`）。`runs()` は高々 $N$ 個の `Run{from,to}` からなる最短手順。各 run は**その時点**の `from` にある要素を `to` まで $k$ ずつ左に引く。`stride()` は元の $k$。
- `for_each_swap(emit)` は各交換を実行順に `emit(i,i+k)` に渡す。回数や圧縮手順だけが必要なら呼ばなくてよい。

~~~cpp
#include "daily/algorithm/FixedStrideSwapPlan.hpp"
#include <cassert>
#include <vector>
int main() {
    using eez::daily::FixedStrideSwapPlan;
    std::vector<int> p{3,8,1,9,2}, q{1,8,2,9,3};
    auto plan = FixedStrideSwapPlan::build(p,q,2);
    assert(plan && plan->count() == 2);
    assert(!FixedStrideSwapPlan::build(p,q,2,std::vector<unsigned char>{1,0,0}));
    plan->for_each_swap([&](auto i, auto j){ std::swap(p[i],p[j]); });
    assert(p == q);
}
~~~

## 判定と最小性

$k>0$ では添字を $k$ で割った余りが変わらず、禁止辺の両側をまたぐこともできない。残った各連結成分は一本道である。**成分ごとに $P,Q$ の値の多重集合が一致**することが必要十分。

同じ値の各出現は、成分内で先頭から順に対応させればよい。同じ値同士を追い越す必要がないため、この対応での転倒数が最小隣接交換回数となる。実装は既存の [隣接交換距離](../string/AdjacentSwapStringDistance.hpp.html) の対応表を利用する。目標の先頭から 1 個ずつ確定し、次に欲しい元要素より前に残っている個数を Fenwick 木で数え、その個数だけ左へ移動する。この手順は転倒を 1 回にちょうど 1 個消すので最短。異なる成分の交換は干渉せず、距離は加算できる。

## 計算量

最大の成分サイズを $L$ とする。構築は $O(N\log L)$ 時間（$L\le1$ は $O(N)$）、$O(N)$ 空間。保存する run は高々 $N$ 個で、回数の参照は $O(1)$。展開のみ実際の交換数 $K$ に比例して $O(K)$ 時間、追加空間 $O(1)$。例えば長さ 20 万で偶数・奇数位置をそれぞれ逆順にすると、9,999,900,000 回の交換を 199,998 runs で保持できる。回数が `uint64_t` で表せない場合は例外。既存の距離 API は、成分内の転倒数の理論上限自体が収まらない場合にも `length_error` を送出する。
