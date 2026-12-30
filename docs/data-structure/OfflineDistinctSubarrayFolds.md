---
title: 区間内の部分配列の結合演算による集約値の種類数・k番目
documentation_of: ../../fast/data-structure/OfflineDistinctSubarrayFolds.hpp
---

## 問題

列 $a$ と結合的な二項演算が与えられる。
各問い合わせの半開区間 $[l,r)$ に含まれる部分配列を左から順に fold し、
得られる値の種類数を求める。部分配列の長さは共通の $[A,B]$ に制限できる。

必要なら、異なる値のうち昇順で $k$ 番目と、その値を取る部分配列も返す。
例えば $a=(6,10,15)$ の区間全体では、部分配列 GCD は $$\{1,2,5,6,10,15\}$$。
一方、$a=(6,6,6)$ では部分配列は 6 個あるが、GCD は 1 種類だけ。

## API

`#include "fast/data-structure/OfflineDistinctSubarrayFolds.hpp"`、名前空間は `eez::fast`。

- `offline_distinct_subarray_folds<T>(values, op, queries, options, less)`：
  問い合わせ順に答えを返す。`op(x,y)` は左区間の fold $x$ に右区間の fold $y$ を続ける。
  単位元や可換性は不要。
- `DistinctSubarrayFoldRange{l,r,kth}`：対象位置と任意の $0$ 始まり順位。
  `kth` を省略するか、指定順位が範囲外なら、種類数だけ返す。空区間の種類数は 0。
- `DistinctSubarrayFoldOptions{min_length,max_length,max_suffix_runs}`：
  長さ範囲は両端を含む。既定は正の長さすべて、走査は合計 400 万 run まで。
  予算には、対象になる照会の最小の左端から最大の右端までの走査を含む。
- 答えの `count` は種類数。`kth` があれば `{value,l,r}` を持つ。
  証拠区間は左端が最大のもの、同じ左端なら右端が最小のもの。

`less` は狭義弱順序で、双方向に偽となる値を同じ種類として数える。等価な値に同じ右側の値を結合しても
等価であることが必要。順位の値はその等価類の代表で、証拠区間の fold がその代表と等価になる。
通常の整数比較なら fold と代表は一致する。加算などの演算は、途中結果も型の範囲に収まるものを使う。
値はコピー構築できればよく、ムーブ構築や代入は不要。

位置の範囲外は `out_of_range`、長さ 0 を含む指定や逆順の長さ範囲は `invalid_argument`。
走査が予算を超える場合や、内部の 32 ビット位置・種類番号で表せない場合は `length_error`。
長さ制限によって不可能な問い合わせは走査せず 0 を返す。
すべて短区間で部分配列の総数が少ない場合は、前処理なしで直接数える。

~~~cpp
#include "fast/data-structure/OfflineDistinctSubarrayFolds.hpp"
#include <cassert>
#include <numeric>

int main() {
    using namespace eez::fast;
    const unsigned a[]{6,10,15};
    const DistinctSubarrayFoldRange q[]{ {0,3,1}, {1,3,1}, {0,3} };
    const auto gcd=[](unsigned x,unsigned y){return std::gcd(x,y);};
    const auto result=offline_distinct_subarray_folds<unsigned>(a,gcd,q);
    assert(result[0].count==6 && result[0].kth->value==2);
    assert(result[0].kth->l==0 && result[0].kth->r==2);
    assert(result[1].count==3 && result[1].kth->value==10);
    assert(!result[2].kth);
    const auto len2=offline_distinct_subarray_folds<unsigned>(a,gcd,q,{2,2});
    assert(len2[0].count==2 && len2[0].kth->value==5);
}
~~~

## 仕組み

右端 $r$ を固定すると、始点が連続して同じ fold を与える部分を 1 つの run としてまとめられる。
右端を 1 つ進めるたびに、各 run の値に次の要素を結合し、隣接して同じ値になった run を結合する。
長さが $B$ を超える始点は、その後も対象にならないので捨てる。

各右端で、長さ $[A,B]$ を満たす始点のうち、値ごとに最大の始点だけを記録する。
右端 $R$ までに記録した最大始点が $L$ 以上なら、その値が $[L,R)$ 内に現れる。
Fenwick tree でその種類数を保つ。順位が必要な問い合わせは値を二分し、
左半分に含まれる種類数を同じ右端走査で数えて進む側を決める。
最大始点が更新された最初の右端を証拠として保持する。

## 計算量

$N$ は走査する位置数、$Q$ は問い合わせ数、$S$ は長さ $B$ 以下の suffix run 総数、
$U$ は値ごとの最大始点の更新数、$D$ は対象となる値の種類数。$U\le S$。
小さい入力でも対数項は少なくとも定数時間とする。

- 種類数だけ：$O(N+S\log D+(U+Q)\log N+Q\log Q)$。
- 有効な順位照会 $K$ 件には、さらに $O((U+K)\log D\log N)$。
- 作業領域は $O(N+U+Q)$。結合・値の比較・コピーを定数時間とした場合の計算量。

整数の GCD やビット OR・AND では右端ごとの run 数が小さくなりやすい。
一般の演算まで速くなるわけではない。例えば全要素が 1 の列を和で fold し、長さ制限がなければ
$S=\Theta(N^2)$ になる。予算を増やすより、短区間の少数の照会には各区間を直接処理する方法が向く。

出現回数を数える場合は
[OfflineSubarrayFoldCounts](https://28q.github.io/eezCPLibrary/fast/data-structure/OfflineSubarrayFoldCounts.hpp.html) を参照。

## 実測

`benchmarks/offline_distinct_subarray_folds.cpp`、GCC 14、`-O3 -DNDEBUG -mno-avx -mno-avx2`。
同じ CPU に固定した 3 回の中央値、前処理も含む。長さ $2$〜$31$。
run 走査法は全右端の suffix run を一度だけ作り、照会ごとに有効な種類を数える。
順位と証拠も含めて同じ答えになることを確認した。

| 条件 | 本実装 | run 走査法 | 直接列挙 |
| --- | ---: | ---: | ---: |
| GCD 種類数、4 万要素・1 万照会、広い区間 | 8.65 ms | 1,351 ms | 未計測 |
| OR 種類数と順位、6.5 万要素・1.1 万照会、広い区間 | 79.4 ms | 8,984 ms | 未計測 |
| OR 種類数と順位、同サイズ・長さ 0〜9 の区間 | 10.8 ms | 46.8 ms | 13.6 ms |
| GCD 種類数と順位、6.5 万要素・広い区間 8 照会 | 35.1 ms | 18.0 ms | 未計測 |

少数の照会では run を走査するだけの方が速い場合がある。短区間の行では本実装も前処理なしで直接数えている。

検索例：区間 GCD の種類数、bit OR の異なる値、部分配列 fold の順位、distinct subarray aggregates。
