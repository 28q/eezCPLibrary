#include "../daily/algorithm/ValueGapSwapIndex.hpp"
#include <cassert>
#include <iostream>
#include <map>
#include <queue>
#include <random>

using I=std::int64_t;using U=std::uint64_t;using A=std::vector<I>;
using eez::daily::ValueGapSwapIndex;
static std::size_t checks=0;
static bool legal(I x,I y,U k) {
    if(x>y)std::swap(x,y);
    if(x>=0 || y<0)return static_cast<U>(y-x)<=k;
    return static_cast<U>(y)+static_cast<U>(-(x+1))+1<=k;
}
static std::map<A,int> bfs(const A& p,U k) {
    std::map<A,int> d{{p,0}};std::queue<A> que;que.push(p);
    while(!que.empty()){
        A x=que.front();que.pop();auto w=d.at(x);
        for(std::size_t i=0;i<x.size();++i)for(std::size_t j=i+1;j<x.size();++j)
            if(x[i]!=x[j] && legal(x[i],x[j],k)) {
                std::swap(x[i],x[j]);if(d.emplace(x,w+1).second)que.push(x);std::swap(x[i],x[j]);
            }
    }
    return d;
}
static void check(const ValueGapSwapIndex& idx,A p,const A& q,U k,int d){
    ++checks;assert(idx.reachable(q)==(d>=0));auto plan=idx.plan(q);assert(bool(plan)==(d>=0));
    if(!plan)return;
    U count=0;
    plan->for_each_swap([&](int i,int j){
        assert(i!=j && p.at(i)!=p.at(j) && legal(p.at(i),p.at(j),k));
        std::swap(p[i],p[j]);++count;
    });
    assert(count==plan->count() && count>=static_cast<U>(d) && p==q);
}
static std::vector<A> words(int n){
    std::vector<A> all(1);
    for(int i=0;i<n;++i) {
        std::vector<A> next;
        for(auto a:all)for(auto x:{-2,0,1}){a.push_back(x);next.push_back(a);a.pop_back();}
        all=std::move(next);
    }return all;
}
int main(){
 for(int n=0;n<=4;n++){
    auto w=words(n);
    for(const auto& p:w)for(U k:{0u,1u,2u,3u}){
        auto d=bfs(p,k);ValueGapSwapIndex idx(p,k);
        assert(idx.lexicographic()==d.begin()->first && idx.lexicographic(true)==d.rbegin()->first);
        for(const auto& q:w)check(idx,p,q,k,d.contains(q)?d.at(q):-1);
    }
 }
 std::mt19937 rng(41212);
 for(int t=0;t<700;t++){
    int n=4+rng()%5;A p(n);for(auto& x:p)x=int(rng()%8)-4;U k=rng()%6;
    auto d=bfs(p,k);ValueGapSwapIndex idx(p,k);
    assert(idx.lexicographic()==d.begin()->first && idx.lexicographic(true)==d.rbegin()->first);
    int cap=80;for(const auto& [q,l]:d){check(idx,p,q,k,l);if(!--cap)break;}
    auto q=p;std::shuffle(q.begin(),q.end(),rng);check(idx,p,q,k,d.contains(q)?d.at(q):-1);
 }
 constexpr I lo=std::numeric_limits<I>::min(),hi=std::numeric_limits<I>::max();
 for(const A& p:std::vector<A>{{lo,hi},{lo,-1,0,hi},{lo,lo+1,hi-1,hi},{lo,hi,lo,hi}}){
    for(U k:std::vector<U>{0,1,static_cast<U>(hi),U(1)<<63,~U(0)-1,~U(0)}){
        auto d=bfs(p,k);ValueGapSwapIndex idx(p,k);
        assert(idx.lexicographic()==d.begin()->first && idx.lexicographic(true)==d.rbegin()->first);
        A q=p;std::sort(q.begin(),q.end());do{check(idx,p,q,k,d.contains(q)?d.at(q):-1);}while(std::next_permutation(q.begin(),q.end()));
    }
 }
 std::vector<int> other{2,1,3};ValueGapSwapIndex z(other,3);
 assert(!z.plan(std::vector<long long>{3,2}));assert(!z.reachable(std::vector<long long>{3,0,2}));
 bool bad=false;try {(void)ValueGapSwapIndex(other,-1);}catch(const std::invalid_argument&){bad=true;}assert(bad);
 constexpr int n=200000;A p(n),q;std::iota(p.begin(),p.end(),0);q=p;std::reverse(q.begin(),q.end());
 ValueGapSwapIndex idx(p,1);auto plan=idx.plan(q);
 assert(plan && plan->count()==U(n)*(n-1)/2 && idx.lexicographic(true)==q);
 // One endpoint transposition only: shortest bridge = 2*d-1 swaps where
 // d is the shortest path in the value graph. Check using direct value BFS.
 for(int t=0;t<350;++t){
    int s=2+int(rng()%25); A a(s); for(int i=1;i<s;++i)a[i]=a[i-1]+1+int(rng()%6);
    U k=1+rng()%16; ValueGapSwapIndex ix(a,k);
    for(int i=0;i<s;++i){
        std::vector<int> d(s,-1);std::queue<int> que;d[i]=0;que.push(i);
        while(!que.empty()){int x=que.front();que.pop();
            for(int j=0;j<s;++j)if(d[j]<0 && legal(a[x],a[j],k)){d[j]=d[x]+1;que.push(j);}}
        for(int j=i+1;j<s;++j){auto target=a;std::swap(target[i],target[j]);auto pl=ix.plan(target);
            assert(bool(pl)==(d[j]>=0));if(pl)assert(pl->count()==U(2*d[j]-1));}
    }
 }
 ValueGapSwapIndex generous(p,50000);
 auto short_plan=generous.plan(q); assert(short_plan && short_plan->count()<800000);
 std::cout<<checks<<" BFS reachability/distance/witness checks, 200k plan represents "<<plan->count()<<" swaps, larger threshold "<<short_plan->count()<<" swaps\n";
}
