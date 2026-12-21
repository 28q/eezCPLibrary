---
title: 二分文法の最小コスト構文解析
documentation_of: ../../daily/string/WeightedCykParser.hpp
---

## 問題

トークン列と、生成規則ごとにコストの付いた文脈自由文法が与えられる。指定した非終端記号から区間のトークン列を生成できるかを判定し、可能なら最小コストと構文木を求める。

## API

- `WeightedCykParser(states,text,terminal,binary)`：非終端記号は $[0,V)$ の整数で $V>0$。規則に範囲外の記号があれば `std::invalid_argument`。文字列の場合は各バイトを $[0,256)$ の整数とする。任意の `int` トークン列も渡せる。
- `TerminalRule{A,a,w}` は $A\to a$、`BinaryRule{A,B,C,w}` は $A\to BC$。空規則・単項の非終端規則は対象外。
- `cost(l,r,A)`：半開区間 $[l,r)$ の最小コスト。空区間も指定できるが、空規則がないので `std::nullopt`。その他の生成不能な区間も同様。
- `parse(l,r,A)`：最小コスト解のノード列を幅優先順（先頭が根）で返す。生成不能なら `std::nullopt`。各ノードの `rule` は、終端規則・二分規則それぞれの入力配列での 0-indexed 番号。`terminal()` が偽のノードの `left,right` は結果配列内の子の添字。
- コストは符号付き64ビット。前処理中、実際に比較する候補の3項の和が範囲外なら `std::overflow_error`。その候補が最適でない場合や、照会しない区間でも送出し得る。範囲外の状態や区間の照会は `std::out_of_range`。

~~~cpp
#include "daily/string/WeightedCykParser.hpp"
#include <cassert>
int main() {
    using P = eez::daily::WeightedCykParser;
    const P::TerminalRule terminal[] = { {1,'a',2}, {2,'b',3} };
    const P::BinaryRule binary[] = { {0,1,2,-1} };
    const P p(3,"ab",terminal,binary);
    assert(p.cost(0,2,0) == 4 && p.parse(0,2,0)->size() == 3);
}
~~~

## 計算量

列長 $N$、非終端記号数 $V$、終端規則数 $T$、二分規則数 $B$ に対して、
非空列の前処理時間 $O(N^2V+NT+N^3B)$、領域 $O(N^2V+B)$。空列では時間 $O(V+T+B)$、領域 $O(V+B)$。
コスト照会は $O(1)$、長さ $m$ の生成可能な区間の構文木は $2m-1$ ノードで、復元は $O(m)$。
