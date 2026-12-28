---
title: 任意の1枚を指定されても長方形を同面積ポリオミノで埋められるか判定する
documentation_of: ../../daily/algorithm/AdversarialOminoRectangle.hpp
---

相手が面積Xの自由ポリオミノを一つ選ぶ。その形を少なくとも一枚使い、残りには任意形のXオミノを使ってH×Wを完全に覆えるかを求める。

## API

`adversarial_omino_rectangle(x,h,w)`。回転・反転可。全てが同じ形という問題ではない。

名前空間は `eez::daily::board`。座標は0始まり。

{% raw %}
~~~cpp
#include "daily/algorithm/AdversarialOminoRectangle.hpp"
#include <cassert>
int main() {
    using namespace eez::daily::board;
    assert(adversarial_omino_rectangle(5,3,10)&&!adversarial_omino_rectangle(5,3,5));
}
~~~
{% endraw %}

## 正当性

面積・長い棒・短辺の張出しに加え、7以上では穴を作る形がある。6以下の自由オミノを場合分けすると残る禁止はX=3の幅1、X=4の幅2以下、X=5の幅2以下と3×5、X=6の幅3以下。[公式の形別分類](https://github.com/google/coding-competitions-archive/blob/main/codejam/2015/qualification_round/ominous_omino/problem_statement/analysis.html)。

## 計算量・制約

時間・空間 $O(1)$。辺長は正の32bit。
