---
data:
  _extendedDependsOn:
  - icon: ':warning:'
    path: daily/algorithm/detail/PermutationInput.hpp
    title: daily/algorithm/detail/PermutationInput.hpp
  _extendedRequiredBy:
  - icon: ':warning:'
    path: tests/sequence_perm2_10.cpp
    title: tests/sequence_perm2_10.cpp
  - icon: ':warning:'
    path: tests/sequence_perm2_10_samples.cpp
    title: tests/sequence_perm2_10_samples.cpp
  _extendedVerifiedWith: []
  _isVerificationFailed: false
  _pathExtension: hpp
  _verificationStatusIcon: ':warning:'
  attributes:
    links:
    - https://28q.github.io/eezCPLibrary/daily/algorithm/PermutationConstructsAndGames.hpp.html
    - https://github.com/28q/eezCPLibrary/blob/main/daily/algorithm/PermutationConstructsAndGames.hpp
  bundledCode: "Traceback (most recent call last):\n  File \"/home/runner/.local/lib/python3.14/site-packages/onlinejudge_verify/documentation/build.py\"\
    , line 71, in _render_source_code_stat\n    bundled_code = language.bundle(stat.path,\
    \ basedir=basedir, options={'include_paths': [basedir]}).decode()\n          \
    \         ~~~~~~~~~~~~~~~^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^\n\
    \  File \"/home/runner/.local/lib/python3.14/site-packages/onlinejudge_verify/languages/cplusplus.py\"\
    , line 187, in bundle\n    bundler.update(path)\n    ~~~~~~~~~~~~~~^^^^^^\n  File\
    \ \"/home/runner/.local/lib/python3.14/site-packages/onlinejudge_verify/languages/cplusplus_bundle.py\"\
    , line 312, in update\n    raise BundleErrorAt(path, i + 1, \"#pragma once found\
    \ in a non-first line\")\nonlinejudge_verify.languages.cplusplus_bundle.BundleErrorAt:\
    \ daily/algorithm/PermutationConstructsAndGames.hpp: line 3: #pragma once found\
    \ in a non-first line\n"
  code: "// https://28q.github.io/eezCPLibrary/daily/algorithm/PermutationConstructsAndGames.hpp.html\n\
    // https://github.com/28q/eezCPLibrary/blob/main/daily/algorithm/PermutationConstructsAndGames.hpp\n\
    #pragma once\n#include \"detail/PermutationInput.hpp\"\n#include <algorithm>\n\
    #include <array>\n#include <bit>\n#include <cstdint>\n#include <numeric>\n#include\
    \ <optional>\n#include <set>\nnamespace eez::daily::arrangement {\n// For every\
    \ value u<v, edge(u,v)=1 iff u precedes v.\ninline std::optional<std::vector<int>>\
    \ permutation_from_complete_pair_order(const std::vector<std::vector<char>>& edge){\n\
    \    int n=detail::size(edge.size());for(auto& r:edge)if(int(r.size())!=n)throw\
    \ std::invalid_argument(\"pair-order square matrix\");\n    std::vector<int> rank(n),p(n,-1);\n\
    \    for(int i=0;i<n;++i){\n        if(edge[i][i])return std::nullopt;\n     \
    \   for(int j=i+1;j<n;++j){\n            if((edge[i][j]!=0&&edge[i][j]!=1)||edge[i][j]!=edge[j][i])return\
    \ std::nullopt;\n            ++rank[edge[i][j]?j:i];\n        }\n    }\n    for(int\
    \ i=0;i<n;++i){if(p[rank[i]]!=-1)return std::nullopt;p[rank[i]]=i;}\n    return\
    \ p;\n}\nenum class UnlockSortGameOutcome {ascending,descending,draw};\ninline\
    \ UnlockSortGameOutcome ascending_descending_unlock_game(const std::vector<int>&\
    \ p){\n    detail::permutation(p);int n=int(p.size()),x=0,y=0,c=0;\n    for(int\
    \ i=0;i<n;++i){bool a=p[i]!=i,b=p[i]!=n-1-i;if(a&&b)++c;else if(a)++x;else if(b)++y;}\n\
    \    if(x+c==0)return UnlockSortGameOutcome::ascending;\n    if(y+c==0)return\
    \ UnlockSortGameOutcome::descending;\n    if(x+c<=y)return UnlockSortGameOutcome::ascending;\n\
    \    if(y+c<x)return UnlockSortGameOutcome::descending;\n    return UnlockSortGameOutcome::draw;\n\
    }\n// i<j: odd sum copies left to right; even sum copies right to left.\ninline\
    \ std::vector<Swap> parity_pair_copy_sort_plan(std::vector<int> a){\n    int n=detail::size(a.size());if(n<2||std::is_sorted(a.begin(),a.end()))return\
    \ {};\n    std::vector<Swap> out;auto apply=[&](int i,int j){if((a[i]&1)!=(a[j]&1))a[j]=a[i];else\
    \ a[i]=a[j];out.emplace_back(i,j);};\n    apply(0,n-1);\n    for(int i=1;i+1<n;++i)if(a[i]!=a[0]){if((a[i]&1)==(a[0]&1))apply(i,n-1);else\
    \ apply(0,i);}\n    return out;\n}\ninline std::vector<int> permutation_with_few_coprime_triples(int\
    \ n){\n    if(n<1||n>200000)throw std::invalid_argument(\"coprime triple construction\
    \ size\");\n    std::vector<int> spf(n+1),evens,single{1},out;std::vector<std::vector<int>>\
    \ groups(n+1);\n    for(int i=2;i<=n;++i)if(!spf[i])for(int j=i;j<=n;j+=i)if(!spf[j])spf[j]=i;\n\
    \    for(int i=2;i<=n;++i)if(!(i&1))evens.push_back(i);else groups[spf[i]].push_back(i);\n\
    \    for(int i=3;i<=n;i+=2)if(groups[i].size()==1)single.push_back(groups[i][0]);\n\
    \    std::size_t j=0;for(int x:single){out.push_back(x);for(int t=0;t<2&&j<evens.size();++t)out.push_back(evens[j++]);}\n\
    \    out.insert(out.end(),evens.begin()+std::ptrdiff_t(j),evens.end());\n    for(auto&\
    \ g:groups)if(g.size()>=2)out.insert(out.end(),g.begin(),g.end());\n    for(int&\
    \ x:out)--x;\n    return out;\n}\ninline std::optional<std::vector<int>> lex_max_stack_sortable_completion(int\
    \ n,const std::vector<int>& prefix){\n    if(n<0||n>100000000||prefix.size()>std::size_t(n))throw\
    \ std::invalid_argument(\"stack completion size\");\n    std::set<int> free;for(int\
    \ i=0;i<n;++i)free.insert(free.end(),i);\n    std::vector<int> p=prefix,stack;int\
    \ need=0;\n    auto push=[&](int x){if(!stack.empty()&&stack.back()<x)return false;stack.push_back(x);while(!stack.empty()&&stack.back()==need){stack.pop_back();++need;}return\
    \ true;};\n    for(int x:prefix){if(!free.erase(x)||!push(x))return std::nullopt;}\n\
    \    while(!free.empty()){\n        auto it=stack.empty()?free.end():free.lower_bound(stack.back());\n\
    \        if(it==free.begin())return std::nullopt;\n        int x=*--it;free.erase(it);p.push_back(x);if(!push(x))return\
    \ std::nullopt;\n    }\n    if(need!=n)return std::nullopt;\n    return p;\n}\n\
    inline std::optional<std::vector<int>> permutation_cycles_of_two_lengths(int n,int\
    \ a,int b){\n    if(n<0||n>100000000||a<=0||b<=0)throw std::invalid_argument(\"\
    cycle lengths\");\n    int ca=-1,cb=0;for(int i=0;i<=n/a;++i)if((n-i*a)%b==0){ca=i;cb=(n-i*a)/b;break;}\n\
    \    if(ca<0)return std::nullopt;\n    std::vector<int> p(n);int k=0;\n    for(auto\
    \ [cnt,len]:{std::pair(ca,a),std::pair(cb,b)})while(cnt--){\n        for(int j=0;j<len;++j)p[k+j]=k+(j+1)%len;\n\
    \        k+=len;\n    }\n    return p;\n}\nstruct AlternatingAndOrPlan {int value{};std::vector<int>\
    \ permutation;}; // values 1..N\ninline AlternatingAndOrPlan maximize_alternating_and_or_fold(int\
    \ n){\n    if(n<1||n>100000000)throw std::invalid_argument(\"AND/OR permutation\
    \ size\");\n    auto eval=[](const std::vector<int>& p){int x=0;for(int i=0;i<int(p.size());++i){if(i&1)x|=p[i];else\
    \ x&=p[i];}return x;};\n    std::vector<int> p(n);std::iota(p.begin(),p.end(),1);std::vector<int>\
    \ tail;\n    if(n<=4){AlternatingAndOrPlan best;do{int x=eval(p);if(best.permutation.empty()||x>best.value)best={x,p};}while(std::next_permutation(p.begin(),p.end()));return\
    \ best;}\n    int hi=int(std::bit_floor(unsigned(n)));\n    if(n&1)tail={3,1,n-1,n};\n\
    \    else if(n==hi)tail={3,1,n-2,n-1,n};\n    else tail={hi+1,hi,hi-1};\n    p.clear();for(int\
    \ i=1;i<=n;++i)if(std::find(tail.begin(),tail.end(),i)==tail.end())p.push_back(i);\n\
    \    p.insert(p.end(),tail.begin(),tail.end());return {eval(p),p};\n}\n// result[len-1]\
    \ = # windows of length len, with ratio^offset-scaled values strictly increasing.\n\
    inline std::vector<std::uint64_t> geometric_increasing_window_counts(const std::vector<int>&\
    \ a,int ratio=2){\n    int n=detail::size(a.size());if(ratio<=0)throw std::invalid_argument(\"\
    positive geometric ratio\");\n    std::vector<std::uint64_t> freq(n+1),out(n);int\
    \ len=0;\n    for(int i=0;i<n;++i){if(i&&std::int64_t(a[i-1])>=std::int64_t(a[i])*ratio){++freq[len];len=0;}++len;}\n\
    \    if(len)++freq[len];\n    std::uint64_t segments=0,sum=0;for(int k=n;k>0;--k){segments+=freq[k];sum+=segments;out[k-1]=sum;}\n\
    \    return out;\n}\n// All xor steps belong to input set; maximum full power-of-two\
    \ value domain.\ninline std::vector<unsigned> longest_allowed_xor_gray_permutation(const\
    \ std::vector<unsigned>& allowed,int max_bits=20){\n    if(max_bits<0||max_bits>24)throw\
    \ std::invalid_argument(\"XOR output bit cap\");\n    std::vector<std::vector<unsigned>>\
    \ bucket(33);for(unsigned x:allowed)if(x)bucket[std::bit_width(x)].push_back(x);\n\
    \    std::array<unsigned,32> basis{};std::vector<unsigned> orig,best;\n    for(int\
    \ k=1;k<=32;++k){\n        for(unsigned v:bucket[k]){unsigned x=v;\n         \
    \   while(x){int bit=int(std::bit_width(x))-1;if(!basis[bit]){basis[bit]=x;orig.push_back(v);break;}x^=basis[bit];}\n\
    \        }\n        if(int(orig.size())==k){if(k>max_bits)throw std::length_error(\"\
    XOR permutation output cap\");best=orig;}\n    }\n    std::vector<unsigned> p(std::size_t(1)<<best.size());for(unsigned\
    \ i=1;i<p.size();++i)p[i]=p[i-1]^best[std::countr_zero(i)];\n    return p;\n}\n\
    // Sort both strict sides of a chosen pivot, leaving pivot itself fixed.\ninline\
    \ std::vector<int> minimum_excluded_pivot_sort_plan(const std::vector<int>& p){\n\
    \    detail::permutation(p);int n=int(p.size());if(std::is_sorted(p.begin(),p.end()))return\
    \ {};\n    if(n<3)throw std::invalid_argument(\"excluded-pivot sort requires N>=3\"\
    );\n    int mx=-1;for(int i=0;i<n;++i){if(p[i]==i&&mx==i-1)return {i};mx=std::max(mx,p[i]);}\n\
    \    if(p[0]!=n-1)return {0,n-1};\n    if(p[n-1]!=0)return {n-1,0};\n    return\
    \ {0,n-1,0};\n}\n\n// L x R -> R x L in both arrays on every single turn.\ninline\
    \ std::optional<std::vector<Swap>> synchronous_pivot_block_swap_sort(\n      \
    \  const std::vector<int>& a,const std::vector<int>& b){\n    detail::permutation(a);detail::permutation(b);\n\
    \    if(a.empty()||b.empty())throw std::invalid_argument(\"nonempty pivot sequences\"\
    );\n    auto sort_one=[](const auto& p){\n        int n=int(p.size());std::vector<int>\
    \ ring{n},pos(n+1),plan;ring.insert(ring.end(),p.begin(),p.end());\n        for(int\
    \ j=0;j<=n;++j)pos[ring[j]]=j;\n        auto swap_sentinel=[&](int j){\n     \
    \       int i=pos[n];plan.push_back((j-i+n+1)%(n+1)-1);\n            std::swap(ring[i],ring[j]);pos[ring[i]]=i;pos[n]=j;\n\
    \        };\n        for(int s=1;s<=n;++s)if(ring[s]!=s-1){\n            swap_sentinel(s);\n\
    \            while(pos[n]!=0)swap_sentinel(pos[pos[n]-1]);\n        }\n      \
    \  return plan;\n    };\n    int n=int(a.size()),m=int(b.size());auto x=sort_one(a),y=sort_one(b);\n\
    \    if(x.size()%2!=y.size()%2){\n        if(n%2)x.insert(x.end(),n,0);\n    \
    \    else if(m%2)y.insert(y.end(),m,0);\n        else return std::nullopt;\n \
    \   }\n    while(x.size()<y.size()){x.push_back(0);x.push_back(n-1);}\n    while(y.size()<x.size()){y.push_back(0);y.push_back(m-1);}\n\
    \    std::vector<Swap> out;out.reserve(x.size());for(std::size_t j=0;j<x.size();++j)out.emplace_back(x[j],y[j]);\n\
    \    return out;\n}\n}\n"
  dependsOn:
  - daily/algorithm/detail/PermutationInput.hpp
  isVerificationFile: false
  path: daily/algorithm/PermutationConstructsAndGames.hpp
  requiredBy:
  - tests/sequence_perm2_10.cpp
  - tests/sequence_perm2_10_samples.cpp
  timestamp: '2026-12-27 18:30:17+09:00'
  verificationStatus: LIBRARY_NO_TESTS
  verifiedWith: []
