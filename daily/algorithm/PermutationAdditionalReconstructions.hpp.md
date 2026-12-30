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
    path: daily/algorithm/PermutationRestrictedMovePlans.hpp
    title: "\u5236\u7D04\u4ED8\u304D\u4EA4\u63DB\u30FB\u533A\u9593\u30BD\u30FC\u30C8\
      \u30FB\u56DE\u8EE2\u306B\u3088\u308B\u9806\u5217\u5909\u63DB"
  - icon: ':warning:'
    path: daily/algorithm/detail/PermutationInput.hpp
    title: daily/algorithm/detail/PermutationInput.hpp
  - icon: ':heavy_check_mark:'
    path: daily/data-structure/FenwickTree.hpp
    title: "Fenwick \u6728\uFF081 \u70B9\u30FB\u533A\u9593\u52A0\u7B97\u3068\u533A\
      \u9593\u548C\uFF09"
  _extendedRequiredBy:
  - icon: ':warning:'
    path: tests/sequence_perm2_08.cpp
    title: tests/sequence_perm2_08.cpp
  - icon: ':warning:'
    path: tests/sequence_perm2_08_samples.cpp
    title: tests/sequence_perm2_08_samples.cpp
  _extendedVerifiedWith: []
  _isVerificationFailed: false
  _pathExtension: hpp
  _verificationStatusIcon: ':warning:'
  attributes:
    links:
    - https://28q.github.io/eezCPLibrary/daily/algorithm/PermutationAdditionalReconstructions.hpp.html
    - https://github.com/28q/eezCPLibrary/blob/main/daily/algorithm/PermutationAdditionalReconstructions.hpp
  bundledCode: "Traceback (most recent call last):\n  File \"/home/runner/.local/lib/python3.14/site-packages/onlinejudge_verify/documentation/build.py\"\
    , line 71, in _render_source_code_stat\n    bundled_code = language.bundle(stat.path,\
    \ basedir=basedir, options={'include_paths': [basedir]}).decode()\n          \
    \         ~~~~~~~~~~~~~~~^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^\n\
    \  File \"/home/runner/.local/lib/python3.14/site-packages/onlinejudge_verify/languages/cplusplus.py\"\
    , line 187, in bundle\n    bundler.update(path)\n    ~~~~~~~~~~~~~~^^^^^^\n  File\
    \ \"/home/runner/.local/lib/python3.14/site-packages/onlinejudge_verify/languages/cplusplus_bundle.py\"\
    , line 312, in update\n    raise BundleErrorAt(path, i + 1, \"#pragma once found\
    \ in a non-first line\")\nonlinejudge_verify.languages.cplusplus_bundle.BundleErrorAt:\
    \ daily/algorithm/PermutationAdditionalReconstructions.hpp: line 3: #pragma once\
    \ found in a non-first line\n"
  code: "// https://28q.github.io/eezCPLibrary/daily/algorithm/PermutationAdditionalReconstructions.hpp.html\n\
    // https://github.com/28q/eezCPLibrary/blob/main/daily/algorithm/PermutationAdditionalReconstructions.hpp\n\
    #pragma once\n#include \"PermutationArrangementCounting.hpp\"\n#include \"PermutationRestrictedMovePlans.hpp\"\
    \n#include <map>\n#include <set>\n\nnamespace eez::daily::arrangement {\n// Restore\
    \ a permutation of 0..2M-1 from extrema of disjoint adjacent pairs.\n// minimum=true\
    \ for prescribed minima, false for prescribed maxima.\ninline std::optional<std::vector<int>>\
    \ least_permutation_from_disjoint_pair_extrema(const std::vector<int>& b,bool\
    \ minimum){\n    int m=detail::size(b.size());if(m>50000000)throw std::length_error(\"\
    pair extrema length\");int n=2*m;\n    std::vector<unsigned char> used(n);for(int\
    \ x:b){if(x<0||x>=n||used[x])return std::nullopt;used[x]=1;}\n    std::set<int>\
    \ free;for(int i=0;i<n;++i)if(!used[i])free.insert(i);\n    std::vector<int> p(n);\n\
    \    for(int t=0;t<m;++t){int i=minimum?t:m-1-t,x=b[i];if(minimum){auto it=free.upper_bound(x);if(it==free.end())return\
    \ std::nullopt;p[2*i]=x;p[2*i+1]=*it;free.erase(it);}\n        else {auto it=free.lower_bound(x);if(it==free.begin())return\
    \ std::nullopt;--it;p[2*i]=*it;p[2*i+1]=x;free.erase(it);}}\n    return p;\n}\n\
    \n// All adjacent absolute differences in [2,4].\ninline std::optional<std::vector<int>>\
    \ permutation_with_neighbor_gaps_two_to_four(int n){\n    if(n<=0||n>100000000)throw\
    \ std::invalid_argument(\"neighbor gap length\");\n    if(n==1)return std::vector<int>{0};\n\
    \    if(n<4)return std::nullopt;\n    if(n==4)return std::vector<int>{1,3,0,2};\n\
    \    std::vector<int> p;for(int i=n-(n&1);i>=2;i-=2)p.push_back(i-1);\n    p.insert(p.end(),{4,0,2});for(int\
    \ i=7;i<=n;i+=2)p.push_back(i-1);return p;\n}\n\n// All split positions giving\
    \ a nonempty 0..L-1 and a nonempty 0..R-1 permutation.\ninline std::vector<int>\
    \ split_into_two_standard_permutations(const std::vector<int>& a){\n    int n=detail::size(a.size());std::vector<unsigned\
    \ char> good(n+1),used(n);int maximum=-1;\n    for(int i=0;i<n;++i){int x=a[i];if(x<0||x>=n||used[x])break;used[x]=1;maximum=std::max(maximum,x);good[i+1]=maximum==i;}\n\
    \    std::fill(used.begin(),used.end(),0);maximum=-1;std::vector<int> out;\n \
    \   for(int i=n-1;i>=1;--i){int x=a[i];if(x<0||x>=n||used[x])break;used[x]=1;maximum=std::max(maximum,x);if(good[i]&&maximum==n-i-1)out.push_back(i);}\n\
    \    std::reverse(out.begin(),out.end());return out;\n}\n\nstruct OppositeThresholdPointerResult{int\
    \ threshold;std::vector<int> permutation;};\n// Labels 1..N. For each x, parent[x-1]\
    \ is the last preceding label on\n// the opposite side of x<=threshold. Sentinel\
    \ 0 means no earlier low;\n// sentinel N+1 means no earlier high.\ninline std::optional<OppositeThresholdPointerResult>\
    \ permutation_from_last_opposite_pointers(const std::vector<int>& parent){\n \
    \   int n=detail::size(parent.size()),lo=0,hi=n;std::vector<std::vector<int>>\
    \ children(n+2);\n    for(int x=1;x<=n;++x){int y=parent[x-1];if(y<0||y>n+1||x==y)return\
    \ std::nullopt;lo=std::max(lo,std::min(x,y));hi=std::min(hi,std::max(x,y)-1);children[y].push_back(x);}\n\
    \    if(lo>hi||(!children[0].empty()&&!children[n+1].empty()))return std::nullopt;\n\
    \    OppositeThresholdPointerResult out{lo,{}};int v=children[0].empty()?n+1:0;\n\
    \    for(int steps=0;steps<=n&&!children[v].empty();++steps){\n        int tail=-1;\n\
    \        for(int x:children[v])if(!children[x].empty()){if(tail>=0)return std::nullopt;tail=x;}else\
    \ out.permutation.push_back(x);\n        if(tail<0)break;\n        out.permutation.push_back(tail);v=tail;\n\
    \        if(out.permutation.size()>unsigned(n))return std::nullopt;\n    }\n \
    \   if(int(out.permutation.size())!=n)return std::nullopt;\n    int last_low=0,last_high=n+1;for(int\
    \ x:out.permutation){if(x<=out.threshold){if(parent[x-1]!=last_high)return std::nullopt;last_low=x;}else\
    \ {if(parent[x-1]!=last_low)return std::nullopt;last_high=x;}}\n    return out;\n\
    }\n\n// Construct permutation of 0..N-1 with exactly K contiguous subarrays\n\
    // containing at least one inversion. N small (default 100).\ninline std::optional<std::vector<int>>\
    \ permutation_with_inverted_subarray_count(int n,int k,int limit=100){\n    if(n<0||n>limit||n>300||k<0)throw\
    \ std::invalid_argument(\"inverted-subarray construction bounds\");\n    int total=n*(n-1)/2;if(k>total)return\
    \ std::nullopt;int target=total-k;\n    std::vector<int> dp(target+1,n+1),chosen(target+1);dp[0]=0;\n\
    \    for(int s=1;s<=target;++s)for(int len=2;len<=n&&len*(len-1)/2<=s;++len){\n\
    \        int t=len*(len-1)/2;if(dp[s-t]+len<dp[s]){dp[s]=dp[s-t]+len;chosen[s]=len;}}\n\
    \    if(dp[target]>n)return std::nullopt;\n    std::vector<int> lengths;for(int\
    \ s=target;s;){int len=chosen[s];lengths.push_back(len);s-=len*(len-1)/2;}\n \
    \   lengths.resize(lengths.size()+n-dp[target],1);\n    std::vector<int> p;int\
    \ high=n;for(int len:lengths){for(int x=high-len;x<high;++x)p.push_back(x);high-=len;}\n\
    \    return p;\n}\n\n// Start with one unknown permutation and repeatedly split\
    \ one segment into\n// two consecutive nonempty segments, recording the two maxima.\
    \ Count distinct\n// original permutations consistent with a specified split record.\n\
    inline std::uint32_t count_permutations_from_split_maxima_history(int n,const\
    \ std::vector<Swap>& splits){\n    using namespace counting_detail;constexpr M\
    \ mod=998244353;\n    if(n<0||n>100000000)throw std::invalid_argument(\"split\
    \ maxima length\");\n    if(!n)return splits.empty()?1:0;\n    std::vector<unsigned\
    \ char> used(n);std::vector<int> prev(n,-1),next(n,-1);used[n-1]=1;int head=n-1;\n\
    \    for(auto [l,r]:splits){\n        if(l<0||l>=n||r<0||r>=n||l==r)return 0;\n\
    \        int old=std::max(l,r),fresh=std::min(l,r);\n        if(!used[old]||used[fresh])return\
    \ 0;\n        used[fresh]=1;\n        if(l==old){int v=next[old];prev[fresh]=old;next[fresh]=v;next[old]=fresh;if(v>=0)prev[v]=fresh;}\n\
    \        else{int v=prev[old];prev[fresh]=v;next[fresh]=old;prev[old]=fresh;if(v>=0)next[v]=fresh;else\
    \ head=fresh;}\n    }\n    std::vector<int> gaps(n);++gaps[head];\n    for(int\
    \ i=head;i>=0;i=next[i]){if(next[i]>=0)++gaps[std::max(i,next[i])];else ++gaps[i];}\n\
    \    int slots=0;M count=1;\n    for(int x=n-1;x>=0;--x){if(!used[x]){count=mul(count,slots,mod);++slots;}slots+=gaps[x];}\n\
    \    return count;\n}\n\n// Height permutation p[0..N) (0-based); every row has\
    \ p[i]+1 identical\n// colors. Gravity preserves each column's top-to-bottom order.\
    \ Count all\n// pairs of height permutation and row colors giving exactly the\
    \ same columns.\ninline std::uint32_t count_colored_gravity_preimages(const std::vector<int>&\
    \ p,const std::vector<int>& color){\n    using namespace counting_detail;constexpr\
    \ M mod=998244353;detail::permutation(p);int n=int(p.size());if(int(color.size())!=n)throw\
    \ std::invalid_argument(\"gravity colors length\");\n    struct Run {int count=0,prefix=0,suffix=0,first=0,last=0;};\n\
    \    auto merge=[](Run a,Run b){\n        if(!a.count)return b;\n        if(!b.count)return\
    \ a;\n        Run r{a.count+b.count,a.prefix,b.suffix,a.first,b.last};\n     \
    \   if(a.last==b.first){\n            if(a.prefix==a.count)r.prefix+=b.prefix;\n\
    \            if(b.suffix==b.count)r.suffix+=a.suffix;\n        }\n        return\
    \ r;\n    };\n    std::size_t base=std::bit_ceil(std::max(std::size_t(1),p.size()));\n\
    \    std::vector<Run> tree(base*2);\n    auto query=[&](std::size_t l,std::size_t\
    \ r){\n        Run a,b;for(l+=base,r+=base;l<r;l/=2,r/=2){if(l&1)a=merge(a,tree[l++]);if(r&1)b=merge(tree[--r],b);}return\
    \ merge(a,b);\n    };\n    auto pos=move_detail::inverse(p);M ans=1;\n    for(int\
    \ h=n-1;h>=0;--h){\n        int i=pos[h],c=color[i];auto a=query(0,i),b=query(i+1,n);\n\
    \        int ways=1+(a.count&&a.last==c?a.suffix:0)+(b.count&&b.first==c?b.prefix:0);\n\
    \        ans=mul(ans,ways,mod);std::size_t v=base+i;tree[v]={1,1,1,c,c};\n   \
    \     for(v/=2;v;v/=2)tree[v]=merge(tree[2*v],tree[2*v+1]);\n    }\n    return\
    \ ans;\n}\n} // namespace eez::daily::arrangement\n"
  dependsOn:
  - daily/algorithm/PermutationArrangementCounting.hpp
  - daily/algorithm/detail/PermutationInput.hpp
  - daily/algorithm/InversionCount.hpp
  - daily/data-structure/FenwickTree.hpp
  - daily/algorithm/PermutationRestrictedMovePlans.hpp
  isVerificationFile: false
  path: daily/algorithm/PermutationAdditionalReconstructions.hpp
  requiredBy:
  - tests/sequence_perm2_08_samples.cpp
  - tests/sequence_perm2_08.cpp
  timestamp: '2026-12-27 17:50:59+09:00'
  verificationStatus: LIBRARY_NO_TESTS
  verifiedWith: []
