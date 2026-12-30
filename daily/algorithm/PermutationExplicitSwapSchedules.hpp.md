---
data:
  _extendedDependsOn:
  - icon: ':warning:'
    path: daily/algorithm/detail/PermutationInput.hpp
    title: daily/algorithm/detail/PermutationInput.hpp
  _extendedRequiredBy:
  - icon: ':warning:'
    path: tests/sequence_perm2_12.cpp
    title: tests/sequence_perm2_12.cpp
  - icon: ':warning:'
    path: tests/sequence_perm2_12_samples.cpp
    title: tests/sequence_perm2_12_samples.cpp
  _extendedVerifiedWith: []
  _isVerificationFailed: false
  _pathExtension: hpp
  _verificationStatusIcon: ':warning:'
  attributes:
    links:
    - https://28q.github.io/eezCPLibrary/daily/algorithm/PermutationExplicitSwapSchedules.hpp.html
    - https://github.com/28q/eezCPLibrary/blob/main/daily/algorithm/PermutationExplicitSwapSchedules.hpp
  bundledCode: "Traceback (most recent call last):\n  File \"/home/runner/.local/lib/python3.14/site-packages/onlinejudge_verify/documentation/build.py\"\
    , line 71, in _render_source_code_stat\n    bundled_code = language.bundle(stat.path,\
    \ basedir=basedir, options={'include_paths': [basedir]}).decode()\n          \
    \         ~~~~~~~~~~~~~~~^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^\n\
    \  File \"/home/runner/.local/lib/python3.14/site-packages/onlinejudge_verify/languages/cplusplus.py\"\
    , line 187, in bundle\n    bundler.update(path)\n    ~~~~~~~~~~~~~~^^^^^^\n  File\
    \ \"/home/runner/.local/lib/python3.14/site-packages/onlinejudge_verify/languages/cplusplus_bundle.py\"\
    , line 312, in update\n    raise BundleErrorAt(path, i + 1, \"#pragma once found\
    \ in a non-first line\")\nonlinejudge_verify.languages.cplusplus_bundle.BundleErrorAt:\
    \ daily/algorithm/PermutationExplicitSwapSchedules.hpp: line 3: #pragma once found\
    \ in a non-first line\n"
  code: "// https://28q.github.io/eezCPLibrary/daily/algorithm/PermutationExplicitSwapSchedules.hpp.html\n\
    // https://github.com/28q/eezCPLibrary/blob/main/daily/algorithm/PermutationExplicitSwapSchedules.hpp\n\
    #pragma once\n#include \"detail/PermutationInput.hpp\"\n#include <algorithm>\n\
    #include <array>\n#include <cstdint>\n#include <numeric>\n#include <optional>\n\
    #include <queue>\nnamespace eez::daily::arrangement {\nnamespace reversal_plan_detail\
    \ {\nclass IndexSplay {\n    struct Node{int left{},right{},parent{},size=1;bool\
    \ rev=false;};std::vector<Node> a_;int root_=0;\n    int size(int x)const{return\
    \ x?a_[x].size:0;}\n    void pull(int x){a_[x].size=1+size(a_[x].left)+size(a_[x].right);}\n\
    \    void reverse(int x){if(x){std::swap(a_[x].left,a_[x].right);a_[x].rev^=true;}}\n\
    \    void push(int x){if(x&&a_[x].rev){reverse(a_[x].left);reverse(a_[x].right);a_[x].rev=false;}}\n\
    \    void rotate(int x){\n        int y=a_[x].parent,p=a_[y].parent;bool right=x==a_[y].right;int\
    \ z=right?a_[x].left:a_[x].right;\n        if(right){a_[y].right=z;a_[x].left=y;}else{a_[y].left=z;a_[x].right=y;}\n\
    \        if(z)a_[z].parent=y;\n        a_[y].parent=x;a_[x].parent=p;if(p){if(a_[p].left==y)a_[p].left=x;else\
    \ a_[p].right=x;}pull(y);pull(x);\n    }\n    void splay(int x){\n        std::vector<int>\
    \ path;for(int y=x;y;y=a_[y].parent)path.push_back(y);for(auto it=path.rbegin();it!=path.rend();++it)push(*it);\n\
    \        while(a_[x].parent){int y=a_[x].parent,p=a_[y].parent;if(p){bool s=(a_[p].left==y)==(a_[y].left==x);rotate(s?y:x);}rotate(x);}\n\
    \        root_=x;\n    }\n    int kth(int k){int x=root_;for(;;){push(x);int l=size(a_[x].left);if(k==l){splay(x);return\
    \ x;}if(k<l)x=a_[x].left;else{k-=l+1;x=a_[x].right;}}}\n    int build(const std::vector<int>&\
    \ p,int l,int r,int parent){\n        if(l==r)return 0;\n        int m=(l+r)/2,x=p[m]+1;a_[x].parent=parent;a_[x].left=build(p,l,m,x);a_[x].right=build(p,m+1,r,x);pull(x);return\
    \ x;\n    }\n    std::pair<int,int> split(int x,int k){\n        if(!k)return\
    \ {0,x};\n        if(k==size(x))return {x,0};\n        root_=x;int r=kth(k),l=a_[r].left;a_[r].left=0;a_[l].parent=0;pull(r);return\
    \ {l,r};\n    }\n    int join(int l,int r){if(!l)return r;if(!r)return l;root_=l;kth(size(l)-1);a_[root_].right=r;a_[r].parent=root_;pull(root_);return\
    \ root_;}\npublic:\n    explicit IndexSplay(const std::vector<int>& p):a_(p.size()+1){root_=build(p,0,int(p.size()),0);}\n\
    \    int pos(int value){splay(value+1);return size(a_[root_].left);}\n    void\
    \ rev(int l,int r){auto [a,b]=split(root_,l);auto [c,d]=split(b,r-l);reverse(c);root_=join(join(a,c),d);}\n\
    };\n}\ninline std::vector<Interval> bounded_reversal_sort_plan(const std::vector<int>&\
    \ p){\n    detail::permutation(p);int n=int(p.size());reversal_plan_detail::IndexSplay\
    \ tree(p);std::vector<Interval> plan;\n    for(int i=0;i<n;++i){int j=tree.pos(i);if(j>i){plan.emplace_back(i,j+1);tree.rev(i,j+1);}}\n\
    \    return plan;\n}\n// Given unordered edges of a minimal unrestricted sorting-swap\
    \ plan.\ninline std::optional<std::vector<int>> order_forest_swaps_to_sort(const\
    \ std::vector<int>& p,const std::vector<Swap>& edges){\n    detail::permutation(p);int\
    \ n=int(p.size()),m=detail::size(edges.size());if(m>=std::max(1,n))return std::nullopt;\n\
    \    std::vector<std::vector<std::pair<int,int>>> g(n),constraints(m);std::vector<int>\
    \ parent(n,-1),dep(n),group(n,-1),pe(n,-1),usage(m),indeg(m);\n    for(int i=0;i<m;++i){auto[x,y]=edges[i];if(x<0||y<0||x>=n||y>=n||x==y)return\
    \ std::nullopt;g[x].emplace_back(y,i);g[y].emplace_back(x,i);}\n    for(int s=0;s<n;++s)if(group[s]<0){std::vector<int>\
    \ q{s};group[s]=s;\n        for(std::size_t i=0;i<q.size();++i){int u=q[i];for(auto[v,e]:g[u])if(e!=pe[u]){\n\
    \            if(group[v]>=0)return std::nullopt;\n            group[v]=s;parent[v]=u;pe[v]=e;dep[v]=dep[u]+1;q.push_back(v);\n\
    \        }}\n    }\n    int total=0;\n    for(int i=0;i<n;++i){int u=i,v=p[i];if(group[u]!=group[v])return\
    \ std::nullopt;std::vector<int> l,r;\n        auto step=[&](int& x,std::vector<int>&\
    \ path){int e=pe[x];path.push_back(e);x=parent[x];++usage[e];++total;};\n    \
    \    while(u!=v){if(dep[u]>=dep[v])step(u,l);else step(v,r);if(total>2*m)return\
    \ std::nullopt;}\n        l.insert(l.end(),r.rbegin(),r.rend());for(std::size_t\
    \ j=1;j<l.size();++j){constraints[l[j-1]].emplace_back(l[j],0);++indeg[l[j]];}\n\
    \    }\n    for(int c:usage)if(c!=2)return std::nullopt;\n    std::queue<int>\
    \ q;for(int i=0;i<m;++i)if(!indeg[i])q.push(i);std::vector<int> plan;auto a=p;\n\
    \    while(!q.empty()){int e=q.front();q.pop();plan.push_back(e);auto[x,y]=edges[e];std::swap(a[x],a[y]);for(auto[v,w]:constraints[e]){(void)w;if(!--indeg[v])q.push(v);}}\n\
    \    if(int(plan.size())!=m||!std::is_sorted(a.begin(),a.end()))return std::nullopt;\n\
    \    return plan;\n}\ninline std::optional<std::vector<Swap>> all_pair_swaps_return_plan(int\
    \ n){\n    if(n<1||n>4000)throw std::invalid_argument(\"all-pair output limit\"\
    );\n    if(n%4==2||n%4==3)return std::nullopt;\n    std::vector<Swap> plan;const\
    \ std::array<Swap,6> q4{Swap{0,1},{0,2},{1,3},{0,3},{1,2},{2,3}};\n    const std::array<Swap,10>q5{Swap{0,1},{0,2},{0,3},{1,2},{1,4},{2,4},{0,4},{2,3},{1,3},{3,4}};\n\
    \    for(int i=0;i+3<n;i+=4){\n        if(n%4)for(auto[x,y]:q5)plan.emplace_back(i+x,y==4?n-1:i+y);\n\
    \        else for(auto[x,y]:q4)plan.emplace_back(i+x,i+y);\n        for(int j=i+4;j+3<n;j+=4)for(int\
    \ shift:{0,1,3,2})for(int a=0;a<4;++a)plan.emplace_back(i+a,j+(a+shift)%4);\n\
    \    }\n    return plan;\n}\n// q or inverse-q composition per move, target first\
    \ reached exactly K.\ninline bool first_hit_under_permutation_or_inverse(const\
    \ std::vector<int>& q,const std::vector<int>& target,int k){\n    detail::permutation(q);detail::permutation(target);int\
    \ n=int(q.size());if(target.size()!=q.size()||k<0||k>1000000)throw std::invalid_argument(\"\
    first-hit power input\");\n    std::vector<int> id(n);std::iota(id.begin(),id.end(),0);if(target==id)return\
    \ k==0;\n    std::vector<int> f=id,g=id,iq(n);for(int i=0;i<n;++i)iq[q[i]]=i;int\
    \ R=-1,L=-1;\n    for(int t=1;t<=k&&(R<0||L<0);++t){\n        if(R<0){for(int&x:f)x=q[x];if(f==target)R=t;}\n\
    \        if(L<0){for(int&x:g)x=iq[x];if(g==target)L=t;}\n    }\n    auto possible=[&](int\
    \ d,int opposite){return d>=0&&k>=d&&(k-d)%2==0&&(k==d||d>1||opposite!=1);};\n\
    \    return possible(R,L)||possible(L,R);\n}\n// Explicit code: smallest unmarked\
    \ j with p[i]<p[j], then mark j; -1 if none.\ninline std::optional<std::vector<int>>\
    \ permutation_from_greedy_unused_larger_code(const std::vector<int>& code){\n\
    \    int n=detail::size(code.size());if(n>200000)throw std::length_error(\"persistent\
    \ comparison code size\");if(!n)return std::vector<int>{};\n    struct Node{int\
    \ l=-1,r=-1;std::vector<int> to;int in=0;};std::vector<Node> nodes(n);\n    auto\
    \ edge=[&](int u,int v){nodes[u].to.push_back(v);++nodes[v].in;};\n    auto make=[&](int\
    \ l,int r){int x=int(nodes.size());nodes.push_back({l,r,{},0});if(l>=0)edge(l,x);if(r>=0)edge(r,x);return\
    \ x;};\n    auto build=[&](auto&& self,int l,int r)->int{if(r-l==1)return l;int\
    \ m=(l+r)/2;int a=self(self,l,m),b=self(self,m,r);return make(a,b);};\n    auto\
    \ erase=[&](auto&& self,int u,int l,int r,int i)->int{if(r-l==1)return -1;int\
    \ mid=(l+r)/2,a=nodes[u].l,b=nodes[u].r;if(i<mid)a=self(self,a,l,mid,i);else b=self(self,b,mid,r,i);return\
    \ a<0&&b<0?-1:make(a,b);};\n    auto lower=[&](auto&& self,int u,int l,int r,int\
    \ a,int b,int x)->void{if(u<0||b<=l||r<=a)return;if(a<=l&&r<=b){edge(u,x);return;}int\
    \ m=(l+r)/2;self(self,nodes[u].l,l,m,a,b,x);self(self,nodes[u].r,m,r,a,b,x);};\n\
    \    int root=build(build,0,n);std::vector<char> marked(n);\n    for(int i=0;i<n;++i){int\
    \ j=code[i];if(j<-1||j>=n||j==i||(j>=0&&marked[j]))return std::nullopt;int lim=j<0?n:j;\n\
    \        lower(lower,root,0,n,0,std::min(i,lim),i);if(i+1<lim)lower(lower,root,0,n,i+1,lim,i);\n\
    \        if(j>=0){edge(i,j);marked[j]=1;root=erase(erase,root,0,n,j);}\n    }\n\
    \    std::queue<int> q;for(int i=0;i<int(nodes.size());++i)if(!nodes[i].in)q.push(i);std::vector<int>\
    \ p(n);int rank=0,seen=0;\n    while(!q.empty()){int u=q.front();q.pop();++seen;if(u<n)p[u]=rank++;for(int\
    \ v:nodes[u].to)if(!--nodes[v].in)q.push(v);}\n    if(seen!=int(nodes.size()))return\
    \ std::nullopt;\n    return p;\n}\n}\n"
  dependsOn:
  - daily/algorithm/detail/PermutationInput.hpp
  isVerificationFile: false
  path: daily/algorithm/PermutationExplicitSwapSchedules.hpp
  requiredBy:
  - tests/sequence_perm2_12_samples.cpp
  - tests/sequence_perm2_12.cpp
  timestamp: '2026-12-28 17:19:53+09:00'
  verificationStatus: LIBRARY_NO_TESTS
  verifiedWith: []
