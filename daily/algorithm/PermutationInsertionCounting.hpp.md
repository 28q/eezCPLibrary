---
data:
  _extendedDependsOn:
  - icon: ':warning:'
    path: daily/algorithm/InversionCount.hpp
    title: "\u8EE2\u5012\u6570\u3068\u5404\u4F4D\u7F6E\u306E\u5BC4\u4E0E"
  - icon: ':warning:'
    path: daily/algorithm/PermutationArrangementCounting.hpp
    title: "\u4EFB\u610F\u4EA4\u63DB\u30FB\u96A3\u63A5\u4EA4\u63DB\u30FB\u4F4D\u7F6E\
      \u5909\u4F4D\u5236\u7D04\u306E\u9806\u5217\u6570"
  - icon: ':warning:'
    path: daily/algorithm/PermutationOrderExpectation.hpp
    title: "\u7B26\u53F7\u4ED8\u304D\u8EE2\u5012\u6700\u5C0F\u30FB\u64CD\u4F5C\u9806\
      \u671F\u5F85\u5024\u30FB\u5C55\u958B\u5217\u96C6\u8A08"
  - icon: ':warning:'
    path: daily/algorithm/detail/PermutationInput.hpp
    title: daily/algorithm/detail/PermutationInput.hpp
  - icon: ':heavy_check_mark:'
    path: daily/data-structure/FenwickTree.hpp
    title: "Fenwick \u6728\uFF081 \u70B9\u30FB\u533A\u9593\u52A0\u7B97\u3068\u533A\
      \u9593\u548C\uFF09"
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
    - https://28q.github.io/eezCPLibrary/daily/algorithm/PermutationInsertionCounting.hpp.html
    - https://github.com/28q/eezCPLibrary/blob/main/daily/algorithm/PermutationInsertionCounting.hpp
  bundledCode: "Traceback (most recent call last):\n  File \"/home/runner/.local/lib/python3.14/site-packages/onlinejudge_verify/documentation/build.py\"\
    , line 71, in _render_source_code_stat\n    bundled_code = language.bundle(stat.path,\
    \ basedir=basedir, options={'include_paths': [basedir]}).decode()\n          \
    \         ~~~~~~~~~~~~~~~^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^\n\
    \  File \"/home/runner/.local/lib/python3.14/site-packages/onlinejudge_verify/languages/cplusplus.py\"\
    , line 187, in bundle\n    bundler.update(path)\n    ~~~~~~~~~~~~~~^^^^^^\n  File\
    \ \"/home/runner/.local/lib/python3.14/site-packages/onlinejudge_verify/languages/cplusplus_bundle.py\"\
    , line 312, in update\n    raise BundleErrorAt(path, i + 1, \"#pragma once found\
    \ in a non-first line\")\nonlinejudge_verify.languages.cplusplus_bundle.BundleErrorAt:\
    \ daily/algorithm/PermutationInsertionCounting.hpp: line 3: #pragma once found\
    \ in a non-first line\n"
  code: "// https://28q.github.io/eezCPLibrary/daily/algorithm/PermutationInsertionCounting.hpp.html\n\
    // https://github.com/28q/eezCPLibrary/blob/main/daily/algorithm/PermutationInsertionCounting.hpp\n\
    #pragma once\n#include \"PermutationOrderExpectation.hpp\"\n#include <array>\n\
    #include <string>\nnamespace eez::daily::arrangement {\n// Entry n counts arrays\
    \ obtained from [0,1] by inserting the current inversion count.\ninline std::vector<std::uint32_t>\
    \ inversion_count_insertion_profile(int n,std::uint32_t mod=998244353){\n    using\
    \ namespace counting_detail;require_mod(mod);\n    if(n<2||n>10000000)throw std::invalid_argument(\"\
    inversion insertion length\");\n    std::vector<M> out(n+1);M B=0,E=0,T=0;\n \
    \   for(int m=2;m<=n;++m){\n        out[m]=add(add(B,E,mod),M(U(m-1)%mod),mod);\n\
    \        M bonus=M((U(m-2)*U(m+1)/2)%mod);\n        M bn=add(sub(mul(m,add(B,E,mod),mod),T,mod),bonus,mod);\n\
    \        M en=add(E,B,mod),tn=add(T,en,mod);B=bn;E=en;T=tn;\n    }\n    return\
    \ out;\n}\n// After k complete forward bubble sweeps, partial code -1 denotes\
    \ unknown.\ninline std::uint32_t count_bubble_preimages_from_partial_inversion_code(\n\
    \        const std::vector<int>& code,int k,std::uint32_t mod=998244353){\n  \
    \  using namespace counting_detail;require_mod(mod);int n=detail::size(code.size());\n\
    \    if(k<0)throw std::invalid_argument(\"negative sweep count\");\n    k=std::min(k,n);M\
    \ ways=1%mod;\n    for(int j=0;j<n;++j){\n        int x=j<k?-1:code[j-k];\n  \
    \      if(x< -1)return 0;\n        int choices=x==-1?j+1:(x==0?k+1:(x<=j-k?1:0));\n\
    \        ways=mul(ways,choices,mod);\n    }\n    for(int i=n-k;i<n;++i)if(code[i]!=0&&code[i]!=-1)return\
    \ 0;\n    return ways;\n}\n// overlap[i-1] = number of entries <i among first\
    \ i entries; all are specified.\ninline std::uint32_t count_diagonal_prefix_square_overlaps(const\
    \ std::vector<int>& overlap,\n        std::uint32_t mod=998244353){\n    using\
    \ namespace counting_detail;require_mod(mod);int n=detail::size(overlap.size()),last=0,open=0;M\
    \ ans=1%mod;\n    for(int i=1;i<=n;++i){\n        int x=overlap[i-1];if(x<0||x>i)return\
    \ 0;\n        int d=x-last;U w=0;if(d==0)w=1;else if(d==1)w=2*U(open)+1;else if(d==2)w=U(open)*open;else\
    \ return 0;\n        ans=mul(ans,w,mod);last=x;open=i-x;\n    }\n    return open?0:ans;\n\
    }\ninline std::vector<std::uint32_t> simple_interval_free_permutation_counts(int\
    \ n,std::uint32_t mod){\n    using namespace counting_detail;require_mod(mod);if(n<1||n>600)throw\
    \ std::invalid_argument(\"simple permutation cubic limit\");\n    auto f=factorials(n,mod);std::vector<M>\
    \ indecomp(n+1),simple(n+1);\n    std::vector<std::vector<M>> coeff(n+1,std::vector<M>(n+1));coeff[0][0]=1%mod;\n\
    \    for(int i=1;i<=n;++i){\n        indecomp[i]=f[i];for(int j=1;j<i;++j)indecomp[i]=sub(indecomp[i],mul(indecomp[j],f[i-j],mod),mod);\n\
    \        for(int k=1;k<=i;++k)for(int j=1;j+k<=i+1;++j)coeff[i][k]=add(coeff[i][k],mul(f[j],coeff[i-j][k-1],mod),mod);\n\
    \        if(i<=2)simple[i]=f[i];\n        else if(i>=4){\n            M value=sub(add(indecomp[i],indecomp[i],mod),f[i],mod);\n\
    \            for(int k=4;k<i;++k)value=sub(value,mul(simple[k],coeff[i][k],mod),mod);\n\
    \            simple[i]=value;\n        }\n    }\n    return simple;\n}\n// Number\
    \ of distinct rearrangements with each next value at least current-D.\ninline\
    \ std::uint32_t count_bounded_adjacent_drop_rearrangements(std::vector<int> a,int\
    \ d){\n    using namespace counting_detail;constexpr M p=998244353;int n=detail::size(a.size());\n\
    \    if(d<0||n>=int(p)||n>3000000)throw std::invalid_argument(\"bounded-drop count\
    \ input\");\n    std::sort(a.begin(),a.end());expectation_detail::PrimeBinomial\
    \ c(n,p);M ans=1;int hi=n;\n    for(int i=n-1;i>=0;--i){\n        while(hi>i+1&&std::int64_t(a[hi-1])-a[i]>d)--hi;\n\
    \        ans=mul(ans,hi-i,p);\n    }\n    for(int i=0,j;i<n;i=j){for(j=i+1;j<n&&a[j]==a[i];++j){}ans=mul(ans,c.ifac[j-i],p);}\n\
    \    return ans;\n}\n// Random bijection and order between the 1-positions of\
    \ two binary words.\ninline std::uint32_t count_ordered_one_position_swap_matchings(const\
    \ std::string& a,const std::string& b){\n    using namespace counting_detail;constexpr\
    \ M p=998244353;\n    if(a.size()!=b.size()||a.size()>20000)throw std::invalid_argument(\"\
    binary matching lengths\");\n    int c=0,l=0,r=0;for(std::size_t i=0;i<a.size();++i){\n\
    \        if((a[i]!='0'&&a[i]!='1')||(b[i]!='0'&&b[i]!='1'))throw std::invalid_argument(\"\
    binary word\");\n        if(a[i]=='1'&&b[i]=='1')++c;else if(a[i]=='1')++l;else\
    \ if(b[i]=='1')++r;\n    }\n    if(l!=r)return 0;\n    int d=l,k=c+d;expectation_detail::PrimeBinomial\
    \ comb(k,p);\n    if(!d)return mul(comb.fac[k],comb.fac[k],p);\n    std::vector<M>\
    \ s(d+1);s[0]=1;M sum=0;\n    for(int m=1;m<=k;++m){\n        for(int j=std::min(m,d);j>=1;--j)s[j]=add(s[j-1],mul(j,s[j],p),p);\n\
    \        s[0]=0;if(m>=d)sum=add(sum,mul(s[d],comb.ifac[m],p),p);\n    }\n    return\
    \ mul(sum,mul(comb.fac[k],mul(comb.fac[c],mul(comb.fac[d],comb.fac[d],p),p),p),p);\n\
    }\ninline std::uint32_t sum_squared_inversions_over_partial_completions(const\
    \ std::vector<int>& a){\n    using namespace counting_detail;constexpr M p=998244353;int\
    \ n=detail::size(a.size());\n    if(n>5000)throw std::length_error(\"quadratic\
    \ inversion moment limit\");\n    std::vector<char> seen(n);std::vector<int> missing;int\
    \ m=0;M F=0;\n    for(int i=0;i<n;++i){\n        if(a[i]==-1){++m;continue;}\n\
    \        if(a[i]<0||a[i]>=n||seen[a[i]])throw std::invalid_argument(\"partial\
    \ permutation\");\n        seen[a[i]]=1;for(int j=0;j<i;++j)if(a[j]>a[i])F=add(F,1,p);\n\
    \    }\n    for(int x=0;x<n;++x)if(!seen[x])missing.push_back(x);\n    if(!m)return\
    \ mul(F,F,p);\n    expectation_detail::PrimeBinomial comb(m,p);\n    M inv2=(p+1)/2,inv4=mul(inv2,inv2,p),inv72=M(wide_pow(72,p-2,p));\n\
    \    M EJ=mul(U(m)*(m-1),inv4,p),EJ2=add(mul(EJ,EJ,p),mul(mul(U(m)*(m-1),2*m+5,p),inv72,p),p);\n\
    \    std::vector<int> h(m);int fixed=0,j=0;\n    for(int v=0;v<n;++v){if(seen[v])++fixed;else\
    \ h[j++]=fixed;}\n    M T=0,H2=0,rows2=0,cols2=0,JHsum=0;std::vector<M> cols(m);int\
    \ row=0;\n    M base=m>=2?mul(U(m-1)*(m-2),inv4,p):0;\n    for(int x:a){\n   \
    \     if(x!=-1){for(int v=0;v<m;++v)h[v]+=x>missing[v]?1:-1;continue;}\n     \
    \   M rowsum=0;\n        for(int v=0;v<m;++v){\n            M z=M(h[v]);rowsum=add(rowsum,z,p);cols[v]=add(cols[v],z,p);H2=add(H2,mul(z,z,p),p);\n\
    \            if(m>=2){\n                M conditional=add(base,mul(U(row)*(m-1-v)+U(m-1-row)*v,comb.inv[m-1],p),p);\n\
    \                JHsum=add(JHsum,mul(z,conditional,p),p);\n            }\n   \
    \     }\n        T=add(T,rowsum,p);rows2=add(rows2,mul(rowsum,rowsum,p),p);++row;\n\
    \    }\n    for(M z:cols)cols2=add(cols2,mul(z,z,p),p);\n    M EH=mul(T,comb.inv[m],p),EH2=mul(H2,comb.inv[m],p);\n\
    \    if(m>=2){M cross=add(sub(sub(mul(T,T,p),rows2,p),cols2,p),H2,p);\n      \
    \  EH2=add(EH2,mul(cross,mul(comb.inv[m],comb.inv[m-1],p),p),p);}\n    M EJH=mul(JHsum,comb.inv[m],p);\n\
    \    M ans=add(add(mul(F,F,p),EJ2,p),EH2,p);\n    ans=add(ans,mul(2,add(mul(F,add(EJ,EH,p),p),EJH,p),p),p);\n\
    \    return mul(ans,comb.fac[m],p);\n}\n}\n"
  dependsOn:
  - daily/algorithm/PermutationOrderExpectation.hpp
  - daily/algorithm/PermutationArrangementCounting.hpp
  - daily/algorithm/detail/PermutationInput.hpp
  - daily/algorithm/InversionCount.hpp
  - daily/data-structure/FenwickTree.hpp
  isVerificationFile: false
  path: daily/algorithm/PermutationInsertionCounting.hpp
  requiredBy:
  - tests/sequence_perm2_10.cpp
  - tests/sequence_perm2_10_samples.cpp
  timestamp: '2026-12-27 18:30:17+09:00'
  verificationStatus: LIBRARY_NO_TESTS
  verifiedWith: []