documentation_of: daily/algorithm/PermutationAdditionalReconstructions.hpp
layout: document
title: "\u30DA\u30A2\u6975\u5024\u30FB\u5206\u5272\u5C65\u6B74\u30FB\u5FAA\u74B0\u7A93\
  \u5FA9\u5143"
---

名前空間 `eez::daily::arrangement`。添字・置換の値は $0$ 始まり（$0,\ldots,N-1$）。公式問題が1始まりなら値・添字を変換する。区間は半開区間。固定の操作条件ごとに別のAPIを提供する。欲しい問題を以下から選ぶ。

~~~cpp
#include "daily/algorithm/PermutationAdditionalReconstructions.hpp"
#include <cassert>
using namespace eez::daily::arrangement;
int main() {
    assert(least_permutation_from_disjoint_pair_extrema({0,2},true)==std::vector<int>({0,1,2,3}));
    assert(split_into_two_standard_permutations({0,1,0})==std::vector<int>({1,2}));
    assert(permutation_from_last_opposite_pointers({3,1}));
}
~~~

<a id="restore-permutation-from-disjoint-pair-extrema"></a>

## (2i,2i+1) の最小値・最大値を指定した辞書順最小順列

N 個の指定値 B が与えられる。長さ2Nの置換で各離散ペア (P[2i],P[2i+1]) の最小値（または最大値）が B[i] となる辞書順最小置換を求める。

