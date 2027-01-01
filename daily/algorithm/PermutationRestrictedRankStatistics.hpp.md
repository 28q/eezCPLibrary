---
data:
  _extendedDependsOn:
  - icon: ':warning:'
    path: daily/algorithm/detail/PermutationInput.hpp
    title: daily/algorithm/detail/PermutationInput.hpp
  _extendedRequiredBy:
  - icon: ':warning:'
    path: tests/sequence_perm2_13.cpp
    title: tests/sequence_perm2_13.cpp
  - icon: ':warning:'
    path: tests/sequence_perm2_13_samples.cpp
    title: tests/sequence_perm2_13_samples.cpp
  _extendedVerifiedWith: []
  _isVerificationFailed: false
  _pathExtension: hpp
  _verificationStatusIcon: ':warning:'
  attributes:
    links:
    - https://28q.github.io/eezCPLibrary/daily/algorithm/PermutationRestrictedRankStatistics.hpp.html
    - https://github.com/28q/eezCPLibrary/blob/main/daily/algorithm/PermutationRestrictedRankStatistics.hpp
  bundledCode: "Traceback (most recent call last):\n  File \"/home/runner/.local/lib/python3.14/site-packages/onlinejudge_verify/documentation/build.py\"\
    , line 71, in _render_source_code_stat\n    bundled_code = language.bundle(stat.path,\
    \ basedir=basedir, options={'include_paths': [basedir]}).decode()\n          \
    \         ~~~~~~~~~~~~~~~^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^\n\
    \  File \"/home/runner/.local/lib/python3.14/site-packages/onlinejudge_verify/languages/cplusplus.py\"\
    , line 187, in bundle\n    bundler.update(path)\n    ~~~~~~~~~~~~~~^^^^^^\n  File\
    \ \"/home/runner/.local/lib/python3.14/site-packages/onlinejudge_verify/languages/cplusplus_bundle.py\"\
    , line 312, in update\n    raise BundleErrorAt(path, i + 1, \"#pragma once found\
    \ in a non-first line\")\nonlinejudge_verify.languages.cplusplus_bundle.BundleErrorAt:\
    \ daily/algorithm/PermutationRestrictedRankStatistics.hpp: line 3: #pragma once\
    \ found in a non-first line\n"
  code: "// https://28q.github.io/eezCPLibrary/daily/algorithm/PermutationRestrictedRankStatistics.hpp.html\n\
    // https://github.com/28q/eezCPLibrary/blob/main/daily/algorithm/PermutationRestrictedRankStatistics.hpp\n\
    #pragma once\n#include \"detail/PermutationInput.hpp\"\n#include <algorithm>\n\
    #include <array>\n#include <cstdint>\n#include <map>\n#include <numeric>\n#include\
    \ <optional>\nnamespace eez::daily::arrangement {\nnamespace restricted_rank_detail\
    \ {\ninline constexpr std::int64_t mod=998244353;\ninline std::int64_t mul(std::int64_t\
    \ a,std::int64_t b){return a*b%mod;}\ninline std::int64_t factorial(int n){std::int64_t\
    \ z=1;for(int i=2;i<=n;++i)z=mul(z,i);return z;}\ninline std::int64_t power(std::int64_t\
    \ a,int e){std::int64_t r=1;for(;e;e>>=1,a=mul(a,a))if(e&1)r=mul(r,a);return r;}\n\
    inline std::int64_t norm(std::int64_t x){x%=mod;return x<0?x+mod:x;}\n}\ninline\
    \ std::uint32_t sum_run_counts_over_index_permutations(const std::vector<int>&\
    \ a) {\n    using namespace restricted_rank_detail;\n    int n=detail::size(a.size());if(!n)return\
    \ 0;\n    std::map<int,int> f;for(int x:a)++f[x];std::int64_t same=0;\n    for(auto&[x,c]:f){(void)x;same=(same+std::int64_t(c)*(c-1))%mod;}\n\
    \    return std::uint32_t(mul(factorial(n-1),norm(std::int64_t(n)*n-same)));\n\
    }\nclass GcdRestrictedPermutationInversionSum {\n    using I=std::int64_t;using\
    \ U=std::uint32_t;\n    int n_,free_,max_position_=-1;I ways_=1,free_max_contribution_=0;\n\
    \    std::vector<int> remaining_,specified_;\n    std::vector<I> inv_;\n    static\
    \ int checked(int n){if(n<1||n>2000000)throw std::invalid_argument(\"N outside\
    \ 1..2000000\");return n;}\npublic:\n    explicit GcdRestrictedPermutationInversionSum(int\
    \ n):n_(checked(n)),free_(n_),remaining_(n_+1),specified_(n_),inv_(n_+1) {\n \
    \       using namespace restricted_rank_detail;\n        inv_[1]=1;for(int i=2;i<=n_;++i)inv_[i]=mod-mul(mod/i,inv_[mod%i]);\n\
    \        for(int i=1;i<=n_;++i){++remaining_[std::gcd(i,n_)];ways_=mul(ways_,i);}\n\
    \        free_max_contribution_=std::int64_t(n_)*(n_-1)/2%mod;\n    }\n    U ways()\
    \ const{return U(ways_);}\n    U inversion_sum() const {\n        using namespace\
    \ restricted_rank_detail;\n        if(!ways_)return 0;\n        I base=mul(mul(n_-1,n_-2),748683265);\
    \ // inverse of 4\n        if(n_==1)base=0;\n        I extra=max_position_>=0?n_-1-max_position_:mul(free_max_contribution_,inv_[free_]);\n\
    \        return U(mul(ways_,norm(base+extra)));\n    }\n    U specify(int i,int\
    \ g){\n        using namespace restricted_rank_detail;\n        if(i<0||i>=n_||specified_[i]||g<1||g>n_||n_%g)throw\
    \ std::invalid_argument(\"invalid or repeated restriction\");\n        specified_[i]=g;if(g==n_)max_position_=i;\n\
    \        ways_=mul(mul(ways_,remaining_[g]),inv_[free_]);if(remaining_[g])--remaining_[g];\n\
    \        --free_;free_max_contribution_=norm(free_max_contribution_-(n_-1-i));\n\
    \        return inversion_sum();\n    }\n};\n// Joint inversion/descent counts\
    \ with k<=11, N may be close to the modulus.\nclass SmallInversionDescentPermutationIndex\
    \ {\n    using I=std::int64_t;\n    static constexpr int K=11,L=22;\n    struct\
    \ Component{int len,inv,desc;I cnt;};\n    static std::vector<Component> components(){\n\
    \        std::vector<Component> c;\n        for(int n=2;n<=K+1;++n){\n       \
    \     std::array<std::array<I,K+1>,K+1> cnt{};\n            std::vector<int> rem(n);std::iota(rem.begin(),rem.end(),0);\n\
    \            auto dfs=[&](auto&& self,int pos,int inv,int desc,int last,int maximum)->void{\n\
    \                if(pos==n){++cnt[inv][desc];return;}\n                for(int\
    \ rank=0;rank<int(rem.size())&&inv+rank<=K;++rank){\n                    int x=rem[rank],mx=std::max(maximum,x);\n\
    \                    if(pos+1<n&&mx==pos)continue;\n                    rem.erase(rem.begin()+rank);\n\
    \                    self(self,pos+1,inv+rank,desc+(pos>0&&last>x),x,mx);\n  \
    \                  rem.insert(rem.begin()+rank,x);\n                }\n      \
    \      };dfs(dfs,0,0,0,-1,-1);\n            for(int k=1;k<=K;++k)for(int x=1;x<=k;++x)if(cnt[k][x])c.push_back({n,k,x,cnt[k][x]});\n\
    \        }return c;\n    }\n    static constexpr std::size_t index(int k,int d,int\
    \ l,int r){return (((std::size_t(k)*(K+1)+d)*(L+1)+l)*(K+1)+r);}\n    std::vector<I>\
    \ dp_;\npublic:\n    SmallInversionDescentPermutationIndex():dp_(index(K,K,L,K)+1){\n\
    \        using namespace restricted_rank_detail;\n        auto c=components();dp_[0]=1;\n\
    \        for(int k=0;k<K;++k)for(int d=0;d<=k;++d)for(int l=0;l<=2*k;++l)for(int\
    \ r=0;r<=k;++r){\n            I z=dp_[index(k,d,l,r)];if(!z)continue;\n      \
    \      for(auto x:c){if(k+x.inv>K||l+x.len>L)continue;\n                auto&\
    \ v=dp_[index(k+x.inv,d+x.desc,l+x.len,r+1)];v=(v+mul(z,x.cnt))%mod;}\n      \
    \  }\n    }\n    std::uint32_t count(int n,int inversions,int descents)const{\n\
    \        using namespace restricted_rank_detail;\n        if(n<0||n>=mod||inversions<0||inversions>K||descents<0)throw\
    \ std::invalid_argument(\"invalid N or inversion/descents\");\n        if(descents>inversions)return\
    \ 0;\n        std::array<I,K+1> inv{};inv[1]=1;for(int i=2;i<=K;++i)inv[i]=mod-mul(mod/i,inv[mod%i]);\n\
    \        I answer=0;\n        for(int l=0;l<=std::min(L,n);++l){\n           \
    \ I binom=1;\n            for(int r=0;r<=inversions;++r){\n                if(r){binom=mul(binom,n-l+r);binom=mul(binom,inv[r]);}\n\
    \                answer=(answer+mul(binom,dp_[index(inversions,descents,l,r)]))%mod;\n\
    \            }\n        }return std::uint32_t(answer);\n    }\n};\n// All obtainable\
    \ distinct permutations from disjoint interval reversals with\n// sum(len-1)<=budget.\
    \ Rank is zero-based, budget <=4, N<=30000.\nclass DisjointReversalRankIndex {\n\
    \    using U=std::uint64_t;\n    int n_,budget_;std::vector<int> p_;\n    std::vector<std::array<U,5>>\
    \ ways_,prefix_;\npublic:\n    DisjointReversalRankIndex(std::vector<int> p,int\
    \ budget):n_(detail::size(p.size())),budget_(budget),p_(std::move(p)){\n     \
    \   if(n_>30000||budget<0||budget>4)throw std::invalid_argument(\"N<=30000 and\
    \ 0<=budget<=4 required\");\n        detail::permutation(p_);ways_.resize(n_+1);prefix_.resize(n_+1);\n\
    \        ways_[n_].fill(1);\n        for(int i=n_-1;i>=0;--i)for(int b=0;b<=budget_;++b)\n\
    \            for(int len=1;len<=b+1&&i+len<=n_;++len)ways_[i][b]+=ways_[i+len][b-len+1];\n\
    \        for(int i=0;i<n_;++i)for(int b=0;b<=budget_;++b){\n            U z=0;for(int\
    \ len=2;len<=b+1&&i+len<=n_;++len)if(p_[i+len-1]<p_[i])z+=ways_[i+len][b-len+1];\n\
    \            prefix_[i+1][b]=prefix_[i][b]+z;\n        }\n    }\n    U count()const{return\
    \ ways_[0][budget_];}\n    std::optional<std::vector<Interval>> unrank(U rank)const{\n\
    \        if(rank>=count())return std::nullopt;\n        int i=0,b=budget_;std::vector<Interval>\
    \ ans;\n        while(i<n_&&b){\n            int l=i,r=n_+1;while(r-l>1){int m=l+(r-l)/2;U\
    \ z=prefix_[m][b]-prefix_[i][b];if(rank>=z&&rank-z<ways_[m][b])l=m;else r=m;}\n\
    \            rank-=prefix_[l][b]-prefix_[i][b];i=l;if(i==n_)break;\n         \
    \   std::vector<int> len;for(int s=1;s<=b+1&&i+s<=n_;++s)len.push_back(s);\n \
    \           std::sort(len.begin(),len.end(),[&](int x,int y){return p_[i+x-1]<p_[i+y-1];});\n\
    \            bool selected=false;for(int s:len){U z=ways_[i+s][b-s+1];if(rank>=z){rank-=z;continue;}if(s>1)ans.emplace_back(i,i+s);i+=s;b-=s-1;selected=true;break;}\n\
    \            if(!selected)throw std::logic_error(\"rank partition\");\n      \
    \  }return ans;\n    }\n    std::optional<int> at(U rank,int position)const{\n\
    \        if(position<0||position>=n_)throw std::out_of_range(\"position\");\n\
    \        auto r=unrank(rank);if(!r)return std::nullopt;for(auto[l,u]:*r)if(l<=position&&position<u)return\
    \ p_[l+u-1-position];return p_[position];\n    }\n};\n// Apply d-sorting to windows\
    \ [i,i+k) for every i from 0 to N-k.\ninline std::vector<int> rolling_residue_window_shuffle_indices(int\
    \ n,int k,int d){\n    if(n<1||n>100000000||k<1||k>n||d<1||d>k)throw std::invalid_argument(\"\
    invalid N,K,D\");\n    std::vector<int> order, f(k), g(k);order.reserve(k);\n\
    \    for(int j=0;j<d;++j)for(int x=j;x<k;x+=d)order.push_back(x);\n    for(int\
    \ j=0;j<k;++j){f[order[j]]=j;g[order[j]]=(j+k-1)%k;}\n    std::vector<int> cid(k,-1),offset(k),data(k);std::iota(data.begin(),data.end(),0);\n\
    \    std::vector<std::vector<int>> cycles;\n    for(int x=0;x<k;++x)if(cid[x]<0){int\
    \ i=int(cycles.size());std::vector<int> v;for(int y=x;cid[y]<0;y=g[y]){cid[y]=i;offset[y]=int(v.size());v.push_back(y);}cycles.push_back(std::move(v));}\n\
    \    auto slot=[&](int x,int t){const auto& v=cycles[cid[x]];int len=int(v.size());return\
    \ v[(offset[x]-t%len+len)%len];};\n    std::vector<int> result;result.reserve(n);\n\
    \    for(int t=0;t<n-k;++t){int x=slot(order[0],t);result.push_back(data[x]);data[x]=t+k;}\n\
    \    for(int x:order)result.push_back(data[slot(x,n-k)]);\n    return result;\n\
    }\ntemplate<class T>\nstd::vector<T> rolling_residue_window_shuffle(const std::vector<T>&\
    \ a,int k,int d){\n    auto p=rolling_residue_window_shuffle_indices(detail::size(a.size()),k,d);std::vector<T>\
    \ out;out.reserve(a.size());for(int i:p)out.push_back(a[i]);return out;\n}\n}\
    \ // namespace eez::daily::arrangement\n"
  dependsOn:
  - daily/algorithm/detail/PermutationInput.hpp
  isVerificationFile: false
  path: daily/algorithm/PermutationRestrictedRankStatistics.hpp
  requiredBy:
  - tests/sequence_perm2_13.cpp
  - tests/sequence_perm2_13_samples.cpp
  timestamp: '2026-12-28 18:10:26+09:00'
  verificationStatus: LIBRARY_NO_TESTS
  verifiedWith: []