documentation_of: daily/algorithm/PermutationInsertionCounting.hpp
layout: document
title: "\u633F\u5165\u64CD\u4F5C\u30FB\u90E8\u5206\u8EE2\u5012\u8868\u30FB\u7F6E\u63DB\
  \u7D71\u8A08\u306E\u6570\u3048\u4E0A\u3052"
---

名前空間 `eez::daily::arrangement`。添字・置換の値は $0$ 始まり（$0,\ldots,N-1$）。公式問題が1始まりなら値・添字を変換する。区間は半開区間。固定の操作条件ごとに別のAPIを提供する。欲しい問題を以下から選ぶ。

~~~cpp
#include "daily/algorithm/PermutationInsertionCounting.hpp"
#include <cassert>
using namespace eez::daily::arrangement;
int main() {
    assert(inversion_count_insertion_profile(7)[7]==682);
    assert(count_diagonal_prefix_square_overlaps({1,2,3})==1);
    assert(count_ordered_one_position_swap_matchings("1010","1100")==3);
    assert(sum_squared_inversions_over_partial_completions({2,-1,1,-1})==29);
}
~~~

<a id="count-sequences-by-inserting-current-inversion-count"></a>

## 現在転倒数を挿入して得る列の個数

初期列[0,1]から、その時点の全転倒数と同じ整数を任意位置へ1個挿入する。長さNまでの各長さの相異結果列数を求める。

