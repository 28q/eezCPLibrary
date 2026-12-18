#include "../daily/data-structure/SmallAlphabetRangeLIS.hpp"
#include <algorithm>
#include <array>
#include <cassert>
#include <limits>
#include <optional>
#include <random>
#include <stdexcept>
#include <vector>

using eez::daily::LisOrder;
using eez::daily::SmallAlphabetRangeLIS;
std::mt19937_64 rng(398170);
int pick(int n) { return static_cast<int>(rng()%n); }

int quadratic(const std::vector<int>& a,int l,int r,LisOrder order,std::optional<int> previous) {
    auto before=[&](int x,int y){return x<y || (x==y && order==LisOrder::nondecreasing);};
    std::vector<int> d(r-l,0);
    int best=0;
    for(int i=l;i<r;++i) {
        if(previous && !before(*previous,a[i])) continue;
        int len=1;
        for(int j=l;j<i;++j) if(before(a[j],a[i])) len=std::max(len,d[j-l]+1);
        d[i-l]=len;
        best=std::max(best,len);
    }
    return best;
}
void random_queries() {
    for(int t=0;t<570;++t) {
        const int n=pick(140),sigma=1+pick(32);
        const auto order=t%2?LisOrder::strict:LisOrder::nondecreasing;
        const std::array<std::size_t,8> blocks{1,2,4,7,32,67,160,std::numeric_limits<std::size_t>::max()};
        std::vector<int> a(n);
        for(int& x:a) x=pick(sigma);
        SmallAlphabetRangeLIS ds(a,sigma,order,blocks[t%blocks.size()]);
        for(int q=0;q<420;++q) {
            if(n && q%3==0) {
                int i=pick(n);
                ds.set(i,a[i]=pick(sigma));
                assert(ds.get(i)==a[i]);
            }
            int l=pick(n+1),r=pick(n+1);
            if(l>r) std::swap(l,r);
            std::optional<int> previous;
            if(q%2==0) previous=pick(sigma);
            assert(ds.query(l,r,previous)==quadratic(a,l,r,order,previous));
            if(q%20==0) assert(ds.all(previous)==quadratic(a,0,n,order,previous));
        }
    }
}
void exhaustive() {
    for(int code=0;code<2187;++code) {
        std::vector<int> a(7);
        int q=code;
        for(auto& x:a) { x=q%3; q/=3; }
        for(auto order:{LisOrder::strict,LisOrder::nondecreasing}) {
            SmallAlphabetRangeLIS ds(a,3,order,1+code%5);
            for(int l=0;l<=7;++l) for(int r=l;r<=7;++r) {
                assert(ds.query(l,r)==quadratic(a,l,r,order,std::nullopt));
                assert(ds.query(l,r,1)==quadratic(a,l,r,order,1));
            }
        }
    }
}
void edge() {
    std::vector<int> a;
    SmallAlphabetRangeLIS empty(a,0);
    assert(empty.size()==0 && empty.all()==0 && empty.query(0,0)==0);
    a={2,2};
    bool invalid=false;
    try { SmallAlphabetRangeLIS wrong(a,2); } catch(const std::out_of_range&) { invalid=true; }
    assert(invalid);
    a.assign(220000,0);
    SmallAlphabetRangeLIS strict(a,1,LisOrder::strict),weak(a,1,LisOrder::nondecreasing);
    assert(strict.all()==1 && strict.query(100,120,0)==0);
    assert(weak.all()==220000 && weak.query(1,219999,0)==219998);
    assert(strict.matrix_entries()==weak.matrix_entries() && strict.matrix_entries()<a.size());
}
int main() { random_queries(); exhaustive(); edge(); }
