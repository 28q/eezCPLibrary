#include "daily/algorithm/NoncoprimeNeighborMerges.hpp"
#include "daily/algorithm/DiscreteWaterPour.hpp"
#include "daily/algorithm/PrefixMexAppendConstruction.hpp"
#include "daily/algorithm/MirrorCreaseFolding.hpp"
#include "daily/algorithm/WeightedZigzagDecrements.hpp"
#include "daily/algorithm/MaximumZeroPrefixRepairs.hpp"
#include "daily/algorithm/PivotMinimumPrefixSignFlips.hpp"
#include "daily/algorithm/PairSumGapInsertion.hpp"
#include "daily/algorithm/DequeInsertionInversionMinimum.hpp"
#include "daily/algorithm/MinimumFrontQueueRemoval.hpp"
#include <bit>
#include <array>
#include <cassert>
#include <iostream>
#include <map>
#include <set>
using V=std::vector<int>;
using namespace eez::daily;
auto words(int n,int k){std::vector<V>a(1);for(int i=0;i<n;++i){std::vector<V>b;
    for(auto& x:a){for(int y=0;y<k;++y){auto z=x;z.push_back(y);b.push_back(z);}}a.swap(b);}return a;}
template<class F> auto bfs(const V& p,F moves){
    std::map<V,int> d;std::queue<V> queue;d[p]=0;queue.push(p);
    while(!queue.empty()){const auto v=queue.front();queue.pop();moves(v,[&](const V& y){
        if(d.try_emplace(y,d[v]+1).second)queue.push(y);
    });}return d;}