`inversion_count_insertion_profile(n,mod)`：長さ別の相異列数 mod（合成数も可）。N≤10^7。

転倒数kは非減少。k=0の列は1個、k=1の列は $0^a10 1^b$（a≥1）で長さmならm−2個。k≥2では最大値より転倒数が大きいB状態と、最大値が転倒数に等しく同値が末尾ランにあるE状態に分け、Eの末尾ラン長の総和をTとする。Bから転倒が増える挿入はm通り、Eからは重複末尾を除いたm−ラン長通り。k=1から増える候補の総数は $(m-2)(m+1)/2$。末尾へ挿入するとEになり、Eのランは1伸び、BからEならラン長1。厳密増加で新最大値を末尾以外に入れた結果では、その新最大値の非末尾出現を消すと前状態が一意に復元される（k=1は既存逆転1を残す前状態で一意）。よって状態数とTの3変数漸化式。時間・出力込み空間 $O(N)$。[CF2039 E](https://codeforces.com/problemset/problem/2039/E)。

<a id="count-bubble-sweep-preimages-from-partial-inversion-code"></a>

## バブル掃引後の部分転倒表から元置換数

未知初期置換を左から右への全隣接逆転交換でK回掃引する。結果の位置iより前に大きい値がある個数を一部指定（−1未指定）し、元置換の個数を求める。

`count_bubble_preimages_from_partial_inversion_code(code,k,mod)`：個数 mod。K≥0。

先行大値を1つ以上持つ値は各掃引で1つ左へ移動し、先行大値数が1減る（そうでない値は右へ移動し得る）。K回後の位置iの非零コードは元位置i+KのコードからK引いたもの。元コードの各桁は独立に0,…,jを選べ、指定0なら元コード≤K、正なら元コードを一意に指定する。末尾K桁は必ず0。各桁の選択数を掛ける。時間 $O(N)$、追加空間 $O(1)$。[CF1677 D](https://codeforces.com/problemset/problem/1677/D)。

<a id="count-permutations-by-diagonal-prefix-square-overlap"></a>

## 置換行列の各先頭正方形内の1数指定で置換数

各i=1,…,Nについて、先頭i項のうち値がi未満（値0始まり）の個数 A[i−1] が完全に指定される。満たす置換を数える。

`count_diagonal_prefix_square_overlaps(overlap,mod)`：個数 mod。

先頭i−1行列に片側だけ接続済みの行と列はそれぞれ $u=i-1-A_{i-1}$ 個。次の行列を追加したとき正方形内の新しい1数dは0,1,2のどれか。d=0なら両方を未確定にして1通り、d=1なら同士を結ぶ1通りか既存片側と結ぶ2u通り、d=2ならそれぞれ既存片側と結ぶ $u^2$ 通り。最後の未確定がない条件と全遷移積を計算する。時間 $O(N)$、空間 $O(1)$。[CF1909 F1](https://codeforces.com/problemset/problem/1909/F1)。

<a id="count-simple-interval-free-permutations"></a>

## 非自明な連続値域区間をもたない置換数

長さn=1,…,Nの置換で、長さ2以上n未満の区間の値集合が連続整数になるものを1つも含まない置換を数える。

`simple_interval_free_permutation_counts(n,mod)`：各nの個数 mod（合成数可）。N≤600。

置換の代入分解定理により、長さ≥2の置換は直和分解可能、斜和分解可能、または長さ≥4の単純置換の膨張のいずれかに一意に分類される。全数n!から直和分解可能な数（直和既約の漸化式で計算）の2倍を除き、既知の短い単純置換の膨張数を引く。膨張数は正サイズの任意置換を各スロットに配置した母関数の係数。係数をDPで全て計算する。時間 $O(N^3)$、空間 $O(N^2)$。[CF1089 I](https://codeforces.com/problemset/problem/1089/I)。

<a id="count-rearrangements-with-bounded-adjacent-drop"></a>

## 隣接下降差D以下の相異再配置数

整数多重列 A と非負整数Dに対し、再配置Bの全隣接対が $B_{i+1}\ge B_i-D$ を満たす相異列数を求める。

`count_bounded_adjacent_drop_rearrangements(a,d)`：個数 mod 998244353。N≤3,000,000。

一旦すべての出現を区別して数える。大きい値から挿入し、現在最小のxを入れる位置は先頭または前値がx+D以下の箇所。xを削除してもその前後の差条件は壊れないため、これらは必要十分な挿入位置。ソート済み列で閾値の右端が単調なことを利用し、全選択数の積から各同値頻度の階乗を割る。時間 $O(N\log N)$、空間 $O(N)$。[ABC431 F](https://atcoder.jp/contests/abc431/tasks/abc431_f)。

<a id="sum-squared-inversions-over-partial-permutation-completions"></a>

## 部分置換全補完で転倒数二乗和

一部の位置に置換値が指定された列 A（−1 未指定）から全置換を補完する。各補完の転倒数の二乗を合計する。

`sum_squared_inversions_over_partial_completions(a)`：総和 mod 998244353。N≤5000。

固定同士の転倒数F、未指定同士の転倒数J、混合転倒数Hに分ける。M個の未指定値の一様順列に対し $E[J]=M(M-1)/4$、分散 $M(M-1)(2M+5)/72$。未指定位置iへ値vを割り当てた混合寄与h(i,v)の全和・二乗和・行列別和で $E[H^2]$ を計算し、同じ行・列の同時割当がない項を包除する。i,vを固定したときのJの条件付き期待値も、残るM−1値内の転倒とiに関わる転倒で閉形式になるので $E[JH]$ を総和できる。全てを合成してM!を掛ける。時間 $O(N^2)$、空間 $O(N)$。[ABC330 G](https://atcoder.jp/contests/abc330/tasks/abc330_g)。

<a id="count-ordered-one-position-swap-matchings-for-binary-target"></a>

## 二値列の1の出現位置で順に交換して列を一致させる順序対数

二値語A,Bの1位置の個数Kが等しい。各々の1位置列を独立に任意順へ並べ、同じ順位の2位置をAで順次交換する。AがBになる順序対の個数を求める。

`count_ordered_one_position_swap_matchings(a,b)`：個数 mod 998244353。長さ≤20000。1個数不一致なら0。

1位置間の全単射は、Aのみの1からBのみの1へ繋がるd本の有向道と、共通1位置c個の一部で出来る有向巡回に分解される。各道の交換は終点から逆順に行う必要十分条件があり、長さrなら全順序の寄与は1/r!。道中の共通位置の選択と余りの巡回置換を数えると、共通位置の配分ごとに c!d! 通り。生成関数 $((e^x-1)/x)^d$ の0,…,c次係数和が順序制約の重みとなる。第2種Stirling数 $S(s,d)$ により最終答えは $K!c!(d!)^2\sum_{s=d}^{K} S(s,d)/s!$。時間 $O(N+Kd)$、空間 $O(K)$。[AGC019 E](https://atcoder.jp/contests/agc019/tasks/agc019_e)。
