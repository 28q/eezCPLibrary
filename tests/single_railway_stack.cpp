#include "../daily/algorithm/SingleRailwayStack.hpp"
#include <algorithm>
#include <cassert>
#include <cstdint>
#include <iostream>
#include <limits>
#include <map>
#include <numeric>
#include <string>
#include <vector>
using T=eez::daily::SingleRailwayStack;
using S=std::size_t;
using V=std::vector<int>;
struct Exact {S best=std::numeric_limits<S>::max();std::uint64_t ways=0;};

// Enumerate *operations*, not decompositions of output intervals. Different
// physical schedules producing the same value sequence accumulate separately.
std::map<V,Exact> oracle(const V& p) {
    std::map<V,Exact> r;V st,q;
    auto dfs=[&](auto&& self,S i,S h)->void {
        if(q.size()==p.size()){auto& e=r[q];++e.ways;e.best=std::min(e.best,h);return;}
        if(i<p.size()){st.push_back(p[i]);self(self,i+1,std::max(h,st.size()));st.pop_back();}
        if(!st.empty()) {
            int v=st.back();st.pop_back();q.push_back(v);self(self,i,h);q.pop_back();st.push_back(v);
        }
    };
    dfs(dfs,0,0);return r;
}
void replay(const V& p,const V& q,const T::Result& w) {
    std::vector<S> st;V out;S next=0,high=0;
    for(auto [op,id]:w.witness) {
        if(op==T::Action::push) {assert(next<p.size() && next==id);++next;st.push_back(id);high=std::max(high,st.size());}
        else {assert(!st.empty() && st.back()==id);st.pop_back();out.push_back(p[id]);}
    }
    assert(out==q && st.empty() && next==p.size() && high==w.witness_peak && w.witness.size()==2*p.size());
}
int main() {
    S pairs=0,good=0,perms=0;
    for(int alphabet:{2,3}) for(int n=0,m=1;n<=(alphabet==2?7:5);++n,m*=alphabet) {
        std::vector<V> words(m,V(n));
        for(int u=0;u<m;++u) {int k=u;for(int j=0;j<n;++j){words[u][j]=k%alphabet;k/=alphabet;}}
        for(int u=0;u<m;++u) {
            auto e=oracle(words[u]);
            for(int v=0;v<m;++v) {
                const std::uint32_t mods[]={1,7,1000,std::numeric_limits<std::uint32_t>::max()};
                const auto mod=mods[(3*u+v)%4];
                ++pairs;auto it=e.find(words[v]);auto w=T::solve(words[u],words[v],mod);
                if(it==e.end()){assert(w.state==T::State::infeasible && w.count_mod==0 && !w.min_peak && w.fits_capacity(n)==false);continue;}
                ++good;assert(w.state==T::State::feasible && w.min_peak==it->second.best);
                assert(w.count_mod==it->second.ways%mod && w.witness_peak==*w.min_peak);
                for(int h=0;h<=n;++h)assert(w.fits_capacity(h)==(S(h)>=it->second.best));
                replay(words[u],words[v],w);
            }
        }
    }
    for(int n=0;n<=7;++n) {
        V p(n);std::iota(p.begin(),p.end(),0);auto e=oracle(p);V q=p;
        do {
            ++perms;std::vector<S> ids(q.begin(),q.end());auto w=T::from_permutation(ids);
            auto it=e.find(q);
            if(it==e.end())assert(w.state==T::State::infeasible);
            else {assert(it->second.ways==1 && w.count_mod==1 && w.min_peak==it->second.best);replay(p,q,w);}
        }while(std::next_permutation(q.begin(),q.end()));
    }
    {
        V a{0,1,0,2},b{0,2,1,0};
        auto exact=T::solve(a,b);assert(exact.state==T::State::feasible);replay(a,b,exact);
        auto lim=T::solve(a,b,17,3);assert(lim.state==T::State::unknown && !lim.count_mod && !lim.min_peak && !lim.fits_capacity(4));
        V z{0,1,0,1},q{1,0,0,1};auto g=T::solve(z,q,17,1);
        assert(g.state==T::State::feasible && !g.count_mod && !g.min_peak && g.fits_capacity(4)==true && !g.fits_capacity(1));
        replay(z,q,g);
        assert(T::solve(V{0,0},V{0,1},7,0).state==T::State::infeasible);
        assert(T::solve(V{0},V{0,1}).state==T::State::infeasible);
        assert(T::from_permutation({0,0}).state==T::State::infeasible && T::from_permutation({1}).state==T::State::infeasible);
        bool err=false;try{(void)T::from_permutation({},0);}catch(const std::invalid_argument&){err=true;}assert(err);
        auto custom=T::solve(std::string("aBA"),std::string("baA"),17,96,[](char a,char b){return (a|32)<(b|32);});
        assert(custom.state==T::State::feasible);
    }
    {
        constexpr S n=T::max_duplicate_length;constexpr std::uint32_t mod=std::numeric_limits<std::uint32_t>::max();
        std::vector<std::uint64_t> catalan(n+1);catalan[0]=1;
        for(S i=1;i<=n;++i)for(S j=0;j<i;++j)catalan[i]=(catalan[i]+catalan[j]*catalan[i-j-1])%mod;
        V a(n,4);auto w=T::solve(a,a,mod,n);assert(w.count_mod==catalan.back() && w.min_peak==1);replay(a,a,w);
        a.push_back(4);auto big=T::solve(a,a,mod,std::numeric_limits<S>::max());
        assert(!big.count_mod && big.min_peak==1 && big.state==T::State::feasible);replay(a,a,big);
        std::vector<S> q(200000);std::iota(q.rbegin(),q.rend(),0);
        auto rev=T::from_permutation(q);assert(rev.count_mod==1 && rev.min_peak==q.size() && rev.witness.size()==2*q.size());
    }
    std::cout<<pairs<<" word pairs; "<<good<<" optimal witnesses; "<<perms<<" permutation cases; duplicate cap and N=200000 passed\n";
}
