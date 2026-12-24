#include "daily/algorithm/PlateauUnitGrowth.hpp"
#include "daily/algorithm/RightHalfCopyUniform.hpp"
#include "daily/algorithm/SeededEnergyExpansion.hpp"
#include "daily/algorithm/ComplementPairErasure.hpp"
#include "daily/algorithm/MenorahExceptOneFlips.hpp"
#include "daily/algorithm/EqualEndpointBlockErasure.hpp"
#include "daily/algorithm/MedianTripleContraction.hpp"
#include "daily/algorithm/PositiveComponentPeeling.hpp"
#include "daily/algorithm/SharedBitFloorHalving.hpp"
#include "daily/algorithm/NeighborSplashReduction.hpp"
#include <algorithm>
#include <cassert>
#include <iostream>
#include <map>
#include <numeric>
#include <queue>
#include <vector>
using V=std::vector<int>;
using namespace eez::daily;
int cases=0;
auto words(int n,int k){
    std::vector<V> w(1);
    for(int i=0;i<n;++i){std::vector<V> s;for(const auto& v:w)for(int x=0;x<k;++x){auto y=v;y.push_back(x);s.push_back(y);}s.swap(w);}
    return w;
}
template<class F> auto bfs(const V& p,F moves){
    std::map<V,int> d;std::queue<V> queue;d[p]=0;queue.push(p);
    while(!queue.empty()){const auto v=queue.front();queue.pop();moves(v,[&](const V& y){
        if(d.try_emplace(y,d[v]+1).second)queue.push(y);
    });}
    return d;
}
int cost(const std::map<V,int>& d,const V& q){const auto it=d.find(q);return it==d.end()?-1:it->second;}
int main(){
    for(int n=0;n<=5;++n){const auto all=words(n,3);for(const auto& p:all){
        const auto d=bfs(p,[&](const V& v,auto put){for(int l=0;l<n;){
            int r=l+1;while(r<n && v[r]==v[l])++r;
            if(v[l]<2){auto y=v;for(int i=l;i<r;++i)++y[i];put(y);}l=r;
        }});
        const auto e=bfs(p,[&](const V& v,auto put){for(int l=0;l<n;){
            if(!v[l]){++l;continue;}int r=l+1;while(r<n && v[r])++r;
            const int h=*std::min_element(v.begin()+l,v.begin()+r);auto y=v;
            for(int i=l;i<r;++i){y[i]-=h;}put(y);l=r;
        }});
        for(const auto& q:all){
            const auto a=plateau_unit_growth(p,q);assert((a?int(*a):-1)==cost(d,q));
            const auto b=positive_component_peeling(p,q);assert((b?int(b->size()):-1)==cost(e,q));
            if(b){auto y=p;for(auto [l,r,h]:*b){assert((l==0 || y[l-1]==0) && (r==y.size() || y[r]==0));
                assert(*std::min_element(y.begin()+int(l),y.begin()+int(r))==h && h>0);
                for(auto i=l;i<r;++i)y[i]-=h;
            }assert(y==q);}cases+=2;
        }
    }}
    for(int n=0;n<=8;++n){const auto all=words(n,2);for(const auto& p:all){
        const auto e=bfs(p,[&](const V& v,auto put){for(int i=0;i<n;++i)if(v[i]){
            auto y=v;for(int j=0;j<n;++j)if(j!=i)y[j]^=1;put(y);
        }});
        const auto d=bfs(p,[&](const V& v,auto put){for(int l=0;l<n;++l)for(int k=1;l+2*k<=n;++k){
            auto y=v;std::copy_n(v.begin()+l+k,k,y.begin()+l);put(y);
        }});
        for(int x=0;x<2;++x){auto a=right_half_copy_uniform(p,x);
            assert((a?int(a->size()):-1)==cost(d,V(n,x)));
            if(a){auto y=p;for(auto [l,k]:*a){assert(k>0 && l+2*k<=y.size());for(auto i=l;i<l+k;++i)y[i]=y[i+k];}assert(y==V(n,x));}++cases;}
        for(const auto& q:all){auto a=menorah_except_one_flips(p,q);assert((a?int(a->size()):-1)==cost(e,q));
            if(a){auto y=p;for(auto i:*a){assert(y[i]);for(int j=0;j<n;++j)if(i!=std::size_t(j))y[j]^=1;}assert(y==q);}++cases;}
    }}
    for(int n=1;n<=7;++n)for(auto p:words(n,3)){
        for(int& x:p)x=(x-1)*2;
        for(int s=0;s<n;++s)for(int initial:{0,3}){
            auto search=[&](auto&& self,int l,int r,int h)->bool{
                if(l==0 && r==n)return true;
                return (l>0 && h+p[l-1]>=0 && self(self,l-1,r,h+p[l-1])) ||
                       (r<n && h+p[r]>=0 && self(self,l,r+1,h+p[r]));
            };
            auto a=seeded_energy_expansion(p,s,0,n,initial);assert(bool(a)==search(search,s,s+1,initial));
            if(a){int l=s,r=s,h=initial;for(int i:*a){assert(i==l-1 || i==r+1);l=std::min(l,i);r=std::max(r,i);
                h+=p[i];assert(h>=0);}assert(l==0 && r==n-1);}++cases;
        }
    }
    for(int n=0;n<=5;++n){
        std::vector<V> targets;for(int m=0;m<=n;++m){auto extra=words(m,3);targets.insert(targets.end(),extra.begin(),extra.end());}
        for(const auto& p:words(n,3)){
            auto c=bfs(p,[&](const V& v,auto put){for(int i=1;i<int(v.size());++i)if(v[i]+v[i-1]==2){
                auto y=v;y.erase(y.begin()+i-1,y.begin()+i+1);put(y);
            }});
            auto e=bfs(p,[&](const V& v,auto put){for(int i=0;i<int(v.size());++i)for(int j=i;j<int(v.size());++j)if(v[i]==v[j]){
                auto y=v;y.erase(y.begin()+i,y.begin()+j+1);put(y);
            }});
            auto med=bfs(p,[&](const V& v,auto put){for(int i=0;i+2<int(v.size());++i){
                auto y=v;V three{v[i],v[i+1],v[i+2]};std::sort(three.begin(),three.end());y[i]=three[1];
                y.erase(y.begin()+i+1,y.begin()+i+3);put(y);
            }});
            for(auto& q:targets){
                auto a=complement_pair_erasure(p,q,2);assert((a?int(a->size()):-1)==cost(c,q));
                if(a){V ids(n);std::iota(ids.begin(),ids.end(),0);
                    for(auto [i,j]:*a){auto k=std::find(ids.begin(),ids.end(),int(i));
                        assert(k!=ids.end() && k+1!=ids.end() && k[1]==int(j) && p[i]+p[j]==2);ids.erase(k,k+2);}
                    V y;for(int i:ids)y.push_back(p[i]);assert(y==q);}
                auto b=equal_endpoint_block_erasure(p,q);assert((b?int(b->size()):-1)==cost(e,q));
                if(b){V y;std::size_t pos=0;for(auto [l,r]:*b){assert(l>=pos && l<r && r<=p.size() && p[l]==p[r-1]);
                    while(pos<l){y.push_back(p[pos]);++pos;}pos=r;}y.insert(y.end(),p.begin()+int(pos),p.end());assert(y==q);}
                auto f=median_triple_contraction(p,q);assert((f?int(f->size()):-1)==cost(med,q));
                if(f){std::map<int,int> live;for(int i=0;i<n;++i)live[i]=p[i];live[n]=-777;
                    for(auto [l,i,j,r,v]:*f){auto it=live.find(l);assert(it!=live.end());V xs{it->second};++it;
                        assert(it->first==i);xs.push_back(it->second);it=live.erase(it);
                        assert(it->first==j);xs.push_back(it->second);it=live.erase(it);assert(it->first==r);
                        std::sort(xs.begin(),xs.end());assert(xs[1]==v);live[l]=v;}
                    V y;for(auto [i,x]:live)if(i!=n)y.push_back(x);assert(y==q);}
                cases+=3;
            }
        }
    }
    for(const auto& p:words(3,6)){const auto d=bfs(p,[](const V& v,auto put){
        for(int b=0;b<2;++b){auto y=v;for(int& x:y)x=(x+b)/2;put(y);}
    });
        const std::vector<std::uint32_t> u(p.begin(),p.end());
        for(const auto& q:words(3,6)){std::vector<std::uint32_t> v(q.begin(),q.end());
            auto a=shared_bit_floor_halving(u,v);assert((a?int(a->size()):-1)==cost(d,q));
            if(a){auto y=p;for(int b:*a)for(int& x:y)x=(x+b)/2;assert(y==q);}++cases;}
    }
    for(int n=0;n<=4;++n)for(const auto& p:words(n,3))for(const auto& allowed:words(n,2))for(int a:{1,2})for(int b:{1,2}){
        auto d=bfs(p,[&](const V& v,auto put){for(int i=0;i<n;++i)if(allowed[i]){
            auto y=v;for(int j=std::max(0,i-1);j<=std::min(n-1,i+1);++j)y[j]=std::max(0,y[j]-(j==i?a:b));put(y);
        }});
        V q(n);auto plan=neighbor_splash_reduction(p,q,allowed,a,b);
        assert((plan?int(plan->moves):-1)==cost(d,q));
        if(plan){auto y=p;int count=0;for(int i=0;i<n;++i){const int z=plan->uses[i];assert(!z || allowed[i]);count+=z;
            for(int j=std::max(0,i-1);j<=std::min(n-1,i+1);++j)y[j]=std::max(0,y[j]-z*(j==i?a:b));}
            assert(count==plan->moves && y==q);}++cases;
    }
    {std::vector<std::uint32_t> p{0,UINT32_MAX},q{0,0};auto a=shared_bit_floor_halving(p,q);
        assert(a && a->size()==32);q={UINT32_MAX,UINT32_MAX};assert(!shared_bit_floor_halving(p,q));}
    assert(!menorah_except_one_flips(V{2},V{1}));
    assert(!positive_component_peeling(V{-1},V{-1}));
    assert(!seeded_energy_expansion(V{1},0,1,1,0));
    for(int t=0;t<4;++t){bool threw=false;try{
        if(t==0)(void)neighbor_splash_reduction(V{99},V{0},V{1},1,1,3);
        if(t==1)(void)median_triple_contraction(V(65),V(1));
        if(t==2)(void)equal_endpoint_block_erasure(V(5),V(4),7);
        if(t==3)(void)seeded_energy_expansion(V(50),25,0,50,0,10);
    }catch(const std::length_error&){threw=true;}assert(threw);}
    std::cout<<"range 06: "<<cases<<" independent comparisons passed\n";
}
