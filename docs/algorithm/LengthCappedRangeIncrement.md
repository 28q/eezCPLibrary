---
title: 長さ上限つきの区間 +1 で目標列にする最小手数
documentation_of: ../../daily/algorithm/LengthCappedRangeIncrement.hpp
---

整数列 $P,Q$ と非負整数 $K$ が与えられる。1 手で、**長さが 1 以上 $K$ 以下**の区間内の全要素に $1$ を加える。$P$ を $Q$ にする最小手数と、それを達成する区間列を求める。区間の長さが「ちょうど $K$」に固定された問題でも、加減算の両方を使う問題でもない。

例えば $K=3$ で $[0,0,0,0]$ から $[1,2,1,1]$ にするには、半開区間 $[0,2)$ と $[1,4)$ の **2 手**。位置 2 で必要数が減ったとき、先に始めた区間を残してしまうと、位置 3 でもう 1 手必要になる。

## API

名前空間は `eez::daily`。$P,Q$ は `size()` と添字アクセスを持つ符号付き 64 bit 以下の整数列。異なる符号付き整数型どうしでもよい。端点はすべて 0 始まりの半開区間。

| 関数 | 結果 |
|---|---|
| `length_capped_range_increment_count(p,q,k)` | 最小手数。到達不能なら `nullopt` |
| `length_capped_range_increment_plan(p,q,k)` | 最小手数と、圧縮した操作列。到達不能なら `nullopt` |
| `right_capped_range_increment_count(p,q,max_right)` / `…_plan(p,q,max_right)` | 開始位置 $l$ ごとの最遠右端 $b_l$ を指定。$l<r\le b_l$ の任意の区間 $[l,r)$ を使える |

手数は [上限のない区間加算](UnitRangeAdditionTransform.hpp.html) と同じ `UnitRangeAdditionCount`。64 bit 2 語に収め、`decimal()` で十進表示できる。手順の `count` はその最小手数、`batches` の各要素 `{left,right,delta,repeat}` はその区間に $+1$ を `repeat` 回加えるという意味で、`delta` は必ず $+1$。各 `repeat` は `uint64_t` に収まる。元の $P$ も $Q$ も変更しない。

**可否。** 長さが違うか、ある $i$ で $P_i>Q_i$ なら不可能。$K>0$ なら他の条件はなく、$K=0$ では初めから等しい場合のみ可能。空列同士は 0 手。

**位置ごとの上限。** `std::span<const std::size_t>` で $N$ 個の値を渡す（`vector<size_t>` も可）。$i\le b_i\le N$ かつ $b_i$ が非減少であること。同じ長さの入力で上限列がこの規約を満たさなければ `invalid_argument`。$b_i=i$ はその位置から開始不可で、単調性よりそれ以前の区間でも位置 $i$ を覆えない。したがってその位置だけは $P_i=Q_i$ が必要。他の位置は単独で増やせるので、これで十分。例えば区間がある境界を越えられない場合、$b_i$ をその区画の右端にする。非単調な終了条件には対応しない。

~~~cpp
#include "daily/algorithm/LengthCappedRangeIncrement.hpp"
#include <cassert>
#include <vector>
int main() {
    using namespace eez::daily;
    std::vector<int> p(4), q{1,2,1,1};
    auto plan=length_capped_range_increment_plan(p,q,3);
    assert(plan && plan->count.decimal()=="2");
    for (auto [l,r,delta,times]:plan->batches) {
        assert(r-l<=3 && delta==1);
        for (auto i=l;i<r;++i) p[i]+=static_cast<int>(times); // この例では times=1
    }
    assert(p==q);
    std::vector<std::size_t> barrier{2,2,4,4};
    assert(right_capped_range_increment_count(std::vector<int>(4),std::vector<int>(4,1),barrier)->lo==2);
}
~~~

## 最短になる理由

高さの差を $d_i=Q_i-P_i$ とする。位置 $i$ をちょうど $d_i$ 本の区間が覆えばよい。左から走査して、右端の上限に達したものを閉じる。残りが多ければ開始位置が古いものから閉じ、足りなければ不足した分だけ $i$ で開く。固定上限版は $b_l=\min(N,l+K)$ の場合にあたる。

この方針と $i$ の直前まで同じ決定をした最適解を取る。

1. **余計な終了と開始をなくせる。** まだ続けられる $[l,i)$ を閉じながら $[i,t)$ を新しく開いた場合、$t\le b_l$ なら一本にできる。$t>b_l$ なら二本を $[l,b_l),[b_l,t)$ に替える。$i<b_l<t$ かつ $b_{b_l}\ge b_i\ge t$ なので両方とも合法である。どちらも被覆数を変えず、手数を増やさず、$i$ での余計な開始を取り除ける。
2. **古い開始を先に閉じてよい。** $u<v<i$ で、古い方の $[u,t)$ が続いて新しい方の $[v,i)$ が終わるなら、$[u,i),[v,t)$ に替える。$b_u\le b_v$ なので新しい方は $t$ まで伸ばせる。被覆も手数も同じで、以前の判断は変わらない。

よって毎回この走査に合わせた最適解が存在する。実装では同じ位置で開く区間を本数でまとめ、両端キューから古い順に閉じる。各開始グループがすべて閉じられるのは一度で、部分的に閉じるのは 1 位置に高々一度。その位置では新規に開かないので、出力は合計でも **$N$ バッチ以下**。単位操作数に比例した展開は不要である。

## 計算量・検証

すべて $O(N)$ 時間。固定上限が $1\le K<N$ なら出力以外の空間は $O(K)$、位置別上限版は $O(N)$。$K\ge N$ では上限なしの実装を再利用し、手数のみは追加 $O(1)$、手順構成は $O(N)$ 空間。$K=0$ は追加 $O(1)$ 空間。

各座標の高さを 0・1・2 とした小さい列で、許された区間を実際に加算する BFS と 91,676 組を比較した。非減少の右端上限や「開始不可」も列挙し、最短手順を再生する。長さ 200,001 の列で、符号付き 64 bit の最小値から最大値までの一様増加と、増やす位置が交互に現れる例について、圧縮手順のまま正確な 2 語の手数と全位置を検証する。
