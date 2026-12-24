---
title: 連続 3 要素の右回転だけで列を一致させる
documentation_of: ../../daily/algorithm/AdjacentTripleRotation.hpp
---

列 $P,Q$ が与えられる。一回の操作で、連続する 3 要素を $(a,b,c)\to(c,a,b)$ と**右に 1 個だけ**回す。$P$ を $Q$ にできるか判定し、可能なら回転手順とその回数を求める。値の重複を許す。

$(a,b,c)\to(c,a,b)$ は $1$ 回だが、$(a,b,c)\to(b,c,a)$ は右回転が $2$ 回必要。出力の回数は一貫して右回転を単位とする。

## API

`eez::daily` 名前空間。$N\le 2^{31}-1$。同一型の列に `size()`、添字アクセス、`value_type` が必要で、値はコピー可能・狭義弱順序で比較可能とする。比較上同値な値を等しいものとして扱う。

- `adjacent_triple_rotation_reachable(p,q)`：到達可能なら真。
- `adjacent_triple_rotation_plan(p,q)`：不可能なら `std::nullopt`、可能なら手順を圧縮した結果。長さ 3 未満では操作できず、同じ列のみ成功する。
- `plan->operation_count`：**返した手順**の正確な回数（`uint64_t`）。一般の最小回数ではない。例えば $0123456\to0124365$ は最短 $2$ 回だが、この構成は $4$ 回を返す。
- `plan->phases`：高々 $N$ 個の `{from,to}`。各段階の開始時に `from` にある要素を `to` まで運ぶ。右回転の開始位置を `from-2, from-4, ...` と降ろし、差が奇数なら最後に `to` でさらに 2 回右回転する。
- `plan->for_each_move(visit)`：実際の右回転の開始添字を順番に `visit(i)` へ渡す。回数だけを使うときは展開しなくてよい。

~~~cpp
#include "daily/algorithm/AdjacentTripleRotation.hpp"
#include <algorithm>
#include <cassert>
#include <string>
int main() {
    using namespace eez::daily;
    std::string p = "abc", q = "bca";
    auto plan = adjacent_triple_rotation_plan(p, q);
    assert(plan && plan->operation_count == 2);
    plan->for_each_move([&](int i) {
        std::rotate(p.begin()+i, p.begin()+i+2, p.begin()+i+3);
    });
    assert(p == q);
    assert(!adjacent_triple_rotation_reachable(std::string("abc"), std::string("bac")));
    assert(adjacent_triple_rotation_reachable(std::string("aab"), std::string("aba")));
}
~~~

## 到達条件と構成

まず長さと値の多重集合の一致が必要。各要素に元の位置番号を付け、同じ値は出現順で $Q$ の位置と対応させる。右回転は交換 2 回に等しいので、この番号の置換が奇置換なら、その対応を保つままでは不可能。値がすべて異なるならこの条件がそのまま判定になる。重複が 1 組でもあれば、その 2 個の対応だけを交換して偶置換にできる。

偶置換からは次のように必ず構成できる。目標を左から順に確定し、欲しい番号が $d$ 個右なら、まず $\lfloor d/2\rfloor$ 回の右回転で 2 個ずつ左へ運ぶ。$d$ が奇数なら先頭の $[a,x,b]$ を 2 回右回転して $[x,b,a]$ にする。残りが 2 個になるまで繰り返す。確定部分は一致し、偶奇は変わらないので、残りの 2 個も一致する。

要素を 2 個ずつ左に動かしても、運んだもの以外の相対順は変わらない。奇数距離の最後にだけ、残った先頭 2 個が入れ替わる。このため列全体を回し直す代わりに、Fenwick 木で未確定な位置の順位を調べ、削除と先頭 2 個の番号交換だけで全段階を記録できる。

## 計算量・検証

判定・圧縮手順の生成はともに $O(N\log N)$ 時間、$O(N)$ 空間。展開は出力する操作数を $K$ として $O(K)$ 時間。標準の右回転を $1$ 本の有向辺として BFS を行い、重複列を含む 71,470 組で可否と手順再生を照合した。長さ 20 万で 50 億回の右回転になる例を、10 万段階に圧縮したまま検査する。

## 対応する問題

[AtCoder ARC136 B — Triple Shift](https://atcoder.jp/contests/arc136/tasks/arc136_b) は、連続する 3 項にこのライブラリと同じ向きの右回転だけを許す。任意の 3 添字を選ぶ操作ではない。入力の 2 列をそのまま `adjacent_triple_rotation_reachable(a,b)` に渡し、真なら `Yes`、偽なら `No` を出力すればよい。重複値も許される。手順の生成や展開は不要。公式 3 サンプルの判定をローカルで確認した（オンライン提出ではない）。
