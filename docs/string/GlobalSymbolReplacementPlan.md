---
title: 同一記号の全出現を一括置換する最小列変換回数
documentation_of: ../../daily/string/GlobalSymbolReplacementPlan.hpp
---

## 問題

列 $P,Q$ と使用可能な記号集合が与えられる。1 手で記号 $x,y$ を選び、現在 $x$ である**すべての位置**を同時に $y$ にする。$P$ を $Q$ に変えられるかを判定し、可能なら最短の置換手順を求める。

使える記号が `a,b` しかない場合、`ab` を `ba` にはできない。一方、控えの記号 `c` があれば `a→c, b→a, c→b` の 3 手で入れ替えられる。

## API

- `global_symbol_replacement_plan(P, Q, k)`：整数列を `span<const int>` として渡す。使用可能な記号は $0,\ldots,k-1$。結果は `optional<vector<pair<int,int>>>`。
- `global_symbol_replacement_plan(P, Q, alphabet)`：3 引数を `string_view` として渡す。アルファベットは使えるバイト値を**重複なく**並べたもの。結果は `optional<vector<pair<char,char>>>`。文字列中に出現しない予備記号も指定できる。

返り値の `(x,y)` を先頭から順に実行する。要素数が最小手数。長さ不一致、範囲外の記号、不正なアルファベット、変換不能は `nullopt`。同じ有効な列同士は空の手順になる。

~~~cpp
#include "daily/string/GlobalSymbolReplacementPlan.hpp"
#include <algorithm>
#include <cassert>
#include <string>
int main() {
    std::string s = "abc";
    const auto p = eez::daily::global_symbol_replacement_plan(s, "baa", "abc");
    assert(p && p->size() == 3);
    for (auto [x,y] : *p) std::replace(s.begin(), s.end(), x, y);
    assert(s == "baa");
}
~~~

## 判定・最小手数

元の同じ記号は一度も分離できない。そのため「$P$ の記号 $x$ は $Q$ のどの記号になるか」が一意でなければ不可能。対応を $x\to f(x)$ の有向辺とし、自己ループを除く。

このグラフで、非自明な辺数を $E$、外から辺が入らない長さ 2 以上の閉路の個数を $C$ とする。可能なとき最小手数は $E+C$。

- 木状の部分は、行き先の処理を済ませてから一斉置換すれば各辺に 1 手で足りる。
- 閉路の頂点 $a$ に外から $w\to a$ が入るなら、閉路上の直前の記号 $z$ と $w$ は同じ目標を持つ。最初に $z\to w$ とまとめ、空いた $z$ から閉路を逆順に埋め、最後に $w\to a$ とする。余分な 1 手は不要。
- 純粋な閉路は空の記号を経由して処理する。前の二種類を処理した後なら、$Q$ にない記号は空で、何個の閉路にも使い回せる。そのような記号がなく非自明な純粋閉路が残れば、全記号を使った非恒等な置換となり、最初の変更で種類数が減るので不可能。

下界として、各非自明な辺の元記号は少なくとも 1 回、自分が最初にいた位置のラベルから動く必要がある。純粋閉路の各目標は他の元記号と共有されないため、閉路の中身を初めて動かす 1 手では、どの占有済み記号ともまとめられず、空き記号に退避するしかない。そのグループを改めて動かす 1 手は他の元記号の初回移動と兼ねられない。上の手順はこの下界を達成する。

## 計算量・関連問題

列長 $N$、使用可能な記号数 $K$ に対し、時間 $O(N+K)$、入力以外の領域 $O(K)$。入次数 0 の記号を取り除くと閉路だけが残り、再帰は不要。
[USACO 2023 January Silver: Find and Replace](https://usaco.org/index.php?cpid=1278&page=viewproblem2) は英字 52 種類で最小手数を求める場合。[公式解説](https://usaco.org/current/data/sol_prob1_silver_jan23.html)も参照。
