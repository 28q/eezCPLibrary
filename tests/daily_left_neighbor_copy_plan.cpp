#include "../daily/algorithm/LeftNeighborCopyPlan.hpp"
#include <cassert>
#include <iostream>
#include <map>
#include <numeric>
#include <queue>
#include <random>
#include <string>
#include <vector>
using namespace eez::daily;
using V=std::vector<int>;
using S=std::size_t;

// Directed BFS of physical value sequences. The oracle neither tags origins
// nor uses monotonicity, a greedy matcher, or the compressed-sweep proof.
std::map<V,int> bfs(const V& p) {
    std::map<V,int>d{{p,0}};std::queue<V> q;q.push(p);
    while(!q.empty()) {
        auto a=q.front();q.pop();int nd=d.at(a)+1;
        for(S i=1;i<a.size();++i) if(a[i]!=a[i-1]) {
            auto b=a;b[i]=b[i-1];
            if(d.emplace(b,nd).second)q.push(b);
        }
    }
    return d;
}
void replay(V p,const V& q,const LeftNeighborCopyPlan& h) {
    std::uint64_t count=0;S prev=p.size(),last=p.size();
    for(auto s:h.sweeps) {
        assert(s.source<prev && s.last<last && s.source<s.last && s.last<p.size());
        prev=s.source;last=s.last;
    }
    h.for_each_copy([&](S i){assert(i>0 && i<p.size() && p[i]!=p[i-1]);p[i]=p[i-1];++count;});
    assert(count==h.count && p==q);
}
// A second, deliberately slower oracle enumerates every admissible origin at
// each position. Continue the previous origin for cost 1, or start using a
// higher original index k and pay the whole distance i-k to reach this cell.
int origin_dp(const V& p,const V& q) {
    if(p.empty())return 0;
    constexpr int inf=1000000;std::vector<int> d(p.size(),inf);
    if(p[0]==q[0])d[0]=0;
    for(S i=1;i<p.size();++i) {
        std::vector<int> e(p.size(),inf);int earlier=inf;
        for(S k=0;k<=i;++k){
            if(p[k]==q[i])e[k]=std::min(d[k]+1,earlier+int(i-k));
            earlier=std::min(earlier,d[k]);
        }
        d.swap(e);
    }
    return std::min(inf,*std::min_element(d.begin(),d.end()));
}
int main() {
    S pairs=0,witnesses=0;
    for(int k:{2,3})for(int n=0,m=1;n<=(k==2?8:6);++n,m*=k) {
        std::vector<V> words(m,V(n));
        for(int v=0;v<m;++v){int t=v;for(int j=0;j<n;++j){words[v][j]=t%k;t/=k;}}
        for(auto& p:words) {
            auto d=bfs(p);
            for(auto& q:words) {
                auto it=d.find(q);bool ok=it!=d.end();++pairs;
                assert(left_neighbor_copy_reachable(p,q)==ok);
                auto count=left_neighbor_copy_count(p,q);auto h=left_neighbor_copy_plan(p,q);
                assert(bool(count)==ok && bool(h)==ok);if(!ok)continue;
                ++witnesses;assert(*count==std::uint64_t(it->second) && h->count==*count);replay(p,q,*h);
            }
        }
    }
    {
        V p{0,1,0,0},q{0,0,0,1};
        auto h=left_neighbor_copy_plan(p,q);assert(h && h->count==4);replay(p,q,*h);
        assert(!left_neighbor_copy_count(q,p) && !left_neighbor_copy_plan(V{},p));
        auto eq=[](char x,char y){return (x|32)==(y|32);};
        assert(left_neighbor_copy_count(std::string("aBaA"),std::string("AaaB"),eq)==4);
    }
    {
        std::mt19937 rng(2113);
        for(int trial=0;trial<1500;++trial) {
            const S n=1+rng()%80;V a(n),b;
            for(auto& x:a)x=int(rng()%5);
            b=a;
            if(trial%3) {
                for(S k=0;k<10*n && n>1;++k) {S i=1+rng()%(n-1);b[i]=b[i-1];}
            } else {
                for(auto& x:b)x=int(rng()%5);
            }
            auto w=left_neighbor_copy_plan(a,b);int exact=origin_dp(a,b);
            assert(bool(w)==(exact<1000000));
            if(w){assert(w->count==std::uint64_t(exact));replay(a,b,*w);}
        }
    }
    {
        // N=200k distinct input with quadratic optimal expansion. Check range
        // writes backwards by assigning only still-unpainted positions (DSU).
        constexpr S n=200000,h=n/2;
        V p(n),q(n),actual(n);std::iota(p.begin(),p.end(),0);
        for(S i=h;i<n;++i)q[i]=int(i-h+1);
        auto w=left_neighbor_copy_plan(p,q);
        assert(w && w->count==std::uint64_t(h)*h-1 && w->sweeps.size()==h+1);
        std::vector<S> next(n+1);std::iota(next.begin(),next.end(),0);actual=p;
        auto find=[&](S i){
            while(next[i]!=i){next[i]=next[next[i]];i=next[i];}
            return i;
        };
        S prev=n;for(auto s:w->sweeps) {assert(s.source<prev);prev=s.source;}
        for(auto it=w->sweeps.rbegin();it!=w->sweeps.rend();++it) {
            for(S i=find(it->source+1);i<=it->last;i=find(i)) {
                actual[i]=p[it->source];next[i]=find(i+1);
            }
        }
        assert(actual==q);
    }
    std::cout<<pairs<<" directed BFS pairs, "<<witnesses<<" shortest schedules replayed, "
             <<"1500 origin-DP controls; 200k compressed 9999999999 writes verified\n";
}
