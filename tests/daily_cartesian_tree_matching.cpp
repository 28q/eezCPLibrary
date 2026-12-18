#include "../daily/string/CartesianTreeMatching.hpp"
#include <cassert>
#include <random>
#include <numeric>

using namespace eez::daily;
using Id=std::size_t;
using Seq=std::vector<int>;

template<class Compare>
static bool same(const Seq& a,Id i,const Seq& b,Id j,Id n,Compare cmp) {
    if (!n) return true;
    Id x=0,y=0;
    for (Id k=1;k<n;++k) {
        if (cmp(a[i+k],a[i+x])) x=k;
        if (cmp(b[j+k],b[j+y])) y=k;
    }
    return x==y && same(a,i,b,j,x,cmp) && same(a,i+x+1,b,j+y+1,n-x-1,cmp);
}

template<class Compare>
static void verify(const Seq& text,const Seq& pattern,Compare cmp) {
    std::vector<Id> want;
    for (Id i=0;i+pattern.size()<=text.size();++i)
        if (same(text,i,pattern,0,pattern.size(),cmp)) want.push_back(i);
    assert(cartesian_tree_occurrences(text,pattern,cmp)==want);
    CartesianTreeMatcher<int,Compare> stream(pattern,cmp);
    for (int t=0;t<2;++t) {
        std::vector<Id> got;
        if (pattern.empty()) got.push_back(0);
        for (const auto x:text) {
            if (stream.push(x)) got.push_back(stream.processed()-pattern.size());
        }
        assert(stream.processed()==text.size() && stream.pattern_size()==pattern.size());
        assert(got==want);
        stream.reset();
        assert(stream.processed()==0);
    }
}

int main() {
    const Seq text{7,3,5,1,4},pat{2,1,4};
    assert((cartesian_tree_occurrences(text,pat)==std::vector<Id>{0,2}));
    assert((cartesian_tree_occurrences(Seq{1,1},Seq{1,2})==std::vector<Id>{0}));
    assert(cartesian_tree_occurrences(Seq{1,1},Seq{2,1}).empty());
    for (unsigned u=1;u<256;++u) {
        Seq a;
        for (auto z=u;z>1;z>>=1) a.push_back(z&1);
        for (unsigned v=1;v<32;++v) {
            Seq b;
            for (auto z=v;z>1;z>>=1) b.push_back(z&1);
            verify(a,b,std::less<>{});
        }
    }
    std::mt19937 rng(75278);
    for (int t=0;t<15400;++t) {
        Seq a(rng()%112),b(rng()%42);
        for (auto& x:a) x=rng()%31;
        for (auto& x:b) x=rng()%31;
        if (t%3==0) for (auto& x:a) x%=3;
        if (t%3==0) for (auto& x:b) x%=3;
        if (t%5==0 && !a.empty()) {
            const auto l=rng()%a.size(),r=std::min<Id>(a.size(),l+rng()%40);
            b.assign(a.begin()+l,a.begin()+r);
        }
        if (t%2==0) verify(a,b,std::less<>{});
        else verify(a,b,std::greater<>{});
        if (t%17==0) verify(a,b,[](int x,int y){return x%3<y%3;});
    }
    const std::vector<short> other{3,2,3};
    assert((cartesian_tree_occurrences(text,other)==std::vector<Id>{0,2}));
    Seq long_text(180000),long_pattern(129);
    std::iota(long_text.begin(),long_text.end(),0);
    std::iota(long_pattern.begin(),long_pattern.end(),0);
    const auto many=cartesian_tree_occurrences(long_text,long_pattern);
    assert(many.size()==long_text.size()-long_pattern.size()+1 && many.back()==long_text.size()-long_pattern.size());
}
