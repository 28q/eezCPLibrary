#include "../daily/geometry/CircularMaximinSpacing.hpp"
#include <cassert>
#include <numeric>
#include <random>
#include <set>
using C=eez::daily::CircularMaximinSpacing;
using U=C::U;
using Z=std::size_t;

U spacing(U circumference,std::vector<U> p) {
    std::sort(p.begin(),p.end());
    U best=circumference-(p.back()-p.front());
    for (Z j=1;j<p.size();++j) best=std::min(best,p[j]-p[j-1]);
    return best;
}
void check(U circumference,const std::vector<U>& points) {
    const C index(circumference,points);
    const auto n=points.size();
    std::vector<U> want(n+1,0);
    for (unsigned mask=1;mask<(1U<<n);++mask) {
        std::vector<U> use;
        for (Z j=0;j<n;++j) if ((mask>>j)&1) use.push_back(points[j]);
        want[use.size()]=std::max(want[use.size()],spacing(circumference,use));
    }
    for (Z k=1;k<=n;++k) {
        const auto r=index.solve(k);
        assert(r && r->gap==want[k] && r->indices.size()==k);
        std::set<Z> ids(r->indices.begin(),r->indices.end());
        assert(ids.size()==k && *ids.rbegin()<n);
        std::vector<U> selected;
        for (auto id:r->indices) selected.push_back(points[id]);
        auto actual=circumference;
        for (Z j=0;j<k;++j) {
            auto x=selected[j],y=selected[(j+1)%k];
            if (k==1) break;
            // At equality use the sorted-order closing edge to handle repeated coordinates.
            if (x!=y) actual=std::min(actual,x<y?y-x:(circumference-x)+y);
            else actual=0;
        }
        assert(actual==r->gap && spacing(circumference,selected)==r->gap);
    }
    assert(!index.solve(n+1));
}
int main() {
    std::mt19937 rng(7809);
    for (int i=0;i<4800;++i) {
        const U c=1+rng()%50;
        std::vector<U> p(rng()%12);
        for (auto& x:p) x=rng()%c;
        check(c,p);
    }
    const auto max=std::numeric_limits<U>::max();
    check(max,{0,0,3,max/2,max-3,max-1});
    check(max,{0,max/2});
    check(1,{0,0,0});
    const U bad[]={8};
    try { C q(8,bad); assert(false); } catch (const std::out_of_range&) {}
    std::vector<U> large(200000);
    for (Z i=0;i<large.size();++i) large[i]=i*5;
    const auto result=C(1000000,large).solve(50000);
    assert(result && result->gap==20 && result->indices.size()==50000);
    for (Z i=1;i<result->indices.size();++i) assert((200000+result->indices[i]-result->indices[i-1])%200000==4);
}
