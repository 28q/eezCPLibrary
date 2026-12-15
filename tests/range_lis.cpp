#include "../fast/dp/RangeLIS.hpp"
#include <cassert>
#include <random>

using eez::fast::RangeLIS;
using I=long long;

template<class T,class Less>
int brute(const std::vector<T>& a, int l, int r, bool weak, Less less) {
    std::vector<int> dp(r-l,1);
    int ans=0;
    for(int i=l;i<r;++i) {
        for(int j=l;j<i;++j) {
            if(weak ? !less(a[i],a[j]) : less(a[j],a[i]))
                dp[i-l]=std::max(dp[i-l],dp[j-l]+1);
        }
        ans=std::max(ans,dp[i-l]);
    }
    return ans;
}

template<class T,class Less>
void check_all(const std::vector<T>& a, Less less) {
    for(bool weak:{false,true}) {
        const RangeLIS index(a,weak,less);
        for(int r=a.size();r>=0;--r) for(int l=r;l>=0;--l)
            assert(index.query(l,r)==brute(a,l,r,weak,less));
    }
}

int main() {
    constexpr I low=std::numeric_limits<I>::min(), high=std::numeric_limits<I>::max();
    int limit=1;
    for(int n=0;n<=7;++n){
        for(int mask=0;mask<limit;++mask){
            std::vector<I> a(n);
            int x=mask;
            for(I& v:a){
                v=x%3==0?low:x%3==1?0:high;
                x/=3;
            }
            check_all(a,std::less<>());
        }
        limit*=3;
    }
    struct Record {int key, other;};
    const std::vector<Record> records{{1,0},{3,1},{3,2},{2,3},{2,4},{-1,5},{1,6}};
    check_all(records,[](const Record& a,const Record& b) {return a.key>b.key;});
    check_all(std::vector<I>({0,2,2,low,2,high}),std::greater<>());

    const auto own=[] {
        std::vector<int> a{3,1,4,2,5,5};
        return RangeLIS(a);
    }();
    assert(own.query(0,6)==3 && own.query(2,5)==2);

    std::mt19937 rng(53671);
    for(int t=0;t<1000;++t) {
        const int n=1+rng()%231;
        std::vector<int> a(n);
        for(int i=0;i<n;++i)a[i] = t%3 ? int(rng()%(t%31+1))-12 : i;
        if(t%3==0)std::shuffle(a.begin(),a.end(),rng);
        const bool weak=t%2;
        const RangeLIS index(a,weak);
        for(int q=0;q<21;++q) {
            int l=rng()%(n+1),r=rng()%(n+1);
            if(l>r)std::swap(l,r);
            assert(index.query(l,r)==brute(a,l,r,weak,std::less<>()));
        }
    }
    for(int n:{15,16,17,31,32,33,63,64,65,127,128,129,255,256,257}) {
        const std::vector<int> a(n,7);
        const RangeLIS strict(a), weak(a,true);
        assert(strict.query(0,n)==1);
        assert(weak.query(1,n)==n-1);
        assert(strict.query(n,n)==0 && weak.query(n,n)==0);
        std::vector<int> p(n);
        std::iota(p.begin(),p.end(),0);
        const RangeLIS increasing(p);
        assert(increasing.query(0,n)==n && increasing.query(n/2,n)==n-n/2);
    }
    auto invalid=[](auto f) {
        try{f();}catch(const std::out_of_range&){return;}
        assert(false);
    };
    invalid([&]{own.query(-1,3);});
    invalid([&]{own.query(2,1);});
    invalid([&]{own.query(0,7);});
}