documentation_of: daily/algorithm/PermutationRestrictedRankStatistics.hpp
layout: document
title: "\u5236\u7D04\u4ED8\u304D\u9806\u5217\u9806\u4F4D\u30FB\u5168\u9806\u5217\u7D71\
  \u8A08\u30FB\u533A\u9593\u5185\u5270\u4F59\u9806\u306E\u5B89\u5B9A\u4E26\u3079\u66FF\
  \u3048"
---

名前空間 `eez::daily::arrangement`。添字・通常の置換は $0$ 始まり。算術述語 API では明記された値開始番号に従う。区間は半開区間。操作規則を以下から選ぶ。

~~~cpp
#include "daily/algorithm/PermutationRestrictedRankStatistics.hpp"
#include <cassert>
using namespace eez::daily::arrangement;
int main() {
    assert(sum_run_counts_over_index_permutations({1,2,1})==14);
    GcdRestrictedPermutationInversionSum sum(3);
    assert(sum.specify(1,3)==3);
    SmallInversionDescentPermutationIndex x;
    assert(x.count(7,3,1)==12);
    DisjointReversalRankIndex idx({0,1,2},1);
    assert(idx.count()==3 && idx.at(2,0)==1);
    assert(rolling_residue_window_shuffle_indices(6,4,2)==std::vector<int>({0,2,3,4,1,5}));
}
~~~

