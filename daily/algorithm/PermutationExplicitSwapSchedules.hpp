// https://28q.github.io/eezCPLibrary/daily/algorithm/PermutationExplicitSwapSchedules.hpp.html
// https://github.com/28q/eezCPLibrary/blob/main/daily/algorithm/PermutationExplicitSwapSchedules.hpp
#pragma once
#include "detail/PermutationInput.hpp"
#include <algorithm>
#include <array>
#include <cstdint>
#include <numeric>
#include <optional>
#include <queue>
namespace eez::daily::arrangement {
namespace reversal_plan_detail {
class IndexSplay {
    struct Node{int left{},right{},parent{},size=1;bool rev=false;};std::vector<Node> a_;int root_=0;
    int size(int x)const{return x?a_[x].size:0;}
    void pull(int x){a_[x].size=1+size(a_[x].left)+size(a_[x].right);}
    void reverse(int x){if(x){std::swap(a_[x].left,a_[x].right);a_[x].rev^=true;}}
    void push(int x){if(x&&a_[x].rev){reverse(a_[x].left);reverse(a_[x].right);a_[x].rev=false;}}
    void rotate(int x){
        int y=a_[x].parent,p=a_[y].parent;bool right=x==a_[y].right;int z=right?a_[x].left:a_[x].right;
        if(right){a_[y].right=z;a_[x].left=y;}else{a_[y].left=z;a_[x].right=y;}
        if(z)a_[z].parent=y;
        a_[y].parent=x;a_[x].parent=p;if(p){if(a_[p].left==y)a_[p].left=x;else a_[p].right=x;}pull(y);pull(x);
    }
    void splay(int x){
        std::vector<int> path;for(int y=x;y;y=a_[y].parent)path.push_back(y);for(auto it=path.rbegin();it!=path.rend();++it)push(*it);
        while(a_[x].parent){int y=a_[x].parent,p=a_[y].parent;if(p){bool s=(a_[p].left==y)==(a_[y].left==x);rotate(s?y:x);}rotate(x);}
        root_=x;
    }
    int kth(int k){int x=root_;for(;;){push(x);int l=size(a_[x].left);if(k==l){splay(x);return x;}if(k<l)x=a_[x].left;else{k-=l+1;x=a_[x].right;}}}
    int build(const std::vector<int>& p,int l,int r,int parent){
        if(l==r)return 0;
        int m=(l+r)/2,x=p[m]+1;a_[x].parent=parent;a_[x].left=build(p,l,m,x);a_[x].right=build(p,m+1,r,x);pull(x);return x;
    }
    std::pair<int,int> split(int x,int k){
        if(!k)return {0,x};
        if(k==size(x))return {x,0};
        root_=x;int r=kth(k),l=a_[r].left;a_[r].left=0;a_[l].parent=0;pull(r);return {l,r};
    }
    int join(int l,int r){if(!l)return r;if(!r)return l;root_=l;kth(size(l)-1);a_[root_].right=r;a_[r].parent=root_;pull(root_);return root_;}
public:
    explicit IndexSplay(const std::vector<int>& p):a_(p.size()+1){root_=build(p,0,int(p.size()),0);}
    int pos(int value){splay(value+1);return size(a_[root_].left);}
    void rev(int l,int r){auto [a,b]=split(root_,l);auto [c,d]=split(b,r-l);reverse(c);root_=join(join(a,c),d);}
};
}
inline std::vector<Interval> bounded_reversal_sort_plan(const std::vector<int>& p){
    detail::permutation(p);int n=int(p.size());reversal_plan_detail::IndexSplay tree(p);std::vector<Interval> plan;
    for(int i=0;i<n;++i){int j=tree.pos(i);if(j>i){plan.emplace_back(i,j+1);tree.rev(i,j+1);}}
    return plan;
}
// Given unordered edges of a minimal unrestricted sorting-swap plan.
inline std::optional<std::vector<int>> order_forest_swaps_to_sort(const std::vector<int>& p,const std::vector<Swap>& edges){
    detail::permutation(p);int n=int(p.size()),m=detail::size(edges.size());if(m>=std::max(1,n))return std::nullopt;
    std::vector<std::vector<std::pair<int,int>>> g(n),constraints(m);std::vector<int> parent(n,-1),dep(n),group(n,-1),pe(n,-1),usage(m),indeg(m);
    for(int i=0;i<m;++i){auto[x,y]=edges[i];if(x<0||y<0||x>=n||y>=n||x==y)return std::nullopt;g[x].emplace_back(y,i);g[y].emplace_back(x,i);}
    for(int s=0;s<n;++s)if(group[s]<0){std::vector<int> q{s};group[s]=s;
        for(std::size_t i=0;i<q.size();++i){int u=q[i];for(auto[v,e]:g[u])if(e!=pe[u]){
            if(group[v]>=0)return std::nullopt;
            group[v]=s;parent[v]=u;pe[v]=e;dep[v]=dep[u]+1;q.push_back(v);
        }}
    }
    int total=0;
    for(int i=0;i<n;++i){int u=i,v=p[i];if(group[u]!=group[v])return std::nullopt;std::vector<int> l,r;
        auto step=[&](int& x,std::vector<int>& path){int e=pe[x];path.push_back(e);x=parent[x];++usage[e];++total;};
        while(u!=v){if(dep[u]>=dep[v])step(u,l);else step(v,r);if(total>2*m)return std::nullopt;}
        l.insert(l.end(),r.rbegin(),r.rend());for(std::size_t j=1;j<l.size();++j){constraints[l[j-1]].emplace_back(l[j],0);++indeg[l[j]];}
    }
    for(int c:usage)if(c!=2)return std::nullopt;
    std::queue<int> q;for(int i=0;i<m;++i)if(!indeg[i])q.push(i);std::vector<int> plan;auto a=p;
    while(!q.empty()){int e=q.front();q.pop();plan.push_back(e);auto[x,y]=edges[e];std::swap(a[x],a[y]);for(auto[v,w]:constraints[e]){(void)w;if(!--indeg[v])q.push(v);}}
    if(int(plan.size())!=m||!std::is_sorted(a.begin(),a.end()))return std::nullopt;
    return plan;
}
inline std::optional<std::vector<Swap>> all_pair_swaps_return_plan(int n){
    if(n<1||n>4000)throw std::invalid_argument("all-pair output limit");
    if(n%4==2||n%4==3)return std::nullopt;
    std::vector<Swap> plan;const std::array<Swap,6> q4{Swap{0,1},{0,2},{1,3},{0,3},{1,2},{2,3}};
    const std::array<Swap,10>q5{Swap{0,1},{0,2},{0,3},{1,2},{1,4},{2,4},{0,4},{2,3},{1,3},{3,4}};
    for(int i=0;i+3<n;i+=4){
        if(n%4)for(auto[x,y]:q5)plan.emplace_back(i+x,y==4?n-1:i+y);
        else for(auto[x,y]:q4)plan.emplace_back(i+x,i+y);
        for(int j=i+4;j+3<n;j+=4)for(int shift:{0,1,3,2})for(int a=0;a<4;++a)plan.emplace_back(i+a,j+(a+shift)%4);
    }
    return plan;
}
// q or inverse-q composition per move, target first reached exactly K.
inline bool first_hit_under_permutation_or_inverse(const std::vector<int>& q,const std::vector<int>& target,int k){
    detail::permutation(q);detail::permutation(target);int n=int(q.size());if(target.size()!=q.size()||k<0||k>1000000)throw std::invalid_argument("first-hit power input");
    std::vector<int> id(n);std::iota(id.begin(),id.end(),0);if(target==id)return k==0;
    std::vector<int> f=id,g=id,iq(n);for(int i=0;i<n;++i)iq[q[i]]=i;int R=-1,L=-1;
    for(int t=1;t<=k&&(R<0||L<0);++t){
        if(R<0){for(int&x:f)x=q[x];if(f==target)R=t;}
        if(L<0){for(int&x:g)x=iq[x];if(g==target)L=t;}
    }
    auto possible=[&](int d,int opposite){return d>=0&&k>=d&&(k-d)%2==0&&(k==d||d>1||opposite!=1);};
    return possible(R,L)||possible(L,R);
}
// Explicit code: smallest unmarked j with p[i]<p[j], then mark j; -1 if none.
inline std::optional<std::vector<int>> permutation_from_greedy_unused_larger_code(const std::vector<int>& code){
    int n=detail::size(code.size());if(n>200000)throw std::length_error("persistent comparison code size");if(!n)return std::vector<int>{};
    struct Node{int l=-1,r=-1;std::vector<int> to;int in=0;};std::vector<Node> nodes(n);
    auto edge=[&](int u,int v){nodes[u].to.push_back(v);++nodes[v].in;};
    auto make=[&](int l,int r){int x=int(nodes.size());nodes.push_back({l,r,{},0});if(l>=0)edge(l,x);if(r>=0)edge(r,x);return x;};
    auto build=[&](auto&& self,int l,int r)->int{if(r-l==1)return l;int m=(l+r)/2;int a=self(self,l,m),b=self(self,m,r);return make(a,b);};
    auto erase=[&](auto&& self,int u,int l,int r,int i)->int{if(r-l==1)return -1;int mid=(l+r)/2,a=nodes[u].l,b=nodes[u].r;if(i<mid)a=self(self,a,l,mid,i);else b=self(self,b,mid,r,i);return a<0&&b<0?-1:make(a,b);};
    auto lower=[&](auto&& self,int u,int l,int r,int a,int b,int x)->void{if(u<0||b<=l||r<=a)return;if(a<=l&&r<=b){edge(u,x);return;}int m=(l+r)/2;self(self,nodes[u].l,l,m,a,b,x);self(self,nodes[u].r,m,r,a,b,x);};
    int root=build(build,0,n);std::vector<char> marked(n);
    for(int i=0;i<n;++i){int j=code[i];if(j<-1||j>=n||j==i||(j>=0&&marked[j]))return std::nullopt;int lim=j<0?n:j;
        lower(lower,root,0,n,0,std::min(i,lim),i);if(i+1<lim)lower(lower,root,0,n,i+1,lim,i);
        if(j>=0){edge(i,j);marked[j]=1;root=erase(erase,root,0,n,j);}
    }
    std::queue<int> q;for(int i=0;i<int(nodes.size());++i)if(!nodes[i].in)q.push(i);std::vector<int> p(n);int rank=0,seen=0;
    while(!q.empty()){int u=q.front();q.pop();++seen;if(u<n)p[u]=rank++;for(int v:nodes[u].to)if(!--nodes[v].in)q.push(v);}
    if(seen!=int(nodes.size()))return std::nullopt;
    return p;
}
}
