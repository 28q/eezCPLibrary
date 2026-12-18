---
title: 二分文法の最小コスト構文解析
documentation_of: ../../daily/string/WeightedCykParser.hpp
---

## 問題

トークン列と、生成規則ごとにコストの付いた文脈自由文法が与えられる。指定した非終端記号から区間のトークン列を生成できるかを判定し、可能なら最小コストと構文木を求める。

## API

- `WeightedCykParser(states,text,terminal,binary)`：非終端記号は $[0,V)$ の整数。文字列の場合は各バイトを $[0,256)$ の整数とする。任意の `int` トークン列も渡せる。
- `TerminalRule{A,a,w}` は $A\to a$、`BinaryRule{A,B,C,w}` は $A\to BC$。空規則・単項の非終端規則は対象外。
- `cost(l,r,A)`：半開区間 $[l,r)$ の最小コスト。生成できない場合は `nullopt`。
- `parse(l,r,A)`：最小コスト解のノード列。先頭が根。各ノードは区間・非終端記号・規則の入力番号を持つ。二分規則のノードは子の番号も持ち、`terminal()` が真のとき子はない。
- コストは符号付き64ビット。検討した候補のコストが範囲外なら例外。範囲外の状態や区間の照会も例外。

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
前処理時間 $O((N+1)^2 V + (N+1)T + (N+1)^3 B)$、領域 $O((N+1)^2 V+B)$。
コスト照会は $O(1)$、構文木の復元はそのノード数に比例する。
