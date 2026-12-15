#include <cassert>
#include <functional>
#include <iostream>
#include <limits>
#include <random>
#include <string>
#include <utility>
#include <vector>
#include "../daily/data-structure/RangeExtremumIndex.hpp"

using namespace eez::daily;

template<class T,class Cmp,ExtremumTie Tie>
void trial(const std::vector<T>& a, Cmp cmp, std::mt19937& rng, int q) {
    auto copy=a;
    const RangeExtremumIndex<T,Cmp,Tie> idx(std::move(copy),cmp);
    assert(idx.size()==int(a.size()));
    for(int j=0;j<q;++j) {
        int l=rng()%(a.size()+1),r=rng()%(a.size()+1);
        if (l>r) std::swap(l,r);
        const auto actual=idx.arg_extremum(l,r);
        if (l==r) { assert(!actual && idx.extremum(l,r)==nullptr); continue; }
        int best=l;
        for (int i=l+1;i<r;++i) {
            if (cmp(a[i],a[best]) || (Tie==ExtremumTie::latest && !cmp(a[best],a[i])))
                best=i;
        }
        assert(actual==best && idx.extremum(l,r)==&idx.values()[best] && idx.values()[best]==a[best]);
    }
}

int main() {
    std::mt19937 rng(10155347);
    for (int i=0;i<400;++i) {
        const int n=rng()%620;
        std::vector<int> a(n);
        for (int& x:a) x=rng()%25;
        if (i%3==0 && n>1) {
            a[0]=std::numeric_limits<int>::min();
            a[n-1]=std::numeric_limits<int>::max();
        }
        using E=ExtremumTie;
        trial<int,std::less<int>,E::earliest>(a,{},rng,350);
        trial<int,std::less<int>,E::latest>(a,{},rng,350);
        trial<int,std::greater<int>,E::earliest>(a,{},rng,350);
        trial<int,std::greater<int>,E::latest>(a,{},rng,350);
    }
    const auto cmp=[](const std::string& a,const std::string& b){return a.size()<b.size();};
    const std::vector<std::string> words(321,"xy");
    trial<std::string,decltype(cmp),ExtremumTie::earliest>(words,cmp,rng,3000);
    trial<std::string,decltype(cmp),ExtremumTie::latest>(words,cmp,rng,3000);
    const RangeExtremumIndex<int> idx;
    try { (void)idx.arg_extremum(0,1); assert(false); }
    catch (const std::out_of_range&) {}
    try { (void)idx.arg_extremum(1,0); assert(false); }
    catch (const std::out_of_range&) {}
    try { (void)idx.arg_extremum(-1,0); assert(false); }
    catch (const std::out_of_range&) {}

    std::cout<<"566000 arg-extrema\n";
}
