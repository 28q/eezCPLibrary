---
data:
  _extendedDependsOn:
  - icon: ':warning:'
    path: daily/algorithm/detail/PermutationInput.hpp
    title: daily/algorithm/detail/PermutationInput.hpp
  _extendedRequiredBy:
  - icon: ':warning:'
    path: tests/sequence_transforms/contest_permutation_moves.cpp
    title: tests/sequence_transforms/contest_permutation_moves.cpp
  _extendedVerifiedWith: []
  _isVerificationFailed: false
  _pathExtension: hpp
  _verificationStatusIcon: ':warning:'
  attributes:
    links:
    - https://28q.github.io/eezCPLibrary/daily/algorithm/ContestPermutationMoves.hpp.html
    - https://github.com/28q/eezCPLibrary/blob/main/daily/algorithm/ContestPermutationMoves.hpp
  bundledCode: "Traceback (most recent call last):\n  File \"/home/runner/.local/lib/python3.14/site-packages/onlinejudge_verify/documentation/build.py\"\
    , line 71, in _render_source_code_stat\n    bundled_code = language.bundle(stat.path,\
    \ basedir=basedir, options={'include_paths': [basedir]}).decode()\n          \
    \         ~~~~~~~~~~~~~~~^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^\n\
    \  File \"/home/runner/.local/lib/python3.14/site-packages/onlinejudge_verify/languages/cplusplus.py\"\
    , line 187, in bundle\n    bundler.update(path)\n    ~~~~~~~~~~~~~~^^^^^^\n  File\
    \ \"/home/runner/.local/lib/python3.14/site-packages/onlinejudge_verify/languages/cplusplus_bundle.py\"\
    , line 312, in update\n    raise BundleErrorAt(path, i + 1, \"#pragma once found\
    \ in a non-first line\")\nonlinejudge_verify.languages.cplusplus_bundle.BundleErrorAt:\
    \ daily/algorithm/ContestPermutationMoves.hpp: line 3: #pragma once found in a\
    \ non-first line\n"
  code: "// https://28q.github.io/eezCPLibrary/daily/algorithm/ContestPermutationMoves.hpp.html\n\
    // https://github.com/28q/eezCPLibrary/blob/main/daily/algorithm/ContestPermutationMoves.hpp\n\
    #pragma once\n#include \"detail/PermutationInput.hpp\"\n#include <algorithm>\n\
    #include <array>\n#include <cstdint>\n#include <limits>\n#include <map>\n#include\
    \ <numeric>\n#include <optional>\n#include <queue>\n#include <set>\n#include <unordered_map>\n\
    \nnamespace eez::daily::arrangement {\nstruct StrideParitySort{int costly_adjacent=0;std::vector<Swap>\
    \ swaps;};\n// Minimize the number of length-1 swaps; length-2 swaps are free\
    \ in the objective.\ninline StrideParitySort parity_rail_sort(std::vector<int>\
    \ p){\n    detail::permutation(p);const int n=static_cast<int>(p.size());StrideParitySort\
    \ ans;\n    auto apply=[&](int i,int j){std::swap(p[i],p[j]);ans.swaps.emplace_back(i,j);};\n\
    \    for(int side=0;side<2;++side){int slot=side;\n        for(int i=side;i<n;i+=2)if((p[i]&1)!=side){for(int\
    \ j=i;j>slot;j-=2)apply(j-2,j);slot+=2;}}\n    for(int i=0;i+1<n;i+=2)if(p[i]%2){apply(i,i+1);++ans.costly_adjacent;}\n\
    \    std::vector<int> pos(n);for(int i=0;i<n;++i)pos[p[i]]=i;\n    for(int i=0;i<n;++i){for(int\
    \ j=pos[i];j>i;j-=2){pos[p[j-2]]=j;apply(j-2,j);}}\n    return ans;\n}\n\n// Step\
    \ 0 is allowed the caller's chosen parity for the left endpoint, then parity alternates.\n\
    inline std::optional<std::vector<int>> alternating_parity_swap_sort(std::vector<int>\
    \ p,int first=0){\n    detail::permutation(p);if(first!=0&&first!=1)throw std::invalid_argument(\"\
    parity\");\n    const int n=static_cast<int>(p.size());std::vector<int> ans;\n\
    \    auto phase=[&](){return (first+int(ans.size()%2))%2;};\n    auto take=[&](int\
    \ j){std::swap(p[j],p[j+1]);ans.push_back(j);};\n    for(int k=n;k>4;--k){int\
    \ j=int(std::find(p.begin(),p.begin()+k,k-1)-p.begin());if(j==k-1)continue;\n\
    \        if((j&1)!=phase()){\n            int e=phase();while(e==j||e+1==j)e+=2;take(e);\n\
    \        }\n        while(j+1<k){take(j);++j;}}\n    using S=std::pair<std::vector<int>,int>;\n\
    \    p.resize(std::min(n,4));S start{p,phase()};std::queue<S> q;q.push(start);\n\
    \    std::map<S,std::pair<S,int>> from;from.emplace(start,std::pair{start,-1});\n\
    \    while(!q.empty()){S s=q.front();q.pop();if(std::is_sorted(s.first.begin(),s.first.end())){\n\
    \        std::vector<int> last;while(from.at(s).second>=0){auto [prev,j]=from.at(s);last.push_back(j);s=prev;}\n\
    \        ans.insert(ans.end(),last.rbegin(),last.rend());return ans;}\n      \
    \  for(int j=s.second;j+1<(int)s.first.size();j+=2){S v=s;v.second^=1;std::swap(v.first[j],v.first[j+1]);\n\
    \            if(from.emplace(v,std::pair{s,j}).second)q.push(v);}}\n    return\
    \ {};\n}\nstruct PairInsertion{int from,to_after_removal;};\ninline std::optional<std::vector<PairInsertion>>\
    \ sort_by_pair_reinsertion(std::vector<int> p){\n    detail::permutation(p);int\
    \ n=static_cast<int>(p.size());std::vector<PairInsertion> ans;\n    auto move=[&](int\
    \ x,int to){if(x==to)return;int a=p[x],b=p[x+1];p.erase(p.begin()+x,p.begin()+x+2);\n\
    \        p.insert(p.begin()+to,{a,b});ans.push_back({x,to});};\n    for(int i=0;i+2<n;++i){int\
    \ j=int(std::find(p.begin()+i,p.end(),i)-p.begin());if(j==i)continue;\n      \
    \  if(j==n-1){move(n-3,n-2);j=n-3;}\n        move(j,i);}\n    if(!std::is_sorted(p.begin(),p.end()))return\
    \ {};\n    return ans;\n}\nenum class HoleState{yes,no,unknown};\nstruct PairHoleMoves{HoleState\
    \ state;std::vector<int> from;};\ninline PairHoleMoves move_pair_into_double_hole(const\
    \ std::vector<int>& p,const std::vector<int>& q,\n                           \
    \                      int start_hole=-1,int end_hole=-1,std::size_t max_states=300000){\n\
    \    if(p.size()!=q.size())return {HoleState::no,{}};\n    const int n=detail::size(p.size());if(start_hole==-1)start_hole=n;if(end_hole==-1)end_hole=n;\n\
    \    if(start_hole<0||end_hole<0||start_hole>n||end_hole>n)throw std::invalid_argument(\"\
    hole position\");\n    int a=0,b=0;for(int i=0;i<n;++i){if((p[i]!=0&&p[i]!=1)||(q[i]!=0&&q[i]!=1))throw\
    \ std::invalid_argument(\"binary stones\");a+=p[i];b+=q[i];}\n    if(a!=b)return\
    \ {HoleState::no,{}};\n    if(p==q&&start_hole==end_hole)return {HoleState::yes,{}};\n\
    \    if(n>20||!max_states)return {HoleState::unknown,{}};\n    auto pack=[&](const\
    \ std::vector<int>& v,int hole){std::uint32_t mask=0;\n        for(int i=0;i<n;++i)if(v[i])mask|=1u<<(i+(i>=hole?2:0));\n\
    \        return (mask<<5)|static_cast<std::uint32_t>(hole);};\n    auto start=pack(p,start_hole),goal=pack(q,end_hole);std::unordered_map<std::uint32_t,std::uint32_t>\
    \ parent;\n    std::queue<std::uint32_t> queue;queue.push(start);parent.emplace(start,start);\n\
    \    while(!queue.empty()){auto cur=queue.front();queue.pop();auto mask=cur>>5;int\
    \ hole=cur&31u;\n        for(int j=0;j<=n;++j)if(j+1<hole||j>hole+1){auto two=(mask>>j)&3u,updated=(mask&~(3u<<j))|(two<<hole),key=(updated<<5)|static_cast<std::uint32_t>(j);\n\
    \            if(parent.contains(key))continue;\n            if(parent.size()>=max_states)return\
    \ {HoleState::unknown,{}};\n            parent.emplace(key,cur);if(key==goal){std::vector<int>\
    \ out;\n                for(auto s=key;s!=start;s=parent.at(s))out.push_back(s&31u);\n\
    \                std::reverse(out.begin(),out.end());return {HoleState::yes,std::move(out)};}queue.push(key);}}\n\
    \    return {HoleState::no,{}};\n}\nstruct SelfOffsetRun{int position,count;};\n\
    inline std::vector<SelfOffsetRun> sort_by_self_offset(std::vector<int> p){\n \
    \   detail::permutation(p);const int n=static_cast<int>(p.size());if(n>250)throw\
    \ std::length_error(\"cubic plan: N<=250\");\n    std::vector<SelfOffsetRun> out;if(n<2)return\
    \ out;int s=int(std::find(p.begin(),p.end(),1)-p.begin());\n    auto shift=[&](int\
    \ k){out.push_back({s,k});for(int t=0;t<k;++t){auto dest=(s+p[s])%n;std::swap(p[s],p[dest]);}s=(s+1)%n;};\n\
    \    for(int k=1;k+1<n;++k)while(p[(s+k)%n]!=k+1)shift(k);\n    while(s!=1)shift(n-1);\n\
    \    return out;\n}\ninline std::optional<std::uint64_t> complete_bipartite_swap_distance(const\
    \ std::vector<int>& p,const std::vector<int>& side){\n    detail::permutation(p);if(p.size()!=side.size())throw\
    \ std::invalid_argument(\"partition length\");\n    int n=static_cast<int>(p.size()),total=0;for(int\
    \ c:side){if(c!=0&&c!=1)throw std::invalid_argument(\"partition colors\");total+=c;}\n\
    \    if(total==0||total==n){if(std::is_sorted(p.begin(),p.end()))return 0;return\
    \ {};}\n    int cycles=0;int pure[2]={};std::vector<unsigned char> seen(n);\n\
    \    for(int i=0;i<n;++i)if(!seen[i]){int k=0,mask=0;for(int v=i;!seen[v];v=p[v]){seen[v]=1;mask|=1<<side[v];++k;}\n\
    \        ++cycles;if(k>1&&mask!=3)++pure[mask==2];}\n    return static_cast<std::uint64_t>(n-cycles)+2ull*std::max(pure[0],pure[1]);\n\
    }\nstruct OrderedPrefixGather{std::uint64_t cost;int target_left;};\ninline std::vector<OrderedPrefixGather>\
    \ gather_ordered_value_prefixes(const std::vector<int>& p){\n    detail::permutation(p);const\
    \ int n=static_cast<int>(p.size());std::vector<int> at(n),count(n+1);std::vector<std::int64_t>\
    \ sum(n+1);\n    for(int i=0;i<n;++i)at[p[i]]=i;\n    auto pref=[&](int r){int\
    \ a=0;std::int64_t b=0;for(int j=r;j>0;j-=j&-j){a+=count[j];b+=sum[j];}return\
    \ std::pair{a,b};};\n    int top=1;while(top<=n/2)top*=2;std::int64_t inv=0,all=0;std::vector<OrderedPrefixGather>\
    \ ans;\n    for(int x=0;x<n;++x){int pos=at[x],k=x+1;inv+=x-pref(pos).first;all+=pos;\n\
    \        for(int j=pos+1;j<=n;j+=j&-j){++count[j];sum[j]+=pos;}\n        int h=k/2,median=0,rem=h;\n\
    \        for(int d=top;d;d/=2)if(median+d<=n&&count[median+d]<=rem){rem-=count[median+d];median+=d;}\n\
    \        std::int64_t start=median-h,before=pref(median).second,after=all-before-median,r=k-1-h;\n\
    \        auto cost=inv+h*start+std::int64_t(h)*(h-1)/2-before+after-r*start\n\
    \                 -(std::int64_t(k)*(k-1)/2-std::int64_t(h)*(h+1)/2);\n      \
    \  ans.push_back({static_cast<std::uint64_t>(cost),static_cast<int>(start)});}\n\
    \    return ans;\n}\ntemplate<class T> std::optional<std::uint64_t> adjacent_cost_to_beat_lexicographically(const\
    \ std::vector<T>& p,const std::vector<T>& q){\n    const int n=detail::size(p.size()),m=detail::size(q.size());std::vector<T>\
    \ v=p;v.insert(v.end(),q.begin(),q.end());std::sort(v.begin(),v.end());\n    auto\
    \ eq=[](const T& a,const T& b){return !(a<b)&&!(b<a);};v.erase(std::unique(v.begin(),v.end(),eq),v.end());\n\
    \    const int d=static_cast<int>(v.size());int z=1;while(z<d)z*=2;std::vector<int>\
    \ rmq(2*z,n),bit(n+1);std::vector<std::vector<int>> pos(d);\n    auto rank=[&](const\
    \ T& a){return int(std::lower_bound(v.begin(),v.end(),a)-v.begin());};\n    for(int\
    \ i=n;i-->0;)pos[rank(p[i])].push_back(i);\n    for(int i=0;i<d;++i)if(!pos[i].empty())rmq[z+i]=pos[i].back();\n\
    \    for(int i=z-1;i>0;--i)rmq[i]=std::min(rmq[2*i],rmq[2*i+1]);\n    for(int\
    \ i=1;i<=n;++i)bit[i]=i&-i;\n    auto before=[&](int i){int r=0;for(;i;i-=i&-i)r+=bit[i];return\
    \ r;};\n    auto less_pos=[&](int r){int best=n;for(int l=z,h=z+r;l<h;l/=2,h/=2){if(l%2)best=std::min(best,rmq[l++]);if(h%2)best=std::min(best,rmq[--h]);}return\
    \ best;};\n    std::optional<std::uint64_t> best;std::uint64_t paid=0;int i=0;\n\
    \    for(;i<std::min(n,m);++i){int x=rank(q[i]),j=less_pos(x);if(j<n){auto cost=paid+before(j);if(!best||cost<*best)best=cost;}\n\
    \        if(pos[x].empty())break;\n        j=pos[x].back();pos[x].pop_back();paid+=before(j);for(int\
    \ u=j+1;u<=n;u+=u&-u)--bit[u];\n        rmq[z+x]=pos[x].empty()?n:pos[x].back();for(int\
    \ u=(z+x)/2;u>0;u/=2)rmq[u]=std::min(rmq[2*u],rmq[2*u+1]);}\n    if(i==n&&n<m&&(!best||paid<*best))best=paid;\n\
    \    return best;\n}\n// Only labels differing by one may swap, and their current\
    \ indices must differ by at least K.\ninline std::vector<int> least_consecutive_value_wide_swaps(const\
    \ std::vector<int>& p,int gap){\n    detail::permutation(p);if(gap<0)throw std::invalid_argument(\"\
    negative gap\");\n    int n=static_cast<int>(p.size());if(!n)return {};\n    int\
    \ width=std::clamp(gap,1,n),blocks=(n+width-1)/width,sz=1;while(sz<n)sz*=2;\n\
    \    std::vector<int> range(2*sz,-1),at(n),active(blocks,-1),out(n);for(int i=0;i<n;++i){range[sz+i]=p[i];at[p[i]]=i;}\n\
    \    for(int i=sz-1;i>0;--i)range[i]=std::max(range[2*i],range[2*i+1]);\n    auto\
    \ max=[&](int a,int b){int value=-1;for(int l=a+sz,r=b+sz;l<r;l/=2,r/=2){if(l%2)value=std::max(value,range[l++]);if(r%2)value=std::max(value,range[--r]);}return\
    \ value;};\n    std::set<int> sinks;\n    auto refresh=[&](int b){if(active[b]>=0)sinks.erase(active[b]);active[b]=-1;int\
    \ v=max(b*width,std::min(n,(b+1)*width));if(v<0)return;\n        int i=at[v];if(v==max(std::max(0,i-width+1),std::min(n,i+width))){sinks.insert(i);active[b]=i;}};\n\
    \    for(int b=0;b<blocks;++b)refresh(b);\n    for(int v=n;v-->0;){int i=*sinks.rbegin(),block=i/width;out[i]=v;range[sz+i]=-1;\n\
    \        for(int j=(sz+i)/2;j>0;j/=2)range[j]=std::max(range[2*j],range[2*j+1]);\n\
    \        for(int b=std::max(0,block-1);b<std::min(blocks,block+2);++b)refresh(b);}\n\
    \    return out;\n}\nstruct OccurrenceAnchor{int count,rank,position;}; // rank\
    \ 1-based, position 0-based\ninline std::optional<std::vector<int>> arrange_anchored_occurrences(const\
    \ std::vector<OccurrenceAnchor>& anchors){\n    const int d=detail::size(anchors.size());int\
    \ n=0;for(auto a:anchors){\n        if(a.rank<1||a.count<a.rank)throw std::invalid_argument(\"\
    invalid occurrence rank\");\n        if(a.count>100000000-n)throw std::length_error(\"\
    total occurrences\");\n        n+=a.count;}\n    std::vector<int> order(d),out(n,-1);std::iota(order.begin(),order.end(),0);\n\
    \    for(int i=0;i<d;++i){int t=anchors[i].position;if(t<0||t>=n)throw std::invalid_argument(\"\
    anchor out of range\");\n        if(out[t]>=0)return {};\n        out[t]=i;}\n\
    \    std::sort(order.begin(),order.end(),[&](int i,int j){return anchors[i].position<anchors[j].position;});\n\
    \    int l=0;for(int i:order)for(int k=1;k<anchors[i].rank;++k){while(l<n&&out[l]>=0)++l;if(l>=anchors[i].position)return\
    \ {};out[l++]=i;}\n    int r=n-1;for(auto it=order.rbegin();it!=order.rend();++it){int\
    \ i=*it;for(int k=anchors[i].rank;k<anchors[i].count;++k){\n        while(r>=0&&out[r]>=0)--r;\n\
    \        if(r<=anchors[i].position)return {};\n        out[r--]=i;}}\n    return\
    \ out;\n}\n} // namespace eez::daily::arrangement\n"
  dependsOn:
  - daily/algorithm/detail/PermutationInput.hpp
  isVerificationFile: false
  path: daily/algorithm/ContestPermutationMoves.hpp
  requiredBy:
  - tests/sequence_transforms/contest_permutation_moves.cpp
  timestamp: '2026-12-25 02:12:37+09:00'
  verificationStatus: LIBRARY_NO_TESTS
  verifiedWith: []