documentation_of: daily/algorithm/PermutationExplicitSwapSchedules.hpp
layout: document
title: "\u660E\u793A\u30B3\u30FC\u30C9\u30FB\u68EE\u6797\u4EA4\u63DB\u9806\u30FB\u533A\
  \u9593\u53CD\u8EE2\u6574\u5217"
---

名前空間 `eez::daily::arrangement`。添字・置換の値は $0$ 始まり（$0,\ldots,N-1$）。公式問題が1始まりなら値・添字を変換する。区間は半開区間。固定の操作条件ごとに別のAPIを提供する。欲しい問題を以下から選ぶ。

~~~cpp
#include "daily/algorithm/PermutationExplicitSwapSchedules.hpp"
#include <cassert>
using namespace eez::daily::arrangement;
int main() {
    auto p=bounded_reversal_sort_plan({1,2,0,3}); assert(p.size()<=4);
    auto s=all_pair_swaps_return_plan(4); assert(s && s->size()==6);
    assert(first_hit_under_permutation_or_inverse({1,2,3,0},{2,3,0,1},2));
}
~~~

<a id="bounded-segment-reversal-permutation-sort-plan"></a>

## 高々N区間反転で置換整列手順

置換Pに対して任意の連続区間を反転できる。高々N回で恒等置換にする実操作列を求める。

