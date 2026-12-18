#include "../daily/algorithm/OfflineRangeMatchingPairs.hpp"
#include <algorithm>
#include <array>
#include <cassert>
#include <cstdint>
#include <limits>
#include <random>
#include <stdexcept>
#include <string>
#include <vector>

using eez::daily::offline_range_matching_pairs;
using Q=eez::daily::RangeMatchingPairQuery;
using S=std::int64_t;
using U=std::uint64_t;
std::mt19937_64 rng(701341);
int pick(int n) { return static_cast<int>(rng()%n); }
Q query(int n,int m) {
    std::size_t l=pick(n+1),r=pick(n+1),u=pick(m+1),v=pick(m+1);
    if(l>r) std::swap(l,r);
    if(u>v) std::swap(u,v);
    return {l,r,u,v};
}
void counts() {
    for(int t=0;t<460;++t) {
        int n=pick(140),m=pick(145);
        auto pick_value=[&]() -> S {
            const auto x=pick(27);
            if(x==0) return std::numeric_limits<S>::min();
            if(x==1) return std::numeric_limits<S>::max();
            if(x==2) return static_cast<S>(rng());
            return x-12;
        };
        std::vector<S> a(n),b(m),wa(n),wb(m);
        for(auto& x:a) x=pick_value();
        for(auto& x:b) x=pick_value();
        for(auto& x:wa) x=pick(19)-9;
        for(auto& x:wb) x=pick(19)-9;
        if(t%4==0) b=a,wb=wa,m=n;
        std::vector<Q> queries;
        std::vector<U> cnt;
        std::vector<S> ref;
        for(int q=0;q<380;++q) {
            auto rect=query(n,m);
            queries.push_back(rect);
            const auto [l,r,u,v]=rect;
            U c=0;
            S s=0;
            for(auto i=l;i<r;++i) for(auto j=u;j<v;++j) if(a[i]==b[j]) {
                ++c; s+=wa[i]*wb[j];
            }
            cnt.push_back(c); ref.push_back(s);
        }
        assert(offline_range_matching_pairs<S>(a,b,queries)==cnt);
        assert((offline_range_matching_pairs<S,S>(a,b,queries,wa,wb)==ref));
    }
}
struct Mat {
    std::array<int,4> a{};
    explicit Mat(int x=0):a{x,0,0,x} {}
    explicit Mat(std::array<int,4> x):a(x) {}
    bool operator==(const Mat&) const=default;
    Mat operator+(const Mat& b) const {
        Mat x;
        for(int i=0;i<4;++i) x.a[i]=(a[i]+b.a[i])%23;
        return x;
    }
    Mat operator-(const Mat& b) const {
        Mat x;
        for(int i=0;i<4;++i) x.a[i]=(a[i]+23-b.a[i])%23;
        return x;
    }
    Mat operator*(const Mat& b) const {
        Mat x;
        for(int i=0;i<2;++i) for(int j=0;j<2;++j) for(int k=0;k<2;++k)
            x.a[i*2+j]=(x.a[i*2+j]+a[i*2+k]*b.a[k*2+j])%23;
        return x;
    }
};
void order() {
    for(int t=0;t<110;++t) {
        const int n=pick(60),m=pick(65);
        std::vector<int> a(n),b(m);
        for(auto& x:a) x=pick(6);
        for(auto& x:b) x=pick(6);
        std::vector<Mat> wa(n),wb(m);
        for(auto* vec:{&wa,&wb}) for(auto& x:*vec) for(auto& c:x.a) c=pick(23);
        std::vector<Q> queries;
        std::vector<Mat> ref;
        for(int q=0;q<160;++q) {
            const auto [l,r,u,v]=query(n,m);
            queries.push_back({l,r,u,v});
            Mat ans;
            for(auto i=l;i<r;++i) for(auto j=u;j<v;++j)
                if(a[i]==b[j]) ans=ans+wa[i]*wb[j];
            ref.push_back(ans);
        }
        assert((offline_range_matching_pairs<int,Mat>(a,b,queries,wa,wb)==ref));
    }
    std::vector<std::string> a{"a","bb","c","ddd"},b{"x","yy","xxx"};
    const std::vector<Q> q{{0,4,0,3},{0,3,0,1}};
    auto size_less=[](const auto& a,const auto& b){return a.size()<b.size();};
    assert((offline_range_matching_pairs<std::string,U>(a,b,q,{}, {},size_less)==std::vector<U>{4,2}));
}
void stress() {
    const std::vector<int> a(120000,7),b(80000,7);
    const std::vector<Q> q{{0,a.size(),0,b.size()},{1200,1200,0,b.size()},{0,1,50,51}};
    auto answer=offline_range_matching_pairs<int>(a,b,q);
    assert(answer[0]==U{120000}*80000 && answer[1]==0 && answer[2]==1);
    bool bad=false;
    try {
        const std::vector<Q> invalid{{0,a.size(),4,b.size()+1}};
        (void)offline_range_matching_pairs<int>(a,b,invalid);
    } catch(const std::out_of_range&) { bad=true; }
    assert(bad);
}
int main(){counts(); order(); stress();}
