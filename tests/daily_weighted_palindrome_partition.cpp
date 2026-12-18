#include "../daily/string/WeightedPalindromePartition.hpp"
#include <cassert>
#include <random>
#include <string>

using namespace eez::daily;
using I = std::int64_t;
using Costs = std::vector<std::optional<I>>;

static std::optional<I> oracle(std::string_view s,const Costs& costs) {
    const auto n = s.size();
    std::vector<std::vector<bool>> pal(n,std::vector<bool>(n));
    Costs dp(n+1);
    dp[0]=0;
    for (std::size_t r=0; r<n; ++r) {
        for (std::size_t l=0; l<=r; ++l) {
            pal[l][r]=s[l]==s[r] && (r-l<2 || pal[l+1][r-1]);
            if (!pal[l][r] || !dp[l] || !costs[l]) continue;
            const I next=*dp[l]+*costs[l];
            if (!dp[r+1] || next<*dp[r+1]) dp[r+1]=next;
        }
    }
    return dp.back();
}

static void verify(std::string_view s,const Costs& costs,std::optional<I> want) {
    const auto got=weighted_palindrome_partition(s,costs);
    assert(got.has_value()==want.has_value());
    if (!got) return;
    assert(got->cost==want);
    const auto& b=got->boundaries;
    assert(!b.empty() && b.front()==0 && b.back()==s.size());
    I sum=0;
    for (std::size_t i=1; i<b.size(); ++i) {
        const auto l=b[i-1],r=b[i];
        assert(l<r && r<=s.size() && costs[l]);
        sum+=*costs[l];
        for (std::size_t k=0; k<(r-l)/2; ++k) assert(s[l+k]==s[r-1-k]);
    }
    assert(sum==got->cost);
}

int main() {
    verify("",{},0);
    verify("aab",{0,1,1},1);
    verify("a",{0},0);
    verify("ab",{0,1},1);
    verify("aba",{0,-100,-100},-200);
    verify("ab",{0,std::nullopt},std::nullopt);
    verify("a",{std::nullopt},std::nullopt);
    for (unsigned n=0; n<=6; ++n) {
        unsigned profiles=1;
        for (unsigned i=0; i<n; ++i) profiles*=3;
        for (unsigned mask=0; mask<(1U<<n); ++mask) {
            std::string s(n,'a');
            for (unsigned i=0; i<n; ++i) s[i]+= (mask>>i)&1;
            for (unsigned p=0; p<profiles; ++p) {
                Costs c(n);
                unsigned x=p;
                for (unsigned i=0; i<n; ++i,x/=3) {
                    if (x%3==0) c[i]=I(1+i);
                    if (x%3==1) c[i]=-I(1+i);
                }
                verify(s,c,oracle(s,c));
            }
        }
    }

    std::mt19937 rng(53132);
    for (int t=0; t<9700; ++t) {
        const auto n=rng()%77;
        std::string s(n,'a');
        Costs c(n);
        const auto alpha=1+rng()%8;
        for (std::size_t i=0; i<n; ++i) {
            if (t%5==0) s[i]+=(i%7)%alpha; else s[i]+=rng()%alpha;
            if (rng()%5) c[i]=t%7 ? I(rng()%201)-100 : (I(rng()%3)-1)*1000000000000LL;
        }
        verify(s,c,oracle(s,c));
    }
    bool caught=false;
    try { (void)weighted_palindrome_partition("a",Costs{}); }
    catch (const std::invalid_argument&) { caught=true; }
    assert(caught);
    caught=false;
    try { (void)weighted_palindrome_partition("A",Costs{0}); }
    catch (const std::invalid_argument&) { caught=true; }
    assert(caught);
    caught=false;
    try { (void)weighted_palindrome_partition("a",Costs{1000000000001LL}); }
    catch (const std::invalid_argument&) { caught=true; }
    assert(caught);

    const std::size_t n=300000;
    std::string s(n,'a');
    Costs c(n);
    I answer=0;
    for (std::size_t i=0; i<n; ++i)
        if (i%4==0) { c[i]=-1000000000000LL; answer+=*c[i]; }
        else if (i%4==1) c[i]=1000000000000LL;
    verify(s,c,answer);
    for (std::size_t i=1;i<n;i+=2) s[i]='b';
    verify(s,Costs(n,-1),-I(n));
}
