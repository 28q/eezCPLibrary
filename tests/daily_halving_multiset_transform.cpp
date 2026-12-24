#include "../daily/algorithm/HalvingMultisetTransform.hpp"
#include <algorithm>
#include <cassert>
#include <cstdint>
#include <iostream>
#include <limits>
#include <map>
#include <numeric>
#include <optional>
#include <queue>
#include <random>
#include <vector>

using U=std::uint64_t;
using V=std::vector<U>;
using namespace eez::daily;
static void check(const V& a,const V& b,std::optional<U> ans){
    auto w=halving_multiset_plan(a,b);
    assert(halving_multiset_can_transform(a,b)==ans.has_value());
    assert(halving_multiset_min_operations(a,b)==ans);
    assert(w.has_value()==ans.has_value());
    if(!w)return;
    assert(w->operations==*ans && w->by_source.size()==a.size());
    std::vector<bool> used(b.size());
    U sum=0;
    for(std::size_t i=0;i<a.size();++i){
        auto [j,k]=w->by_source[i]; assert(j<b.size()&&!used[j]&&k<=64);used[j]=true;
        U v=a[i];sum+=k;while(k!=0){v/=2;--k;}assert(v==b[j]);
    }
    assert(sum==*ans);
}
static void generate(std::vector<V>& all,V& x,int n,U lo){
    if(n==0){all.push_back(x);return;}
    for(U v=lo;v<=8;++v){x.push_back(v);generate(all,x,n-1,v);x.pop_back();}
}
static std::optional<U> permutation_ref(const V& a,const V& b){
    std::vector<std::size_t> perm(a.size());std::iota(perm.begin(),perm.end(),std::size_t{0});
    do{
        U total=0;bool ok=true;
        for(std::size_t i=0;i<a.size();++i){
            U v=a[i],w=b[perm[i]];while(v>w){v/=2;++total;}
            if(v!=w){ok=false;break;}
        }
        if(ok)return total;
    }while(std::next_permutation(perm.begin(),perm.end()));
    return std::nullopt;
}
int main(){
    std::size_t pairs=0;std::mt19937_64 rng(91427);
    for(int n=0;n<=4;++n){
        std::vector<V> all;V buf;generate(all,buf,n,0);
        std::map<V,int> id;
        for(std::size_t i=0;i<all.size();++i)id.emplace(all[i],static_cast<int>(i));
        for(std::size_t s=0;s<all.size();++s){
            std::vector<int> dist(all.size(),-1);std::queue<int> q;q.push(static_cast<int>(s));dist[s]=0;
            while(!q.empty()){
                int v=q.front();q.pop();
                for(int j=0;j<n;++j) {
                    V z=all[v];z[j]/=2;std::sort(z.begin(),z.end());int h=id.at(z);
                    if(dist[h]==-1){dist[h]=dist[v]+1;q.push(h);}
                }
            }
            for(std::size_t i=0;i<all.size();++i){
                auto x=all[s],y=all[i];std::shuffle(x.begin(),x.end(),rng);std::shuffle(y.begin(),y.end(),rng);
                check(x,y,dist[i]<0?std::nullopt:std::optional<U>(dist[i]));++pairs;
            }
        }
    }
    assert(pairs==274357);
    for(int rep=0;rep<1500;++rep){
        const std::size_t n=1+rng()%6;V x(n),y(n);
        for(std::size_t i=0;i<n;++i){
            x[i]=rng(); if(rep%3==0)x[i]=rng()%4; if(rep%5==0)x[i]=U{1}<<(rng()%64);
            y[i]=x[i];for(int k=static_cast<int>(rng()%65);k>0;--k)y[i]/=2;
        }
        if(rep%4==0)y[rng()%n]^=rng();
        std::shuffle(y.begin(),y.end(),rng);
        check(x,y,permutation_ref(x,y));
    }
    const U max=std::numeric_limits<U>::max();
    check({0,max,U{1}<<63},{0,0,1},127);
    check({0,1,2},{0,0},std::nullopt);check({4,5},{2,3},std::nullopt);
    V large(200000,max), q(large.size(),0);check(large,q,64*U{200000});
    std::cout<<pairs<<" multiset-BFS comparisons, 1500 full-width permutation tests, 200k fixture\n";
}