documentation_of: daily/algorithm/PermutationConstructsAndGames.hpp
layout: document
title: "\u30D4\u30DC\u30C3\u30C8\u4EA4\u63DB\u30FB\u6761\u4EF6\u4ED8\u304D\u69CB\u6210\
  \u30FB\u5BFE\u6226\u30B2\u30FC\u30E0"
---

名前空間 `eez::daily::arrangement`。添字・置換の値は $0$ 始まり（$0,\ldots,N-1$）。公式問題が1始まりなら値・添字を変換する。区間は半開区間。固定の操作条件ごとに別のAPIを提供する。欲しい問題を以下から選ぶ。

~~~cpp
#include "daily/algorithm/PermutationConstructsAndGames.hpp"
#include <cassert>
using namespace eez::daily::arrangement;
int main() {
    assert(permutation_from_complete_pair_order({ {0,1},{1,0} })==std::vector<int>({0,1}));
    assert(lex_max_stack_sortable_completion(5,{2,1,0})==std::vector<int>({2,1,0,4,3}));
    assert(maximize_alternating_and_or_fold(8).value==15);
    assert(minimum_excluded_pivot_sort_plan({1,0,2,4,3}).size()==1);
}
~~~

<a id="synchronous-pivot-block-swap-sort-two-permutations"></a>

