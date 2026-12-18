#include "../daily/data-structure/CyclicGapIndex.hpp"
#include "../daily/data-structure/RangeOccurrenceIndex.hpp"
#include "../daily/data-structure/RankedIntervalSet.hpp"
#include <algorithm>
#include <cassert>
#include <cstdint>
#include <limits>
#include <numeric>
#include <random>
#include <string>
#include <vector>

using namespace eez::daily;
using U=std::uint64_t;
std::mt19937_64 rng(116283);
int pick(int n) { return static_cast<int>(rng()%n); }
void coverage() {
    for (int t=0;t<230;++t) {
        int n=pick(200);
        RankedIntervalSet s(n,rng());
        std::vector<int> occupied(n);
        for (int q=0;q<850;++q) {
            int l=pick(n+1),r=pick(n+1);
            if (l>r) std::swap(l,r);
            if (q%5<2) {
                s.add(l,r); std::fill(occupied.begin()+l,occupied.begin()+r,1);
            } else if (q%5<4) {
                s.erase(l,r); std::fill(occupied.begin()+l,occupied.begin()+r,0);
            }
            U pos=0;
            for (int i=0;i<n;++i) if (occupied[i]) assert(s.kth(pos++)==U(i));
            assert(s.size()==pos && !s.kth(pos));
            assert(s.rank(r)==static_cast<U>(std::accumulate(occupied.begin(),occupied.begin()+r,0)));
            assert(s.count(l,r)==static_cast<U>(std::accumulate(occupied.begin()+l,occupied.begin()+r,0)));
        }
    }
    constexpr U m=std::numeric_limits<U>::max();
    RankedIntervalSet big(m);
    big.add(0,4); big.add(m-8,m); big.add(4,m-8);
    assert(big.size()==m && big.kth(m-1)==m-1 && !big.kth(m));
    big.erase(3,m-3);
    assert(big.size()==6 && big.kth(3)==m-3 && big.count(m-3,m)==3);
    big.add(m-4,m-3); big.add(3,9);
    assert(big.size()==13 && big.kth(9)==m-4);
    big.erase(0,m);
    assert(!big.size());
    RankedIntervalSet dense(200000);
    for (int i=0;i<100000;++i) dense.add(2*i,2*i+1);
    assert(dense.size()==100000 && dense.kth(50000)==100000);
    dense.add(1,199999);
    assert(dense.size()==199999);
    dense.erase(10000,190000);
    assert(dense.count(0,200000)==19999);
}
void gaps() {
    for (int t=0;t<260;++t) {
        U period=1+pick(80);
        CyclicGapIndex index(period,rng());
        std::vector<int> active(period);
        for (int q=0;q<720;++q) {
            int x=pick(period);
            bool add=pick(2);
            assert(index.contains(x)==bool(active[x]));
            if (add) assert(index.insert(x)==!active[x]);
            else assert(index.erase(x)==bool(active[x]));
            active[x]=add;
            std::vector<U> sorted;
            for(U j=0;j<period;++j) if(active[j]) sorted.push_back(j);
            std::vector<CyclicGapIndex::Gap> want;
            for(std::size_t j=0;j<sorted.size();++j) {
                U a=sorted[j],b=sorted[(j+1)%sorted.size()];
                want.push_back({j+1<sorted.size()?b-a:period-(a-b),a,b});
            }
            std::sort(want.begin(),want.end());
            assert(index.size()==want.size() && !index.kth(want.size()));
            for (std::size_t i=0;i<want.size();++i) assert(index.kth(i)==want[i]);
            U k=pick(period+2);
            assert(index.count_shorter(k)==static_cast<std::size_t>(std::count_if(want.begin(),want.end(),
                        [&](auto d){return d.length<k;})));
            if (want.empty()) assert(!index.minimum() && !index.maximum());
            else assert(index.minimum()==want.front() && index.maximum()==want.back());
        }
    }
    constexpr U m=std::numeric_limits<U>::max();
    CyclicGapIndex ring(m);
    assert(ring.insert(m-1) && ring.maximum()->length==m);
    assert(ring.insert(0) && ring.maximum()->length==m-1 && ring.minimum()->length==1);
    assert(ring.erase(m-1) && ring.maximum()->from==0 && ring.maximum()->to==0);
}
void postings() {
    for (int t=0;t<280;++t) {
        int n=pick(180);
        std::vector<int> a(n);
        for (auto& x:a) x=pick(20)-10;
        RangeOccurrenceIndex<int,std::greater<int>> idx(a);
        auto temp=a;
        std::sort(temp.begin(),temp.end());
        assert(idx.distinct()==static_cast<std::size_t>(std::unique(temp.begin(),temp.end())-temp.begin()));
        for (int q=0;q<500;++q) {
            int l=pick(n+1),r=pick(n+1),target=pick(26)-13;
            if (l>r) std::swap(l,r);
            std::vector<std::size_t> want;
            for(int i=l;i<r;++i) if(a[i]==target) want.push_back(i);
            auto view=idx.positions(l,r,target);
            assert(std::equal(view.begin(),view.end(),want.begin(),want.end()));
            assert(idx.count(l,r,target)==want.size());
            for(std::size_t k=0;k<want.size();++k) assert(idx.kth(l,r,target,k)==want[k]);
            assert(!idx.kth(l,r,target,want.size()));
            if (want.empty()) continue;
            assert(idx.next(l,target)==want.front());
            assert(idx.previous(r,target)==want.back());
        }
    }
    struct Cmp {
        bool operator()(const std::string& a,const std::string& b) const { return a.size()<b.size(); }
    };
    std::vector<std::string> names{"a","long","hi","b","qq"};
    RangeOccurrenceIndex<std::string,Cmp> idx(names);
    assert(idx.distinct()==3 && idx.count(0,5,"x")==2 && idx.kth(0,5,"xx",1)==4);
}
int main() { coverage(); gaps(); postings(); }
