---
title: 隣り合う小さい値を吸収して列を縮める
documentation_of: ../../daily/algorithm/StrictNeighborAbsorption.hpp
---

## 問題

正整数列 $P,Q$ が与えられる。1 手で隣り合う **異なる** 2 要素を選び、大きい要素に小さい要素の値を足してから、小さい方を削除する。$P$ を $Q$ にできるか判定し、可能なら手数と手順を求める。

例：$[3,3,1]\to[7]$ では、真ん中の $3$ が右の $1$ を吸収し、得られた $4$ が左の $3$ を吸収する。$[3,3]\to[6]$ は合計が同じでも、等しい要素を吸収できないため不可能。

## 使用例

~~~cpp
#include "daily/algorithm/StrictNeighborAbsorption.hpp"
#include <cassert>
#include <cstdio>
#include <vector>

int main() {
    std::vector<int> p{3,3,1,4}, q{7,4};
    auto plan = eez::daily::strict_neighbor_absorption_plan(p,q);
    assert(plan && plan->count == 2);
    plan->for_each_step([](const auto& s) {
        std::printf("%zu %c\n", s.eater_index + 1, s.direction);
    }); // 1 始まりの出力: 2 R, 2 L
}
~~~

## API と計算量

| API (`eez::daily`) | 結果 |
|---|---|
| `strict_neighbor_absorption_count(p,q)` | 不可能なら `nullopt`。可能なら必ず $N-M$ 手 |
| `strict_neighbor_absorption_plan(p,q)` | 不可能なら `nullopt`。可能なら `count` と圧縮した手順 `blocks` を返す |
| `plan.for_each_step(visit)` | 時系列に 1 手ずつ渡す。`eater_index` は**各操作直前**の添字、`direction` は被吸収側が左なら `'L'`、右なら `'R'`。元の添字は `eater_id, eaten_id` |

添字はすべて 0 始まり。`blocks` は複数の要素からなる各目標区間について、元列での半開区間 `[first,last)`、生き残る元添字 `pivot`、目標添字 `target`、先に左側を吸収するかを示す `left_first` を持つ。単独要素に手は不要なので記録しない。

列 $P,Q$ の長さをそれぞれ $N,M$、圧縮区間数を $B$ とすると、判定・手順構築は $O(N+M)$ 時間。判定の補助領域は $O(1)$、手順の保存に $O(B)$。展開には $O(N-M)$ 時間、補助領域 $O(1)$ を使う。

添字アクセスできる列を受け取り、$P,Q$ の整数型は異なってもよい（64 bit まで、`bool` は不可）。0 や負数を含めば `std::invalid_argument`。空列同士は 0 手。各ブロックの目標値から引いて境界を求めるため、**列全体の総和は 64 bit に収まらなくてよい**。手順を自分で再生する際の加算型は各目標値を表現できるものを使う。

## なぜこれで判定できるか

1. どの時点でも、生き残った要素は元の連続区間を表し、その値は区間和と一致する。従って $Q$ の各要素を和に持つ連続区間へ $P$ を順に分割する必要がある。全要素が正なので、目標和に初めて達する位置が唯一の境界。超えたら不可能である。
2. 各区間が単独要素ならそのまま残せる。長さ 2 以上で中身が全部同じなら、一手目がない。これ以外なら、区間最大値の中に、隣により小さい値を持つものがある。そこを起点に小さい方を一度吸収すると、**正の値**を足したので、新しい値は元の区間最大値より大きい。残りを両側から順にすべて吸収できる。
3. 各区間で独立にこの操作を行えば $Q$ になる。1 手ごとに列長はちょうど 1 減るので、可能な手順の長さは最短・最長を問わず $N-M$ である。

[Codeforces 733C: Epidemic in Monstropolis](https://codeforces.com/problemset/problem/733/C) と同じ操作。小規模な列では可能な吸収を全列挙する BFS と照合し、手順は毎回その時点の添字を使って再生する。

公式形式で試すには `verification/cf733c_strict_absorption.cpp` をコンパイルする。`python3 verification/check_cf733c_strict_absorption.py <実行ファイルのパス>` は公式サンプル 3 件と独自の 500 要素のケースに対し、出力した添字・方向を実際に適用して確認する（オンライン提出ではない）。