`least_permutation_from_disjoint_pair_extrema(b,minimum)`：具体例または nullopt。minimum=true なら最小値指定、falseなら最大値指定。

辞書順最小なら各ペア内は昇順。指定済み極値を除いた残り値を順序付き集合に入れる。最小値指定は左から順に上限なしの最小な大きい値を選ぶ。最大値指定は右から順に最大な小さい値を割り当てることで前方のために小さい候補を残す。いずれも交換法で他の可行解より辞書順が悪くない。時間 $O(N\log N)$、空間 $O(N)$。[CF1315 C](https://codeforces.com/problemset/problem/1315/C)、[CF1759 G](https://codeforces.com/problemset/problem/1759/G)。

<a id="construct-permutation-with-neighbor-gaps-two-to-four"></a>

## 隣接絶対差が2以上4以下の置換構成

長さ N の置換で各隣接2値の絶対差が2以上4以下になる配置を求める。

`permutation_with_neighbor_gaps_two_to_four(n)`：具体例、または nullopt。N=1は空の隣接条件を満たす。

1始まりでN≥5の場合、偶数を降順に並べた後、奇数を 5,1,3,7,9,… の順に連結する。橋渡しも含めた隣接差が2,3,4のいずれかになる。N=4 は2,4,1,3、N=2,3 はどの値も接続できない頂点があるため不可。時間・空間 $O(N)$。[CF1352 G](https://codeforces.com/problemset/problem/1352/G)。

<a id="all-splits-into-two-standard-permutations"></a>

## 2つの標準置換の連結に分割できる全境界

整数列 A を2個の非空連続区間へ分割する。それぞれが長さに対応する0,…,長さ−1の置換になる全分割位置を求める。

`split_into_two_standard_permutations(a)`：昇順の分割境界列。

相異なり非負の長さk列は最大値がk−1なら標準置換。前からと後ろからそれぞれ重複検査・最大値を更新して各長さの可否を求め、左右条件が同時に成立する境界を列挙する。一度重複や範囲外を検出した側は、その後も置換にならない。時間・空間 $O(N)$。[CF1330 B](https://codeforces.com/problemset/problem/1330/B)。

<a id="recover-permutation-from-last-opposite-threshold-pointers"></a>

## 未知閾値で値を二群に分けた直前出現の記録から順列と閾値を復元

1,…,N の置換と未知閾値Kに対し各値xより前に出現した値のうちx≤Kと反対側の最後の値を記録する。無ければ低側不足は0、高側不足はN+1。この記録から置換とKを求める。

`permutation_from_last_opposite_pointers(parent)`：1始まり置換と閾値、または nullopt。

各記録x→yはKがxとyの間であることを強制するので、全制約の共通範囲を取る。同じ親にぶら下がる値は同じ側の連続群をなし、その中で次の反対側の親になれる値は高々1個。番兵の群から始めて子群を列挙し、その次の親だけを群末尾に置く。全ラベル訪問と記録の再計算で正しさを確認する。時間・空間 $O(N)$。[CF1738 D](https://codeforces.com/problemset/problem/1738/D)。

<a id="construct-permutation-with-prescribed-inverted-subarray-count"></a>

## 逆転を含む区間の個数を指定する置換構成

長さ N の置換において転倒対を1個以上含む連続区間の総個数がちょうど K となるような置換を求める。

`permutation_with_inverted_subarray_count(n,k,limit=100)`：具体例または nullopt。既定N≤100、上限300。

厳密増加runの長さがlなら逆転を含まない長さ2以上区間が $l(l-1)/2$ 個。従って $N(N-1)/2-K$ を三角数の和で表し、使うrun長合計がN以下であることをDPで判定する。残りは長さ1とし、大小が逆の連続値ブロック内を昇順に配置すればそのrun列を実現する。時間 $O(N^3)$、空間 $O(N^2)$。[CF2145 D](https://codeforces.com/problemset/problem/2145/D)。

<a id="count-permutations-from-recursive-split-maxima"></a>

## 連続区間の分割履歴にある左右最大値から元置換数

未知の置換を最初1区間とし、現在の区間1個を非空の左右へ分割するたびに左右の最大値を記録する。その履歴を実現できる元置換の個数を求める。

`count_permutations_from_split_maxima_history(n,splits)`：個数 mod 998244353。左右最大値0始まり。

1分割で大きい方の最大値を持つ区間が選ばれ、小さい方が新しい最大値になる。よって最大値ラベルの最終順序はリストへの左右挿入で一意に定まる。未登場値は隣接する最大値アンカーの間なら大きい方未満、端の隙間なら端最大値未満で挿入可能（区間境界は大きい側に寄せられる）。未登場値を降順に挿入し、有効隙間数+既挿入項数を掛ければ同じ元置換を多重計数しない。時間 $O(N+Q)$、空間 $O(N)$。[CF1976 E](https://codeforces.com/problemset/problem/1976/E)。

<a id="count-colored-gravity-sort-preimages"></a>

## 色付き高さ順列の重力整列を同じ積層にする元列数

高さが1,…,Nの置換であるN行に、各行指定色の石を高さ個数だけ左詰めに置く。下方向へ重力で落とした各列の色順序が同じになる高さ置換と行色列の組数を求める。

`count_colored_gravity_preimages(p,color)`：個数 mod 998244353。APIで高さは0始まり、石個数は高さ+1。

高さhの列は高さ≥hの行の色を元順に並べたもの。hを降順に処理すると直前の色列へ1個の色を挿入する。その色自体は列間頻度差から一意で、同一結果になる挿入位置は挿入後の同色連続runの長さだけある。元行位置に対する非空連の先頭・末尾長を区間木で保持し、両側の同色run長を取得して積を取る。時間 $O(N\log N)$、空間 $O(N)$。[CF2064 E](https://codeforces.com/problemset/problem/2064/E)。
