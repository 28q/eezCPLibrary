#include "../daily/algorithm/CoordinateCompression.hpp"
#include "../daily/algorithm/InversionCount.hpp"
#include "../daily/algorithm/LongestIncreasingSubsequence.hpp"
#include "../daily/algorithm/LongestCommonSubsequence.hpp"
#include "../daily/algorithm/SlidingWindowExtrema.hpp"
#include "../daily/algorithm/MonotoneNeighbors.hpp"
#include <algorithm>
#include <cassert>
#include <cstdint>
#include <iostream>
#include <limits>
#include <numeric>
#include <random>
#include <set>
#include <string>
#include <vector>

using namespace eez::daily;
using Ids=std::vector<std::size_t>;
using Seq=std::vector<int>;

template<class Less>
void check_ordered(const Seq& a, Less less) {
    const auto n=a.size();
    const std::set<int,Less> keys(a.begin(),a.end(),less);
    CoordinateCompression cc(a,less);
    assert(cc.values()==Seq(keys.begin(),keys.end()));
    for (int x=-1;x<=4;++x) {
        assert(cc.lower(x)==static_cast<std::size_t>(std::distance(keys.begin(),keys.lower_bound(x))));
        assert(cc.upper(x)==static_cast<std::size_t>(std::distance(keys.begin(),keys.upper_bound(x))));
        assert(cc.contains(x)==keys.contains(x));
    }
    const auto ranks=cc.encode(a);
    for (std::size_t i=0;i<n;++i) assert(cc.values()[ranks[i]]==a[i]);
    std::uint64_t count=0;
    Ids before(n),after(n);
    for (std::size_t i=0;i<n;++i) for (std::size_t j=i+1;j<n;++j)
        if(less(a[j],a[i])) {++count;++after[i];++before[j];}
    const auto ip=inversion_profile(a,less);
    assert(ip.total==count && inversion_count(a,less)==count && ip.greater_before==before && ip.smaller_after==after);
    for (auto order : {LisOrder::strict,LisOrder::nondecreasing}) {
        auto ok=[&](auto i,auto j){return order==LisOrder::strict?less(a[i],a[j]):!less(a[j],a[i]);};
        Ids dp(n,1); std::size_t best=0;
        for (std::size_t i=0;i<n;++i) {
            for(std::size_t j=0;j<i;++j) if(ok(j,i)) dp[i]=std::max(dp[i],dp[j]+1);
            best=std::max(best,dp[i]);
        }
        auto [ids,ending]=longest_increasing_subsequence(a,order,less);
        assert(ending==dp && ids.size()==best && lis_length(a,order,less)==best);
        for(auto i:ids) assert(i<n);
        for(std::size_t k=1;k<ids.size();++k) assert(ids[k-1]<ids[k] && ok(ids[k-1],ids[k]));
    }
    for(auto side:{NeighborSide::left, NeighborSide::right}) for(auto order:{NeighborOrder::strict,NeighborOrder::or_equal}) {
        auto ids=nearest_better(a,side,order,less);
        for(std::size_t i=0;i<n;++i) {
            std::size_t target=n;
            for(std::size_t j=0;j<n;++j) if((side==NeighborSide::left?j<i:j>i) &&
                (order==NeighborOrder::strict ? less(a[j],a[i]) : !less(a[i],a[j]))) {
                target=j; if(side==NeighborSide::right) break;
            }
            assert(ids[i]==target);
        }
    }
    for(std::size_t w=1;w<=n+1;++w) for(auto tie:{WindowTie::first,WindowTie::last}) {
        auto ids=sliding_argbest(a,w,less,tie);
        assert(ids.size()==(w<=n?n-w+1:0));
        for(std::size_t l=0;l<ids.size();++l) {
            auto best=l;
            for(auto j=l+1;j<l+w;++j)
                if(less(a[j],a[best]) || (tie==WindowTie::last && a[j]==a[best])) best=j;
            assert(ids[l]==best);
        }
    }
}

template<class A,class B,class Eq>
void check_lcs(const A& a,const B& b,Eq eq) {
    const std::size_t n=a.size(),m=b.size();
    std::vector<Ids> d(n+1,Ids(m+1));
    for(std::size_t i=0;i<n;++i) for(std::size_t j=0;j<m;++j) {
        d[i+1][j+1]=std::max(d[i+1][j],d[i][j+1]);
        if(eq(a[i],b[j])) d[i+1][j+1]=std::max(d[i+1][j+1],d[i][j]+1);
    }
    assert(lcs_length(a,b,eq)==d[n][m]);
    auto pairs=lcs_indices(a,b,eq);
    assert(pairs.size()==d[n][m]);
    for(std::size_t k=0;k<pairs.size();++k) {
        auto [i,j]=pairs[k]; assert(i<n && j<m && eq(a[i],b[j]));
        if(k) assert(pairs[k-1].first<i && pairs[k-1].second<j);
    }
}

