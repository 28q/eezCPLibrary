---
title: 区間を現在の最大値・最小値で上書きする最短手順
documentation_of: ../../daily/algorithm/IntervalExtremumOverwrite.hpp
---

## 問題

全順序をもつ要素の列 $P,Q$ が与えられる。1 手で区間を一つ選び、その区間の**現在の最大値**ですべての要素を上書きする。$P$ を $Q$ にできるかを判定し、できるなら最小手数の区間列を返す。すべての操作で最大値の代わりに最小値を使う版もある。

例えば $[3,2,1,1,1]$ から $[3,3,3,2,2]$ へは、まず $[1,5)$ を 2 に、次に $[0,3)$ を 3 に上書きする。0 始まりの半開区間で 2 手である。

## API

- `interval_set_to_max_plan(P,Q)`：各区間の最大値を使う。
- `interval_set_to_min_plan(P,Q)`：各区間の最小値を使う。値の符号反転は行わない。

いずれも入力は `size()` と添字参照をもつ同型の列（`vector`, `array`, `span` など）。要素の大小比較が全順序であること。長さが異なるか到達不能なら `nullopt`。可能なら `vector<pair<size_t,size_t>>` に、実行順に半開区間 $[l,r)$ を格納する。同じ列同士には空の手順を返す。最大と最小を混在させられる問題には使わない。

~~~cpp
#include "daily/algorithm/IntervalExtremumOverwrite.hpp"
#include <algorithm>
#include <cassert>
#include <vector>
int main() {
    std::vector<int> p = {3,2,1,1,1}, q = {3,3,3,2,2};
    const auto plan = eez::daily::interval_set_to_max_plan(p, q);
    assert(plan && plan->size() == 2);
    for (auto [l,r] : *plan) {
        int x = *std::max_element(p.begin()+l, p.begin()+r);
        std::fill(p.begin()+l, p.begin()+r, x);
    }
    assert(p == q);
}
~~~

## 条件と最小性

最大値版を考える。値は減らないので、まず全位置で $P_i\le Q_i$ が必要。ある値 $x$ に対し、$P_i\le x\le Q_i$ を満たす連続区間を極大に取る。

- $P_i>x$ は初めから高すぎる。$Q_i<x$ は $x$ にすると目標を超える。このどちらかの位置を越えて $x$ を伝えることはできない。
- よって元は $P_i<x$ で最終的に $Q_i=x$ の位置がある区間には、元から $x$ の位置が少なくとも一つ必要である。なければ $x$ は外からも中からも用意できない。
- その条件を満たせば、必要な位置全部と元の $x$ を覆う一区間を選ぶ。$x$ の昇順に処理すると、その区間にはまだ $x$ を超える値はなく、元の $x$ も残っている。ゆえに 1 手で足りる。

異なる値は 1 手にまとめられず、同じ値でも別々の極大区間には 1 手ずつ必要。構成はこの下界と一致する。最小値版は不等号と処理順を逆にする。

## 計算量

列長 $N$ に対し時間 $O(N\log N)$、領域 $O(N)$。値の順に、上書きできない位置を順序付き集合で管理する。比較 1 回にかかる時間は定数とする。
[Codeforces 1904D2: Set To Max](https://codeforces.com/problemset/problem/1904/D2) は最大値版で到達可能かだけを答える場合。