documentation_of: daily/algorithm/ContestPermutationMoves.hpp
layout: document
title: "\u8DDD\u96E2\u5236\u7D04\u4ED8\u304D\u4EA4\u63DB\u30FB\u7B26\u53F7\u53CD\u8EE2\
  \u30FB\u4E8C\u5024\u5217\u306E\u79FB\u52D5\u64CD\u4F5C"
---

名前空間 `eez::daily::arrangement`。添字とラベルは0始まり。置換は $[0,N)$ の値を1つずつ含むことを検査する。操作列の返却は、保証に「最短」とある場合だけ最短を意味する。

~~~cpp
#include "daily/algorithm/ContestPermutationMoves.hpp"
#include <cassert>
using namespace eez::daily::arrangement;
int main() {
    auto plan=sort_by_pair_reinsertion({0,3,1,2,4}); assert(plan);
    auto g=gather_ordered_value_prefixes({2,1,0}); assert(g.back().cost==3);
}
~~~

<a id="sort-two-parity-rails"></a>

## 距離2の交換を許して隣接交換数を最小化

置換を距離1と距離2の交換で整列する。距離1の交換だけを数えた回数を最小化する。

`parity_rail_sort(p)`：最少の距離1交換数と全操作。総交換数は最少とは限らない。

添字偶奇が合わないラベルの半分だけ有料交換が必要である。距離2の交換で偶奇各レーンの不一致を前へ詰め、その対を1回ずつ隣接交換する。以後は各レーンを個別に挿入ソートできる。[ARC147 B](https://atcoder.jp/contests/arc147/tasks/arc147_b) の2種の操作。時間・出力込み空間 $O(N^2)$、補助空間 $O(N)$。

<a id="alternate-parity-edge-sort"></a>

## 奇偶を交互に指定される隣接交換で整列

隣接交換の左端は手番ごとに交互の偶奇でなければならない。この規則の下で置換を整列する。

`alternating_parity_swap_sort(p,first=0)`：可否と実行順の左端。初手の偶奇も指定可能。

未確定長 $k\ge5$ では最大要素を末尾へ1つずつ動かす。移動開始の偶奇が合わなければ、同じ偶奇のうちその要素に触らない辺で1手待てる。その後の辺番号は手番とともに反転する。最後の4要素以下は位相込み高々48状態を BFS するので、小さい入力で初手の辺が存在しない場合も厳密に処理できる。[ARC121 C](https://atcoder.jp/contests/arc121/tasks/arc121_c)。時間・出力込み空間 $O(N^2)$。

<a id="reinsert-a-consecutive-pair"></a>

## 隣り合う2要素を組のまま挿し直す

隣接2要素を抜き、順序を保って任意の隙間に挿し直して置換を整列する。

`sort_by_pair_reinsertion(p)`：可否と 2N 回以下の組移動。到着添字は取り除いた後の列で数える。

組を1要素の向こうへ動かすと隣接交換2回なので、奇置換は不可能。左から所定ラベルとその右隣をまとめて挿す。ラベルが末尾なら最後から3・2番目の2要素を末尾へ移して、当該ラベルを末尾から3番目に出してから処理する。最後の2個は偶奇で決まる。[ARC162 B](https://atcoder.jp/contests/arc162/tasks/arc162_b) の $N\le1000$ に対し2000操作以内。時間 $O(N^2)$、空間 $O(N)$。

<a id="slide-two-stones-into-hole"></a>

## 2連空欄へ隣接2要素を移動する列変換

二種類の値と長さ2の空欄1つからなる列に対し、隣接する2要素を順序を保って空欄へ移す操作で指定列にする。

`move_pair_into_double_hole(p,q,start_hole,end_hole,max_states)`：最小手数と各出発位置。上限切れと到達不能は別。

石列には空白を含めない。空白の左端は $[0,N]$ から選び、引数省略時は両方末尾（[ABC361 D](https://atcoder.jp/contests/abc361/tasks/abc361_d)）。1の位置ビット列と空白左端の組を**完全な状態**として BFS する。石数・色数が異なれば不可能。同色配置でも空白の場所は区別する。$N\le20$、デフォルト30万状態。$S$ 状態を探索して期待時間 $O(NS)$・空間 $O(S)$。上限またはサイズ制限に達すると `unknown`、キューを尽くした場合だけ `no`（不変量で確定する不可能も含む）。

<a id="self-offset-permutation-sort"></a>

## 自分の値だけ先の添字と交換して整列

位置 i の要素を (i+p[i]) mod N にある要素と交換できる。この操作だけで置換を整列する。

`sort_by_self_offset(p)`：同じ位置を繰り返し選ぶ回数を圧縮した手順。最短ではない。

円周上で値 $1,2,\ldots,k$ が連続する先頭位置 $s$ を保つ。$s$ を $k$ 回選ぶと、$s$ 上の値が順に $1,2,\ldots,k$ となり、ブロック全体が1つ右へ進む。次の値に隣接するまで繰り返し、最後は0の添字をそろえる。[ARC110 F 公式解説](https://atcoder.jp/contests/arc110/editorial/384)の構成。操作数 $\binom{N}{3}+(N-1)^2$ 以下、$N=100$ でも20万未満。時間 $O(N^3)$、圧縮出力込み空間 $O(N^2)$。無用な巨大出力を避けるため $N>250$ は `length_error`。

<a id="complete-bipartite-swap-distance"></a>

## 二部集合の異なる側の添字間交換による最小整列回数

各添字に二部の所属があり、反対側の位置どうししか交換できない。固定置換を整列する最少回数を求める。

`complete_bipartite_swap_distance(p,side)`：最少回数。二部の片側が空なら初期状態のみ。

非自明な単色サイクル数を $R,B$、全サイクル数を $C$ とする。両側が空でなければ答えは $N-C+2\max(R,B)$。単色サイクルは一度他の色をもつサイクルへ結合しなければほぐせない。赤・青の単色を対にすれば1回の結合で両方を処理でき、残る単色にはもう片側の位置を借りる。混色サイクルは異色間交換で順に単点を切り出せる。通常のサイクル分割数に、各結合とその解消の2手が加わる。[ARC124 D 公式解説](https://atcoder.jp/contests/arc124/editorial/2351)。時間・空間 $O(N)$。

<a id="gather-sorted-all-label-prefixes"></a>

## 0,…,K−1 を昇順の連続区間にする最小隣接交換数（全 K）

置換について、各 K ごとに 0,…,K−1 をこの順の連続区間にする最小隣接交換数をすべて求める。

`gather_ordered_value_prefixes(p)`：各 K の最小回数と最適な左端。K ごと別々の初期状態から解く。

選択されたラベル同士の転倒数と、選択・非選択の境界をまたぐ整列費用は別々に必要で、先に選択要素を集めてから内部を整列すれば両下界を同時に達成。挿入順を $0,1,\ldots$ として元位置の個数・和の Fenwick 木を保ち、新しい最大ラベルの右側選択数を転倒数に加算。選択位置の中央値を $m$、左に $h$ 個あれば最適左端は $m-h$。左右の位置和から集約費用を求める。[CF1268 C](https://codeforces.com/problemset/problem/1268/C)。全 $K$ 合計で時間 $O(N\log N)$、空間 $O(N)$。

<a id="adjacent-swaps-under-lexicographic-bound"></a>

## 辞書順の上界を厳密に下回る最小隣接交換数

元列を隣接交換して、与えられた比較列より辞書順で真に小さくする。

`adjacent_cost_to_beat_lexicographically(p,q)`：可能なら最小回数。重複要素・異なる長さ・空列にも対応。

目標との最初の差の位置を左から仮定する。これより前を一致させるには等値の未使用出現のうち最も左を取るのが常に最安。差を作る位置では許される小さい値の中から元位置が最も左のものを選ぶ。順位別の未使用先頭に対する範囲最小と、生き残った位置の Fenwick 木で左へ抜く費用を出す。元列そのものが比較列の真の prefix になる候補も別に調べる。[CF1616 E](https://codeforces.com/problemset/problem/1616/E)。$L=N+M$ として時間 $O(L\log L)$、空間 $O(L)$。

<a id="least-permutation-consecutive-wide-swaps"></a>

## 離れた位置にある連続値だけを交換して辞書順最小化

値の差が1で、位置の距離が K 以上の2要素だけを交換して得られる辞書順最小置換を求める。

`least_consecutive_value_wide_swaps(p,gap)`：最小の到達置換。単なる添字距離制約ではない。

距離 $K$ 未満の2位置の大小順は不変。逆順位置列を値の昇順に見れば、制約外の隣接対だけを交換する操作なので、その順序制約を満たすすべてのラベル付けが到達可能。現在最大にできる位置（近傍内で自身が最大）のうち一番右から順に大きいラベルを付ける。右端の候補へ最大ラベルを移し途中のラベルを1つ下げても制約を壊さず、辞書順を悪化させない。[AGC001 F 公式解説](https://img.atcoder.jp/agc001/editorial.pdf)。長さ $K$ の各ブロックで候補は1個以下。削除時はそのブロックと両隣の候補だけを範囲最大で再計算する。時間 $O(N\log N)$、空間 $O(N)$。

<a id="anchor-one-occurrence-of-each-symbol"></a>

## 各記号の指定回目の出現位置を固定する

各記号の総個数と、その k 回目を置くべき位置を満たす1本の列を構成する。

`arrange_anchored_occurrences(anchors)`：可否と完成列。各記号の個数・順位は異なってよい。

位置は0始まり、出現順位だけ1始まり。固定位置が衝突すれば不可能。各記号の前側 $k-1$ 個は締切の早い順に、予約されていない最も左の位置へ入れる。締切問題の交換法でこの配置は後側の自由度を減らさない。残った後側は逆向きに、必要開始位置の遅い順で最も右の空きへ割り当てる。[AGC008 D](https://atcoder.jp/contests/agc008/tasks/agc008_d) を異なる個数・順位に一般化。全長 $L$、記号数 $D$ に対して時間 $O(L+D\log D)$、空間 $O(L+D)$。
