---
title: 最長共通部分列（LCS）の長さと復元
documentation_of: ../../daily/algorithm/LongestCommonSubsequence.hpp
---

二つの列に対して、両方から順序を保って取り出せる最長の部分列の長さと、その添字の対応を求める。

## API

名前空間は `eez::daily`。

- `lcs_length(a,b,eq={})`：最長共通部分列の長さ。連続部分文字列ではなく、途中を飛ばしてよい。
- `lcs_indices(a,b,eq={})`：対応する $0$ 始まりの添字対 $(i,j)$ の列。両軸で狭義増加し、各対で `eq(a[i],b[j])` が真になる。最適解が複数なら一つ。共通要素がなければ空。
- 列・要素の型は同一でなくてかまいません。`eq` は `eq(a[i],b[j])` の順で呼び、軸を入れ替えても引数の順は変えません。各添字対で合うかどうかを一貫して判定できればよく、対称な等値関数である必要はありません。
  長さの取得、添字アクセス、照合は定数時間とします。

~~~cpp
#include "daily/algorithm/LongestCommonSubsequence.hpp"
#include <cassert>
#include <string>
#include <vector>
int main() {
    using namespace eez::daily;
    std::string a="AXBC", b="ABC";
    auto pairs=lcs_indices(a,b);
    assert(lcs_length(a,b)==3);
    std::string s;
    for(auto [i,j]:pairs) { assert(a[i]==b[j]); s+=a[i]; }
    assert(s=="ABC");
}
~~~

## 計算量

長さのみは短い列に沿って DP を 1 行ずつ更新する。復元は長い列を二分し、前向きと後ろ向きの DP から短い列の分割点を決める（Hirschberg 法）。前後の行を破棄してから再帰する。

どちらも時間 $O(NM)$（空列は定数時間）。$K=\min(N,M)$、$H=\max(N,M)$ とすると、長さのみの作業領域は $O(K)$。復元は作業領域 $O(K+\log H)$ と、長さ $L$ の出力 $O(L)$（空列の作業領域は定数）。

## 検証

短い 3 値列の全組と乱数列を含む 16,341 組で、長さを独立な二次元 DP と照合し、復元された添字の一致・順序を確認した。異なる型どうしの照合関数も両方向の軸選択で検証した。