## L x R→R x L を同時適用して二順列を恒等置換にする手順

長さN,Mの置換 P,Q に対し、各列で独立にピボットxを選び L x R を R x L に変え、両列を必ず同時に操作する。両方を恒等置換にする手順を求める。

`synchronous_pivot_block_swap_sort(a,b)`：各手の2ピボット添字または nullopt（不可能）。最少手数は要求しない。

列の前に番兵を置いた円環を考えると、ピボット操作は番兵と選択値の交換後に番兵の次から読むことに等しい。番兵と任意値の交換で、未確定位置のサイクルを1つずつ処理すれば線形手数で各列を整列できる。逆操作を足して2手ずつ延長可能。奇数長の列なら左単位回転を長さ回行うことで奇数手延長も可。偶数長では1手が奇置換なので、両方偶数長かつ元置換の符号が異なる場合のみ不可。時間・空間 $O(N+M)$。[CF1882 E1](https://codeforces.com/problemset/problem/1882/E1)。

<a id="permutation-from-complete-pair-order-matrix"></a>

## 値対の出現順を符号化した行列から置換

相異値0,…,N−1の全ペアについて、小さい方が置換中で先に現れるかを対称0/1行列で指定する。整合する置換を構成する。

`permutation_from_complete_pair_order(edge)`：具体的な置換または nullopt。行列は対称、対角0。

各値について先行する他値の数を全ペア比較から集計する。その個数が置換内位置であり、一意の0,…,N−1になれば全比較が整合する。完全有向比較グラフの入次数が相異なる場合は入次数0の頂点が全てに先行し、除去して帰納的に全順序となる。時間 $O(N^2)$、追加空間 $O(N)$。[CF2056 B](https://codeforces.com/problemset/problem/2056/B)。

<a id="ascending-versus-descending-unlock-permutation-game"></a>

## 位置固定解除ゲームの昇順対降順の勝敗

置換 P の全位置を最初に固定する。各手で1位置の固定を解除、解除済み位置だけ自由に再配置、または手をパスできる。先手は昇順、後手は降順を完成させれば勝ち。最適プレイの勝敗・引分を求める。

`ascending_descending_unlock_game(p)`：ascending, descending, draw のいずれか。初期が既に目標ならその側が勝ち。

昇順だけで誤位置の数をa、降順だけをb、両方をcとする。先手はa+c≤bなら必要解除を全て自分で済ませ、後手が専用b位置を解除・再配置する前に勝つ。後手はb+c<aなら対称に勝つ。それ以外の各手番は自分専用位置の解除だけを先に進めることで、相手が共通cまで解除して勝とうとすると自分も先に完成できる。よって両者勝利を防げ、引分。時間 $O(N)$、空間 $O(N)$（置換検査込み）。[CF1772 E](https://codeforces.com/problemset/problem/1772/E)。

<a id="parity-pair-copy-sort-plan"></a>

## 和の偶奇で片方の値をコピーする整列手順

整数列 A に対して i<j を選び、和が奇数なら右項を左項の値に、偶数なら左項を右項の値に代入する。高々N手で非減少になる操作列を求める。

`parity_pair_copy_sort_plan(a)`：具体的な(i,j)列（最少手数は要求しない）。

両端を1手で等値にする。その間の任意値xが端値と同じ偶奇なら右端との偶数和操作、異なるなら左端との奇数和操作で、端値を変えずxを等値化できる。全要素が同じになり整列。操作数高々N−1。時間・空間 $O(N)$。[CF1733 C](https://codeforces.com/problemset/problem/1733/C)。

<a id="permutation-with-few-pairwise-coprime-triples"></a>

## 相互素な連続3項が高々6個の置換

長さNの置換で、連続3値のすべての2値が互いに素となる区間を高々6個にする配置を求める。

`permutation_with_few_coprime_triples(n)`：置換（API値に1を足して条件を確認）。1≤N≤200000。

偶数は共通因子2、奇数は最小素因子ごとにまとめる。2個以上の群はそのまま連結でき、各群内および2群境界の長さ3窓には同群の2値が含まれる。孤立素数と1は偶数2個ずつの間に1個ずつ入れる。孤立群数は1+√Nより大きい素数の個数以下。N≥3000なら210と互いに素な剰余類48個による上界 $48N/210+53$ が偶数ペア数以下、N<3000の有限範囲は篩で孤立数が偶数ペア数+3以下と検査できる。余る高々3個を隣接させても境界の悪い窓は高々6個。時間 $O(N\log\log N)$、空間 $O(N)$。[CF2171 E](https://codeforces.com/problemset/problem/2171/E)。

<a id="lex-max-stack-sortable-prefix-completion"></a>

## 固定接頭辞から辞書最大のスタック整列可能置換

長さNの置換の接頭辞が完全指定されている。入力先頭をスタックに積む、最上段を出力する操作で昇順出力可能な置換へ、接尾辞を辞書順最大に補完する。

`lex_max_stack_sortable_completion(n,prefix)`：具体的な置換または nullopt。

出力可能な最小値は毎回すぐ取り出してよい。残るスタックは下から厳密降順でなければならず、その上に置ける次値は最上段より小さい未使用値に限られる。従ってその最大値を選ぶ。空スタックなら全未使用値中最大。各段階で未使用の最小値は必要なら最上段未満に存在するので、この降順不変条件を維持して最後まで補完できる。順序付き集合で実装。時間 $O(N\log N)$、空間 $O(N)$。[CF911 E](https://codeforces.com/problemset/problem/911/E)。

<a id="construct-permutation-with-two-allowed-cycle-lengths"></a>

## 各サイクル長が指定2種類の置換を構成

N と正整数A,B に対し、全ての置換サイクル長がAまたはBとなる置換を求める。

`permutation_cycles_of_two_lengths(n,a,b)`：置換または nullopt。

存在条件は非負整数x,yが $Ax+By=N$ を満たすこと。xを0,…,N/Aで列挙し、残りがBで割り切れる場合に対応する長さの連続ブロックごとに単位循環を作る。時間 $O(N)$、出力空間 $O(N)$。[CF932 C](https://codeforces.com/problemset/problem/932/C)。

<a id="maximize-alternating-and-or-permutation-fold"></a>

## AND/OR交互畳み込み最大置換

1,…,N の置換を順に読み、初期値0へ奇数番手はビットAND、偶数番手はビットORする。最終値を最大化する置換を求める。

`maximize_alternating_and_or_fold(n)`：最大値と達成置換（値1始まり）。

Nが奇数なら最後はANDなので上限N、末尾3,1,N−1,Nでその値を達成する。Nが偶数なら $H=2^{\lfloor\log_2 N\rfloor}$ として上限2H−1。N>Hなら末尾H+1,H,H−1、N=Hなら末尾3,1,N−2,N−1,Nで達成。残る値は任意順で先頭に置ける。N≤4のみ全探索。時間・空間 $O(N)$。[CF2035 C](https://codeforces.com/problemset/problem/2035/C)。

<a id="geometric-scaling-increasing-window-count-profile"></a>

## 等比スケールで増加する全窓幅別個数

整数列Aの各幅kの窓について、窓内相対位置jの値に正整数Rのj乗を掛けた列が狭義増加になる窓の数を求める。

`geometric_increasing_window_counts(a,ratio)`：各幅1,…,Nの個数。R既定2。

隣接比較は共通正因子を消せて $A_i<R A_{i+1}$ と同値。この条件を満たす極大連続ブロックの長さLを数える。幅kには max(L−k+1,0) 個寄与するため、長さヒストグラムの接尾辞和を2回計算する。累乗の巨大値は生成不要。時間・空間 $O(N)$。[CF1692 G](https://codeforces.com/problemset/problem/1692/G)。

<a id="construct-longest-xor-step-gray-permutation"></a>

## 許可XOR差で全2冪連続値を巡る最大置換

非負整数集合 S に対し、隣接値XORが必ずSに属する0,…,2^B−1の置換で最大のBと配置を求める。

`longest_allowed_xor_gray_permutation(allowed,max_bits)`：最大域の配置。出力ビット上限は既定20、最大24（必要域が上限超なら例外）。

Bビット領域内の移動に使えるのはSの2^B未満の値だけ。全域へ行ける必要条件はそれらのGF(2)基底階数がB。逆に独立な元許可値B個を通常の反射Grayコードの各ビットへ割り当ててXOR合成すれば、隣接差は1基底値で全域が一度ずつ現れる。ビット長ごとに基底へ追加し、階数が長さと一致する最大Bの基底を選ぶ。時間 $O(WN+2^B)$、空間 $O(N+2^B)$（W≤32）。[CF1163 E](https://codeforces.com/problemset/problem/1163/E)。

<a id="minimum-sort-around-excluded-pivot"></a>

## 指定1点以外の左右を同時sortする最少手

N≥3 の置換 P に対し、ピボットkを選んでその位置を除く左側・右側をそれぞれ昇順整列する。全体を整列する最少回数を求める。

`minimum_excluded_pivot_sort_plan(p)`：選ぶピボットの列（長さが最少回数）。

恒等なら0手。1手で可能なのはP[k]=kかつ左最大がk−1の場合。そうでなければ先頭値が最大でないなら先頭→末尾を軸、末尾値が最小でないなら末尾→先頭を軸とする2手で可。両端が逆極値なら、1手目のどの軸でも2手目の正位置かつ左右分離条件を達成できない。先頭→末尾→先頭の3手で整列できる。時間・空間 $O(N)$（置換検査込み）。[ARC181 A](https://atcoder.jp/contests/arc181/tasks/arc181_a)。