`bounded_reversal_sort_plan(p)`：半開区間の反転列。最小回数は要求しない。

小さい値から順に現在位置を求め、確定済み接頭部の次位置からその値までを反転すれば、次の値が確定する。位置を求める操作と区間反転を、各値のノード参照と親を持つ遅延反転つきimplicit splayで管理する。反転回数≤N、時間は償却 $O(N\log N)$、空間 $O(N)$。[CSES 2075](https://cses.fi/problemset/task/2075)。

<a id="recover-forest-swap-execution-order"></a>

## 最少交換の森林辺集合から実行順復元

置換Pと、恒等へ最少任意交換で整列する位置対集合（順序は不明）が与えられる。各位置対を1回ずつ使って整列する順序を求める。

`order_forest_swaps_to_sort(p,edges)`：使用辺IDの順序または nullopt。

最少交換列では、各交換がサイクルを分割するため、使用辺の無向グラフは森林である。各トークンは元位置から正位置への木の唯一の道を通る必要があり、辺は各1回交換なので実行順には道上の連続辺の先行制約がある。全トークンの経路辺数は使用辺の2倍でなければならない（超過したら不可）。制約をDAGソートし、順序どおり交換して整列を再確認する。時間・空間 $O(N+M)$。[CF1682 E](https://codeforces.com/problemset/problem/1682/E)。

<a id="permutation-from-greedy-unused-larger-position-code"></a>

## 未選択位置のうち P[j]>P[i] を満たす最小 j から順列を復元

位置iを昇順に処理し、その時点で未マークかつP[j]>P[i]である位置jの最小を記録してjをマークする（無ければ−1）。この全記録が与えられ、整合する置換を求める。

`permutation_from_greedy_unused_larger_code(code)`：整合する置換または nullopt。N≤200000。

記録j≥0ならP[i]<P[j]と、その時点の未マークかつj未満の他位置の値がすべてP[i]未満という順序制約が必要十分。−1なら全未マークの他位置がP[i]未満。未マーク位置集合を永続区間木の版で表し、区間内の各葉→補助節を介する有向辺で、区間から位置iへの順序制約をO(log N)本に圧縮する。全制約のトポロジカル順で本来の位置に順位を割り当てる。時間・空間 $O(N\log N)$。[CF798 E](https://codeforces.com/problemset/problem/798/E)。

<a id="first-hit-target-under-permutation-and-inverse-powers"></a>

## 置換と逆置換のみで指定時刻に初到達判定

恒等から始め、各手で固定置換Qかその逆置換を適用する。ちょうどK手目で指定置換Sに初到達する手順が存在するか求める。

`first_hit_under_permutation_or_inverse(q,target,k)`：可否（初期時刻に一致ならK=0のみ）。K≤10^6。

いずれの操作列もQの整数冪であり、指数は±1歩の整数直線上の歩行。0から左右に最初にSへ着く距離をK回以内だけ計算する。初到達するにはその距離d以上かつK−d偶数が必要。余剰の2歩往復を許される側は、両側の距離が共に1かつK>1の場合を除き常にある。片側ずつ最初の一致を求めて判定する。時間 $O(NK)$、空間 $O(N)$。[CF251 B](https://codeforces.com/problemset/problem/251/B)。

<a id="all-position-pair-swaps-once-return-plan"></a>

## 全位置対交換を1回ずつ行い恒等へ戻る構成

長さNの任意列に対して全2位置対(i,j)の交換をそれぞれちょうど1回する順序で、全位置が元に戻るようにできるかを求める。

`all_pair_swaps_return_plan(n)`：全交換順序または nullopt。N≤4000。

全交換数N(N−1)/2が偶数でなければ恒等に戻れないので、N mod 4 が0か1の場合だけ可能。4位置ごとの組を作り、組内は固定6手、余り1位置があれば各組と余りで固定10手（5頂点全辺）を用いる。異なる4組間は全相手を循環offset 0,1,3,2の順で4回完全マッチングする。各組内の局所計画と組間の16交換はいずれも恒等に戻り、全ての辺を過不足なく覆う。時間・出力空間 $O(N^2)$。[CF804 E](https://codeforces.com/problemset/problem/804/E)。