<a id="sum-run-counts-over-index-permutations"></a>

## 全添字置換における極大同値連続区間数の総和

重複を許す整数列Aが与えられる。N!通りの添字置換を区別し、並べ替えた列の極大同値runの個数を全置換で合計する。

`sum_run_counts_over_index_permutations(a)`：総和 mod 998244353。空列は0。

run数はNから等しい隣接辺数を引いた値。各値の頻度fにつき、一つの隣接辺がその値となる有向添字対はf(f−1)通り、残りは(N−2)!通り。全辺分を加えて $N!N-(N-1)!\sum_v f_v(f_v-1)$。時間 $O(N\log N)$、空間 $O(N)$。 [CF 2293 D](https://codeforces.com/problemset/problem/2293/D)。

<a id="dynamic-gcd-restricted-permutation-inversion-sum"></a>

## gcd(P[i]+1,N) の指定を追加する全順列の転倒数総和

初期未指定の各位置に、後から一度ずつ $\gcd(P_i+1,N)=g$ を指定する。条件を満たすすべての置換について転倒数の総和を各更新後に求める。

`GcdRestrictedPermutationInversionSum(n).specify(i,g)`：`specify(i,g)` は更新後の総和、`ways()` は補完数、共にmod 998244353。N≤2×10^6。

値1,…,N−1の各GCDクラスは写像x→N−xで集合を保つ。値N以外の任意位置対の大小はこの反転で等確率となり、転倒期待寄与は全体で(N−1)(N−2)/4。最大値Nは固定済みなら右側位置数、未固定なら未指定位置上の平均右側数を加える。可行置換数は余り枠階乗と各クラスの順列数の積で、新指定ごとにクラス余り数÷総余り枠を乗ずる。初期化 $O(N\log N)$、更新・照会 $O(1)$、空間 $O(N)$。 [CF 2226 F](https://codeforces.com/problemset/problem/2226/F)。

<a id="count-permutations-by-small-inversion-and-descent-count"></a>

## 転倒数と下降箇所数を同時指定した巨大N置換数

長さNの全置換のうち、転倒数がK、隣接下降箇所数がDである置換数を求める。

`SmallInversionDescentPermutationIndex().count(n,k,d)`：mod 998244353。$0\le N<998244353,0\le K\le11$、D≥0。

置換を初期値域が閉じる最短接頭から直和分解する。非自明な直和既約成分の転倒グラフは連結であり、長さsなら少なくともs−1転倒なのでs≤K+1。小転倒のみを選ぶ列挙で既約成分の(長さ,転倒,下降)を集計し、DPで非自明成分の総長L、個数r、二統計を結合する。残るN−L個の長さ1成分の挿入方法は $\binom{N-L+r}{r}$ 通り。K上限11の固定前計算、照会 $O(K^2)$、DP空間 $O(K^4)$。 [CF 1671 F](https://codeforces.com/problemset/problem/1671/F)。

<a id="ranked-disjoint-reversal-results-under-length-budget"></a>

## 互いに素な区間反転の長さ費用制限下の辞書順位照会

置換Pで添字が重ならない区間を複数選び各区間を反転する。費用は選んだ区間ごとの長さ−1の和、予算C以下。実現可能な重複しない列を辞書順に並べ、順位から逆変換を求める。

`DisjointReversalRankIndex(p,budget)`：`count()`、`unrank(rank)`（反転区間群）、`at(rank,position)`（値）。rankは0始まり、N≤30000、0≤C≤4。

各位置で単独保持または長さ2以上の反転タイルを選び、残り費用で接尾個数をDPする。置換の値は相異なるためタイルの先頭値で辞書順の分岐順が決まる。単独保持を反復する場合の順位区間は包含関係なので、分岐前の累積個数を持ち二分探索で長い無変更部分を飛ばす。前計算 $O(N(C+1)^2)$、各照会 $O(C\log N+C^2)$（C≤4）、空間 $O(N(C+1))$。 [CF 1470 E](https://codeforces.com/problemset/problem/1470/E)。

<a id="rolling-residue-window-stable-shuffle"></a>

## 各窓の添字剰余安定並べ替えを左から適用

長さNの列の全長Kの窓を開始位置昇順に見て、窓内の0始まり添字をDで割った剰余の小さい順へ安定に並べ替える。全窓を処理した最終列を求める。

`rolling_residue_window_shuffle_indices(n,k,d)`：元添字順 `rolling_residue_window_shuffle_indices` または任意型の最終列 `rolling_residue_window_shuffle`。1≤D≤K≤N。

K点の並べ替え写像fを作り、先頭排出後の左シフトと合成する固定置換gを得る。K点バッファをgのサイクルごとに管理すれば、t回後の各論理添字の物理位置はサイクル上の−tオフセットで直読可能。先頭排出セルには新規要素を入れ、最後の窓はf順に全排出する。時間・空間 $O(N+K)$。 [CF 484 C](https://codeforces.com/problemset/problem/484/C)。
