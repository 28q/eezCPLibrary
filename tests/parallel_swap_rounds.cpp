#include "../daily/algorithm/ParallelSwapRounds.hpp"
#include <algorithm>
#include <cassert>
#include <iostream>
#include <map>
#include <numeric>
#include <queue>
#include <string>
using T=eez::daily::ParallelSwapRounds;
using S=std::size_t;
using V=std::vector<int>;
using R=T::Round;

// All matchings of the complete graph, including the empty one. No use of
// reciprocal mismatch counts, cycles, or reflection factorization.
std::vector<R> matchings(S n) {
    std::vector<R> out;R r;std::vector<char> used(n);
    auto dfs=[&](auto&& self,S i)->void {
        while(i<n && used[i])++i;
        if(i==n){out.push_back(r);return;}
        self(self,i+1); // leave i fixed
        for(S j=i+1;j<n;++j)if(!used[j]) {
            used[j]=true;r.emplace_back(i,j);self(self,i+1);r.pop_back();used[j]=false;
        }
    };
    dfs(dfs,0);return out;
}
std::map<V,int> bfs(const V& p,const std::vector<R>& rules) {
    std::map<V,int> d{{p,0}};std::queue<V> todo;todo.push(p);
    while(!todo.empty()) {
        auto a=todo.front();todo.pop();int h=d.at(a)+1;
        for(const auto& r:rules) {
            auto b=a;for(auto [i,j]:r)std::swap(b[i],b[j]);
            if(d.emplace(b,h).second)todo.push(b);
        }
    }
    return d;
}
void replay(V p,const V& q,const T& t) {
    S count=0;
    for(const auto& r:t.rounds) {
        assert(!r.empty());std::vector<char> used(p.size());
        for(auto [i,j]:r) {
            assert(i<p.size() && j<p.size() && i!=j && !used[i] && !used[j]);
            used[i]=used[j]=true;std::swap(p[i],p[j]);++count;
        }
    }
    assert(p==q && count==t.swap_count());
}
int main() {
    S pairs=0,plans=0,perms=0;
    for(int n=0,m=1;n<=6;++n,m*=3) {
        auto rules=matchings(n);std::vector<V> words(m,V(n));
        for(int u=0;u<m;++u){int k=u;for(int i=0;i<n;++i){words[u][i]=k%3;k/=3;}}
        for(auto& p:words) {
            auto d=bfs(p,rules);
            for(auto& q:words) {
                ++pairs;auto it=d.find(q);auto t=T::solve(p,q);assert(bool(t)==(it!=d.end()));
                if(!t)continue;
                assert(t->rounds.size()==S(it->second));replay(p,q,*t);++plans;
            }
        }
    }
    for(int n=0;n<=7;++n) {
        V p(n);std::iota(p.begin(),p.end(),0);auto rules=matchings(n),single=rules;
        std::erase_if(single,[](const R& a){return a.size()!=1;});
        const auto d=bfs(p,rules),seq=bfs(p,single);V q=p;
        do {
            std::vector<S> ids(q.begin(),q.end());auto t=T::from_permutation(ids);
            ++perms;assert(t && t->rounds.size()==S(d.at(q)) && t->swap_count()==S(seq.at(q)));
            replay(p,q,*t);
        }while(std::next_permutation(q.begin(),q.end()));
    }
    assert(!T::from_permutation({0,0}) && !T::from_permutation({2,1}));
    assert(!T::solve(V{2},V{}) && !T::solve(V{0,0,1},V{0,1,1}));
    auto s=T::solve(std::string("aBc"),std::string("CAb"),[](char a,char b){return (a|32)<(b|32);});
    assert(s && s->rounds.size()==2);
    constexpr S n=200000;
    V p(n);std::iota(p.begin(),p.end(),0);auto q=p;std::rotate(q.begin(),q.begin()+1,q.end());
    auto t=T::solve(p,q);assert(t && t->rounds.size()==2 && t->swap_count()==n-1);replay(p,q,*t);
    for(S i=0;i<n;++i){p[i]=int(i%2);q[i]=1-p[i];}
    auto h=T::solve(p,q);assert(h && h->rounds.size()==1 && h->swap_count()==n/2);replay(p,q,*h);
    std::cout<<pairs<<" BFS word pairs, "<<plans<<" complete schedules; "<<perms<<" permutation round and swap optimality checks; N=200000 passed\n";
}
