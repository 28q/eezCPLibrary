#include "../daily/data-structure/DynamicPermutationCycles.hpp"
#include "../daily/data-structure/FractionalCascade.hpp"
#include "../daily/data-structure/MinMaxHeap.hpp"
#include "../daily/data-structure/WaveletRangeSum.hpp"
#include <algorithm>
#include <cassert>
#include <functional>
#include <limits>
#include <memory>
#include <numeric>
#include <random>
#include <set>
#include <string>
#include <vector>
using namespace eez::daily;
std::mt19937 rng(127128);
int rnd(int x){return static_cast<int>(rng()%static_cast<unsigned>(x));}
void cascade() {
    for (int it=0;it<600;++it) {
        int n=rnd(23);
        auto cmp=[it](int a,int b){return it%2 ? a>b : a<b;};
        std::vector<std::vector<int>> a(n);
        for (auto& v : a) {
            v.resize(rnd(35));
            for (auto& x:v)x=rnd(81)-40;
            std::sort(v.begin(),v.end(),cmp);
        }
        FractionalCascade c(a,cmp);
        for (int j=0;j<110;++j) {
            int l=rnd(n+1),r=rnd(n+1),x=rnd(120)-60;
            if(l>r)std::swap(l,r);
            auto lo=c.lower_bounds(l,r,x),hi=c.upper_bounds(l,r,x);
            for(int k=l;k<r;++k){
                assert(lo[k-l]==static_cast<std::size_t>(std::lower_bound(a[k].begin(),a[k].end(),x,cmp)-a[k].begin()));
                assert(hi[k-l]==static_cast<std::size_t>(std::upper_bound(a[k].begin(),a[k].end(),x,cmp)-a[k].begin()));
            }
        }
    }
}
void weighted() {
    for(int it=0;it<450;++it) {
        int n=rnd(90);
        std::vector<std::string>a(n);
        std::vector<long long> w(n);
        for(int i=0;i<n;++i){a[i]=std::to_string(rnd(33));w[i]=rnd(201)-100;}
        auto cmp=[it](const std::string& a,const std::string& b){return it%2?a>b:a<b;};
        WaveletRangeSum table(a,w,cmp);
        for(int j=0;j<180;++j) {
            int l=rnd(n+1),r=rnd(n+1);
            if(l>r)std::swap(l,r);
            int k=rnd(r-l+1);
            std::string low=std::to_string(rnd(39)),high=std::to_string(rnd(39));
            if(cmp(high,low))std::swap(low,high);
            long long less=0,range=0,wanted=0;
            std::vector<int> order;
            for(int i=l;i<r;++i){
                order.push_back(i);
                if(cmp(a[i],high)) {less+=w[i];if(!cmp(a[i],low))range+=w[i];}
            }
            std::stable_sort(order.begin(),order.end(),[&](int i,int j){return cmp(a[i],a[j]);});
            for(int i=0;i<k;++i)wanted+=w[order[i]];
            assert(table.box_sum(l,r,low,high)==range && table.less_sum(l,r,high)==less);
            assert(table.smallest_sum(l,r,k)==wanted);
        }
    }
}
void permutation() {
    for(int it=0;it<550;++it){
        int n=1+rnd(100);
        std::vector<int> p(n);
        std::iota(p.begin(),p.end(),0);std::shuffle(p.begin(),p.end(),rng);
        DynamicPermutationCycles d(p,rng());
        for(int j=0;j<300;++j){
            int a=rnd(n),b=rnd(n);d.swap_successors(a,b);std::swap(p[a],p[b]);
            std::vector<int> labels(n,-1);int cycles=0;
            for(int x=0;x<n;++x)if(labels[x]==-1){
                int y=x;do{labels[y]=cycles;y=p[y];}while(y!=x);++cycles;
            }
            assert(d.cycle_count()==cycles && d.same_cycle(a,b)==(labels[a]==labels[b]));
            int len=1;for(int x=p[a];x!=a;x=p[x])++len;
            assert(d.cycle_size(a)==len);
            auto k=std::numeric_limits<std::uint64_t>::max()-rng();
            int x=a;for(std::uint64_t i=0;i<k%static_cast<unsigned>(len);++i)x=p[x];
            assert(d.successor(a)==p[a] && d.successor(a,k)==x);
        }
    }
    std::vector<int> p(230000);std::iota(p.begin(),p.end(),0);
    DynamicPermutationCycles d(p);
    for(int i=1;i<static_cast<int>(p.size());++i)d.swap_successors(0,i);
    assert(d.cycle_count()==1 && d.cycle_size(0)==static_cast<int>(p.size()));
}
void heaps() {
    for(int it=0;it<400;++it){
        std::vector<int> v(rnd(230));
        for(auto& x:v)x=rnd(60)-30;
        auto cmp=[it](int a,int b){return it%2?a>b:a<b;};
        MinMaxHeap h(v,cmp);std::multiset<int,decltype(cmp)> oracle(v.begin(),v.end(),cmp);
        for(int j=0;j<500;++j){
            int op=rnd(5);
            if(oracle.empty()||op<3){int x=rnd(10000)-5000;h.push(x);oracle.insert(x);}
            else if(op==3){assert(h.pop_min()==*oracle.begin());oracle.erase(oracle.begin());}
            else{auto a=std::prev(oracle.end());assert(h.pop_max()==*a);oracle.erase(a);}
            assert(h.size()==oracle.size());
            if(!oracle.empty())assert(h.min()==*oracle.begin()&&h.max()==*oracle.rbegin());
        }
    }
    MinMaxHeap<bool> bits(std::vector<bool>{true,false,true,true,false});
    assert(bits.pop_min()==false&&bits.pop_max()==true&&bits.pop_min()==false);
    auto cmp=[](const auto& a,const auto& b){return *a<*b;};
    MinMaxHeap<std::unique_ptr<int>,decltype(cmp)> ptrs(cmp);
    ptrs.push(std::make_unique<int>(5));ptrs.push(std::make_unique<int>(2));ptrs.push(std::make_unique<int>(8));
    assert(*ptrs.pop_max()==8 && *ptrs.pop_min()==2);
}
int main(){cascade();weighted();permutation();heaps();}
