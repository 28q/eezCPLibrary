#include "../daily/geometry/ManhattanDistancePairs.hpp"
#include <cassert>
#include <random>
using M=eez::daily::ManhattanDistancePairs;
using I=M::I;
using U=M::U;

U dist(M::Point a,M::Point b) {
    auto diff=[](I x,I y){return x>=y?U(x)-U(y):U(y)-U(x);};
    return diff(a.x,b.x)+diff(a.y,b.y);
}
void check(const std::vector<M::Point>& p) {
    const M index(p);
    std::vector<U> d;
    for (std::size_t i=0;i<p.size();++i)
        for (auto j=i+1;j<p.size();++j) d.push_back(dist(p[i],p[j]));
    std::sort(d.begin(),d.end());
    assert(index.pairs()==d.size());
    assert(index.count_at_most(std::numeric_limits<U>::max())==d.size());
    assert(!index.kth(d.size()));
    for (std::size_t k=0;k<d.size();++k) {
        const auto x=d[k];
        if (k%3==0 || k+1==d.size()) assert(index.kth(k)==x);
        assert(index.count_at_most(x)==U(std::upper_bound(d.begin(),d.end(),x)-d.begin()));
        if (x) assert(index.count_at_most(x-1)==U(std::lower_bound(d.begin(),d.end(),x)-d.begin()));
    }
}
int main() {
    std::mt19937 rng(12893);
    for (int t=0;t<5200;++t) {
        std::vector<M::Point> p(rng()%19);
        for (auto& x:p) x={int(rng()%17)-8,int(rng()%17)-8};
        check(p);
    }
    constexpr I b=(I{1}<<62)-1;
    check({ {-b,-b},{b,b},{-b,b},{b,-b},{-b,-b},{0,0},{1,1} });
    bool bad=false;
    try {
        const M::Point outside[]={{b+1,0}};
        M rejected(outside);
    } catch (const std::out_of_range&) { bad=true; }
    assert(bad);
    constexpr U n=100000,r=1899;
    std::vector<M::Point> line(n);
    for (U i=0;i<n;++i) line[i]={I(i),0};
    const M dense(line);
    auto total=[&](U d){return d*n-d*(d+1)/2;};
    assert(dense.count_at_most(r)==total(r));
    assert(dense.kth(total(r)-1)==r);
    assert(dense.kth(total(r))==r+1);
}