auto mexes(const V& p){std::set<int>s;V q;int m=0;for(int v:p){s.insert(v);while(s.count(m))++m;q.push_back(m);}return q;}
int main(){int cases=0;
    for(int n=0;n<=5;++n)for(auto p:words(n,3)){
        for(int& x:p)x=std::array<int,3>{2,3,6}[x];
        auto d=bfs(p,[](const V& v,auto add){for(int i=1;i<int(v.size());++i)if(std::gcd(v[i-1],v[i])>1){
            auto y=v;y[i-1]=std::lcm(v[i-1],v[i]);y.erase(y.begin()+i);add(y);}});
        for(int m=0;m<=n;++m)for(auto q:words(m,3)){
            for(int& x:q)x=std::array<int,3>{2,3,6}[x];
            std::vector<std::uint64_t> a(p.begin(),p.end()),b(q.begin(),q.end());auto ans=noncoprime_neighbor_merges(a,b);
            assert(bool(ans)==d.contains(q));
            if(ans){std::map<std::size_t,int> y;for(int i=0;i<n;++i)y[i]=p[i];y[n]=-1;
                for(auto [l,mid,r,v]:*ans){auto it=y.find(l);assert(it!=y.end());auto right=std::next(it);
                    assert(right->first==mid && std::next(right)->first==r && std::gcd(it->second,right->second)>1);
                    it->second=std::lcm(it->second,right->second);assert(it->second==int(v));y.erase(right);}
                V z;for(auto [i,v]:y)if(i!=std::size_t(n))z.push_back(v);assert(z==q);}
            ++cases;
        }
    }
    for(int n=1;n<=6;++n)for(auto& p:words(n,3))for(int k=0;k<n;++k){
        auto y=p;for(int volume=0;volume<9;++volume){auto w=discrete_water_pour(p,k,volume);
            assert(w && V(w->begin(),w->end())==y);int x=k;
            for(int j=k-1;j>=0 && y[j]<=y[j+1];--j)if(y[j]<y[x])x=j;
            if(x==k)for(int j=k+1;j<n && y[j]<=y[j-1];++j)if(y[j]<y[x])x=j;
            ++y[x];++cases;}
    }
    for(int n=0;n<=5;++n){std::set<V> valid;for(auto& a:words(n,n+2))valid.insert(mexes(a));
        for(auto& q:words(n,n+1)){auto a=prefix_mex_append_construction(q);assert(bool(a)==valid.contains(q));if(a)assert(mexes(*a)==q);++cases;}}
    for(int n=0;n<=7;++n)for(auto& p:words(n,2)){
        auto d=bfs(p,[](const V& v,auto add){const int n=int(v.size());for(int k=1;2*k<=n;++k){
            bool a=true,b=true;for(int j=0;j<k;++j){a=a && v[j]==v[2*k-1-j];b=b && v[n-1-j]==v[n-2*k+j];}
            if(a){add(V(v.begin()+k,v.end()));}if(b)add(V(v.begin(),v.end()-k));}});
        for(int m=0;m<=n;++m)for(auto& q:words(m,2)){auto a=mirror_crease_folding(p,q);assert(bool(a)==d.contains(q));
            if(a){assert(int(a->size())==d[q]);int l=0,r=n;for(auto [x,y,left,w]:*a){
                assert(x==l && y==r && 2*w<=r-l);if(left){for(int j=0;j<w;++j)assert(p[l+j]==p[l+2*w-1-j]);l+=w;}
                else{for(int j=0;j<w;++j)assert(p[r-1-j]==p[r-2*w+j]);r-=w;}}assert(V(p.begin()+l,p.begin()+r)==q);}++cases;}
    }
    for(int n=0;n<=5;++n)for(auto& p:words(n,3)){
        std::vector<std::uint32_t> prices(n);for(int i=0;i<n;++i)prices[i]=(i+2)%4;
        int opt=INT32_MAX;
        auto rec=[&](auto&& self,V& y,int i,int v)->void{
            if(i==n){bool good=false;for(int b=0;b<2;++b){bool ok=true;for(int j=1;j<n;++j){
                if((b^((j-1)%2))?y[j-1]<=y[j]:y[j-1]>=y[j])ok=false;}good=good || ok;}if(good)opt=std::min(opt,v);return;}
            for(int x=-1;x<=p[i];++x){y.push_back(x);self(self,y,i+1,v+(p[i]-x)*int(prices[i]));y.pop_back();}};
        V q;rec(rec,q,0,0);auto z=weighted_zigzag_decrements(p,prices);assert(z && int(z->cost)==opt);++cases;
        for(int k=0;k<=n;++k){auto a=pivot_minimum_prefix_sign_flips(p,k);assert(a);int best=n;
            for(int mask=0;mask<(1<<n);++mask){int sum=0,low=0,pivot=0;for(int i=0;i<n;++i){sum+=(mask>>i&1)?-p[i]:p[i];low=std::min(low,sum);if(i+1==k)pivot=sum;}
                if(low==pivot)best=std::min(best,std::popcount(unsigned(mask)));}
            assert(int(a->size())==best);++cases;}
    }
    for(int n=0;n<=5;++n)for(auto p:words(n,3)){for(int&x:p)--x;
        for(auto mask:words(n,2)){int best=-1;auto rec=[&](auto&& self,int i,int sum,int score)->void{
            if(i==n){best=std::max(best,score);return;}if(!mask[i]){sum+=p[i];self(self,i+1,sum,score+(sum==0));}
            else for(int v=-n;v<=n;++v)self(self,i+1,sum+v,score+(sum+v==0));
        };rec(rec,0,0,0);auto a=maximum_zero_prefix_repairs(p,mask);assert(a && int(a->count)==best);
        int sum=0,c=0;for(int i=0;i<n;++i){if(!mask[i])assert(a->values[i]==p[i]);sum+=int(a->values[i]);c+=sum==0;}assert(c==best);++cases;}
    }
    for(auto p:words(4,5)){std::sort(p.begin(),p.end());for(auto d:words(2,3))for(auto f:words(2,3)){
        auto gap=[](V y){std::sort(y.begin(),y.end());int g=0;for(std::size_t i=1;i<y.size();++i)g=std::max(g,y[i]-y[i-1]);return g;};
        int best=gap(p);for(int v:d)for(int u:f)if(p.front()<=u+v && u+v<=p.back()){V y=p;y.push_back(v+u);best=std::min(best,gap(y));}
        auto a=pair_sum_gap_insertion(p,d,f);assert(a && a->largest_gap==best);if(a->inserted){V y=p;y.push_back(int(*a->inserted));assert(gap(y)==best);}++cases;
    }}
    for(int n=0;n<=8;++n)for(auto& p:words(n,3)){
        auto inv=[](const auto& y){int c=0;for(std::size_t i=0;i<y.size();++i)for(std::size_t j=0;j<i;++j)c+=y[j]>y[i];return c;};
        auto a=deque_insertion_inversion_minimum(p);int opt=n*n;for(int m=0;m<(1<<n);++m){std::deque<int> y;
            for(int i=0;i<n;++i){if(m>>i&1)y.push_front(p[i]);else y.push_back(p[i]);}opt=std::min(opt,inv(y));}
        V ys;for(auto i:a.original_indices)ys.push_back(p[i]);assert(int(a.inversions)==opt && inv(ys)==opt);
        auto b=minimum_front_queue_removal(p);std::deque<int> ids(n);std::iota(ids.begin(),ids.end(),0);int moves=0;
        for(auto [r,i]:b.removals){const int low=p[*std::min_element(ids.begin(),ids.end(),[&](int x,int y){return p[x]<p[y];})];
            for(int j=0;j<r;++j){assert(p[ids.front()]!=low);int x=ids.front();ids.pop_front();ids.push_back(x);}
            assert(ids.front()==i && p[i]==low);ids.pop_front();moves+=r+1;}assert(ids.empty() && moves==int(b.moves));cases+=2;
    }
    // With negative and positive entries, both scans can require a sign flip.
    for(int n=0;n<=6;++n)for(auto p:words(n,3)){
        for(int& x:p)x=(x-1)*2;
        for(int k=0;k<=n;++k){
            int best=n;
            for(int mask=0;mask<(1<<n);++mask){
                int sum=0,low=0,pivot=0;
                for(int i=0;i<n;++i){
                    sum+=(mask>>i&1)?-p[i]:p[i];low=std::min(low,sum);
                    if(i+1==k)pivot=sum;
                }
                if(low==pivot)best=std::min(best,std::popcount(unsigned(mask)));
            }
            auto s=pivot_minimum_prefix_sign_flips(p,k);assert(s && int(s->size())==best);
            auto y=p;for(auto i:*s)y[i]=-y[i];
            int sum=0,low=0,pivot=0;
            for(int i=0;i<n;++i){sum+=y[i];low=std::min(low,sum);if(i+1==k)pivot=sum;}
            assert(low==pivot);++cases;
        }
    }
    assert(!prefix_mex_append_construction(V{2}));assert(!pair_sum_gap_insertion(V{2,1},V{},V{}));
    std::cout<<"range 08: "<<cases<<" independent comparisons passed\n";
}