void check_histogram(const Seq& a) {
    const auto rect=largest_histogram_rectangle(a);
    std::uint64_t best=0;
    for(std::size_t i=0;i<a.size();++i) {
        int mn=a[i];
        for(std::size_t j=i;j<a.size();++j) {
            mn=std::min(mn,a[j]);
            best=std::max(best,std::uint64_t(mn)*(j-i+1));
        }
    }
    assert(rect.left<=rect.right && rect.right<=a.size());
    assert(rect.height*(rect.right-rect.left)==best && rect.area==best);
    for(auto i=rect.left;i<rect.right;++i) assert(rect.height<=std::uint64_t(a[i]));
}
int main() {
    std::size_t sequences=0,pairs=0;
    std::vector<Seq> small;
    for(int n=0,p=1;n<=8;++n,p*=3) for(int mask=0;mask<p;++mask) {
        Seq a(n); int m=mask; for(int& x:a){x=m%3;m/=3;}
        check_ordered(a,std::less<>{});check_ordered(a,std::greater<>{});check_histogram(a);++sequences;
        if(n<=4) small.push_back(a);
    }
    for(const auto& a:small) for(const auto& b:small) {check_lcs(a,b,std::equal_to<>{});++pairs;}
    std::mt19937 gen(113);
    for(int t=0;t<1700;++t) {
        Seq a(gen()%35),b(gen()%35);
        for(auto& x:a) x=gen()%8;
        for(auto& x:b) x=gen()%8;
        check_lcs(a,b,std::equal_to<>{});++pairs;
        if(t<200){check_ordered(a,std::less<>{});check_histogram(a);++sequences;}
    }
    struct Key {int k;}; auto by_key=[](auto x,auto y){return x.k<y.k;};
    CoordinateCompression keys(std::vector<Key>{ {1},{1},{0} },by_key);
    assert(keys.size()==2 && keys.rank(Key{1})==1 && !keys.contains(Key{2}));
    bool missing=false;
    try { (void)keys.rank(Key{2}); } catch(const std::out_of_range&) { missing=true; } assert(missing);
    std::vector<Key> keyseq{ {3},{1},{1},{2} };
    assert(lis_length(keyseq,LisOrder::nondecreasing,by_key)==3 && inversion_count(keyseq,by_key)==3);
    auto heterogeneous=[](Key a,int b){return a.k==b;};
    check_lcs(keyseq,Seq{1},heterogeneous);check_lcs(keyseq,Seq{2,2,3,0,1,1},heterogeneous);
    struct IntSized {
        Seq a;
        int size() const { return static_cast<int>(a.size()); }
        int operator[](std::size_t i) const { return a[i]; }
    };
    check_lcs(IntSized{ {2,1,3} },Seq{1,3},std::equal_to<>{});
    check_lcs(Seq{1,3},IntSized{ {2,1,3} },std::equal_to<>{});
    check_lcs(IntSized{},Seq{1,3},std::equal_to<>{});
    bool invalid=false;try{(void)sliding_argbest(Seq{},0);}catch(const std::invalid_argument&){invalid=true;}assert(invalid);
    bool negative=false;try{(void)largest_histogram_rectangle(Seq{2,-1});}catch(const std::invalid_argument&){negative=true;}assert(negative);
    auto hi=std::numeric_limits<std::uint64_t>::max();
    assert(largest_histogram_rectangle(std::vector{hi}).area==hi);
    bool overflow=false; try{(void)largest_histogram_rectangle(std::vector{hi,hi});}catch(const std::overflow_error&){overflow=true;}assert(overflow);
    Seq desc(100000);std::iota(desc.rbegin(),desc.rend(),0);
    auto ip=inversion_profile(desc);
    assert(ip.total==4999950000ULL && ip.greater_before.back()==99999 && ip.smaller_after.front()==99999);
    assert(lis_length(desc)==1 && lis_length(desc,LisOrder::strict,std::greater<>{})==desc.size());
    auto w=sliding_argbest(desc,1000);assert(w.size()==99001 && w.front()==999 && w.back()==99999);
    check_lcs(std::string("abracadabra"),std::string("cadabra"),std::equal_to<>{});
    std::cout<<sequences<<" sequences / "<<pairs<<" LCS pairs / 100k boundary OK\n";
}
