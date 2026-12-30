---
title: 区間分割 DP（開始費用＋区間内の端点対の重み和の最小化）
documentation_of: ../../fast/dp/InternalSpanPartition.hpp
---

## 問題

長さ $N$ の開始費用列 $c$ と添字対 $a,b$ の重み $w_{a,b}$ が与えられる。列を空でない半開区間 $[l,r)$ に分割する。各区間の費用を

$$c_l + \sum_{l \le a \le b < r} w_{a,b}$$

とし、全区間の費用の総和を最小化する。指定のない添字対の重みは 0 で、重複する添字対の重みは加算する。各区間の長さは $L$ 以上 $U$ 以下とし、区間数を自由にする場合と、ちょうど $K$ 個にする場合を扱う。

## API

`using Plan = eez::fast::InternalSpanPartition;`

- `Plan(fee, spans)`：長さ \\(N\\) の `span<const int64_t>` と `span<const Plan::Span>` を渡す。`Span{first,last,weight}` の両端は **0-based・両端を含む**。入力はコピーされる。
- `plan.any_groups(L=1, U=INT_MAX, restore=true)`：区間数を指定せずに解く。
- `plan.exact_groups(K, L=1, U=INT_MAX, restore=true)`：ちょうど \\(K\\) 区間で解く。
- 不可能なら `std::nullopt`。可能なら `.cost` は符号付き128ビット整数、`.cuts` は \\(0\\) および \\(N\\) を含む境界列。`restore=false` なら費用のみを計算し、境界列は空。費用が等しい遷移は最後の区間の開始位置が最小のものを選ぶ。

費用・重みは符号付き64ビット。負値・重複ペア・同じ位置のペアを許し、重複はそれぞれ課金する。
\\(0\\le a\\le b<N\\)、\\(1\\le L\\le U\\)、\\(K\\ge0\\) が必要。要素数とペア数は `INT_MAX` 未満。
空列の分割は0区間・費用0（境界は `{0}`）。

## 仕組みと計算量

右端 \\(r\\) を順に伸ばし、開始位置 \\(l\\) の候補値「直前までの費用＋開始費用＋区間 \\([l,r)\\) の重み」を管理する。
\\(b=r-1\\) の各ペア \\((a,b,w)\\) は、ちょうど \\(l\\le a\\) の候補に新しく含まれる。そこで候補の接頭辞に \\(w\\) を一括加算し、\\(\\max(0,r-U)\\le l\\le r-L\\) 上の最小値を取る。
区間数を固定するときは直前の層の費用から候補を作る。区間数が自由なら同じ層ですでに確定した接頭辞の費用を使う。

\\(M\\) ペアの分類は \\(O(N+M)\\)。\\(N\\ge2\\) のとき、区間数が自由なら \\(O((N+M)\\log N)\\) 時間、ちょうど \\(K\\) 個なら \\(O(K(N+M)\\log N)\\) 時間。
領域は \\(O(N+M)\\)。区間数固定で境界も復元する場合のみ \\(O(KN)\\) を追加する。
最大長が短い場合やペアが密な場合には、木の代わりに開始位置を後ろから走査する。右端が通過したペアの重みを左端別に足しておけば、区間内重みを接尾和で取得でき、1層 $$O(M+N\min(N,U))$$。どちらを使うかは $$N,M,U$$ から仕事量を見積もって決める。どちらでも結果と同点時の規則は同じ。

## ベンチマーク

`benchmarks/internal_span_partition.cpp` で、同じ入力の64ビット二次DPと照合できる。GCC 14、`-O3 -mno-avx -mno-avx2`、固定シード、5回交互に実行した中央値（構築を含む）の一例：

| 入力 | 二次DPに対する倍率 |
| --- | ---: |
| $$N=6144,M=12288$$、正負混在・区間数自由 | 8.85倍 |
| $$N=2048,M=4096,K=8$$ | 5.83倍 |
| $$N=4096,M=8192,U=7$$、短いペアが中心 | 4.64倍 |
| $$N=512,M=131072$$、密なペア | 0.70倍 |

密な入力では構築時間が支配的で、直接DPの方が速い場合がある。倍率は入力と環境に依存する。

## 使用例

~~~cpp
#include "fast/dp/InternalSpanPartition.hpp"
#include <cassert>
int main() {
    using Plan = eez::fast::InternalSpanPartition;
    std::vector<std::int64_t> fee{2,2,2,2};
    std::vector<Plan::Span> pairs{ {0,2,7},{1,3,8},{0,1,-3}};
    Plan plan(fee,pairs);
    auto r=plan.exact_groups(2);
    assert(r && r->cost==1 && r->cuts==std::vector<int>({0,2,4}));
    assert(plan.any_groups(1,4,false)->cost==1);
}
~~~
