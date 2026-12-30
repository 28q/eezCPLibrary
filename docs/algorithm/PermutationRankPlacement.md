---
title: 単一サイクル割当・小規模順位差分配置
documentation_of: ../../daily/algorithm/PermutationRankPlacement.hpp
---

名前空間 `eez::daily::arrangement`。添字・置換の値は $0$ 始まり（$0,\ldots,N-1$）。公式問題が1始まりなら値・添字を変換する。区間は半開区間。固定の操作条件ごとに別のAPIを提供する。欲しい問題を以下から選ぶ。

~~~cpp
#include "daily/algorithm/PermutationRankPlacement.hpp"
#include <cassert>
using namespace eez::daily::arrangement;
int main() {
    auto q=maximize_forced_forward_swap_matches({1,1,2},{1,2,3});
    assert(q.matches==2);
    auto r=possible_ranks_from_differences(3,{ {0,1,2} });
    assert(r && (*r)[0]==4 && (*r)[1]==1 && (*r)[2]==2);
}
~~~

<a id="maximum-matches-after-forced-forward-swaps"></a>

## 逐次後方交換を必ず行う再配置で一致数最大

2列A,Bが与えられる。各i=0,…,N−2の順でj>iを必ず選びA[i],A[j]を交換する。最終的にBと一致する位置の個数を最大化する。

`maximize_forced_forward_swap_matches(a,b)`：最大一致数と各iの選択j。

このSattolo型交換列が生成する位置置換は単一サイクルであり、逆に各単一サイクルは値を順に確定させて実現できる。位置iをラベルB[i]→A[i]の有向辺とし、単一サイクルで辺iから辺jへ繋ぐときA[i]=B[j]なら1一致。各辺を一度使う最小本数の有向trail被覆を作れば、trail内の継ぎ目は全て一致し、全辺を循環連結して不一致を最小化できる（1本のEuler閉路なら全一致）。trail被覆の最小性は不一致で切ったtrail本数から下界を与える。ラベル圧縮、Euler被覆、サイクルから交換列を復元。時間 $O(N\log N)$、空間 $O(N)$。[ARC220 B](https://atcoder.jp/contests/arc220/tasks/arc220_b)。

<a id="possible-ranks-from-pairwise-rank-differences"></a>

## 順位差制約を満たす各要素の可能な順位

N人の順位が0,…,N−1で相異なり、指定された人ペアの順位差が完全に与えられる。全条件を満たす順位付けのうち各人の取り得る順位集合を求める。

`possible_ranks_from_differences(n,constraints)`：各人の可能順位のビット集合、または nullopt（解なし）。N≤18。

差分グラフの各連結成分は全順位の相対値が確定する。矛盾・相対順位重複を検査し、正規化した成分の順位集合を平行移動する全候補を用意。成分順の前方・後方の到達使用順位集合DPを計算し、ある成分候補の前後で互いに重ならず全順位を埋められるかを検査する。各成分の全可行移動から各人の順位集合を得る。時間 $O(N^2 2^N+M)$、空間 $O(N2^N+M)$。[ABC352 F](https://atcoder.jp/contests/abc352/tasks/abc352_f)。
