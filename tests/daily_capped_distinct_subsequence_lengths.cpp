#include "../daily/string/CappedDistinctSubsequenceLengths.hpp"
#include <cassert>
#include <numeric>
#include <random>
#include <set>
#include <string_view>

using namespace eez::daily;
using U=std::uint64_t;
using Id=std::size_t;
using Tokens=std::vector<int>;

static void verify(const Tokens& text,Id k,U cap) {
    CappedDistinctSubsequenceLengths<int> x(k,cap);
    Tokens prefix;
    for (const auto c:text) {
        x.append(c);
        prefix.push_back(c);
        std::vector<std::set<Tokens>> words(k+1);
        for (unsigned mask=0;mask<(1U<<prefix.size());++mask) {
            Tokens word;
            for (Id i=0;i<prefix.size();++i) if ((mask>>i)&1) word.push_back(prefix[i]);
            if (word.size()<=k) words[word.size()].insert(std::move(word));
        }
        assert(x.size()==prefix.size());
        for (Id j=0;j<=k;++j) assert(x.count(j)==std::min<U>(words[j].size(),cap));
    }
}

static std::vector<U> canonical(const Tokens& text,Id k,Id alphabet,U cap) {
    const Id n=text.size();
    std::vector<std::vector<U>> dp(n+1,std::vector<U>(k+1));
    for (auto& row:dp) row[0]=std::min<U>(1,cap);
    std::vector<Id> next(alphabet,n);
    for (Id i=n;i-- >0;) {
        next[text[i]]=i;
        for (Id j:next) if (j!=n)
            for (Id len=1;len<=k;++len) {
                auto& old=dp[i][len];
                const auto add=dp[j+1][len-1];
                old=old>=cap-add ? cap : old+add;
            }
    }
    return dp[0];
}

static int contest(std::string_view s,U k) {
    CappedDistinctSubsequenceLengths<char> x(s.size(),k);
    for (const auto c:s) x.append(c);
    U cost=0;
    for (Id j=s.size()+1;j-- > 0;) {
        const auto copies=std::min(k,x.count(j));
        cost+=copies*(s.size()-j);
        k-=copies;
    }
    return k ? -1 : int(cost);
}

int main() {
    assert(contest("asdf",5)==4);
    assert(contest("aaaaa",6)==15);
    assert(contest("aaaaa",7)==-1);
    assert(contest("ajihiushda",100)==233);
    constexpr U max=std::numeric_limits<U>::max();
    for (unsigned x=1;x<256;++x) {
        Tokens text;
        for (unsigned b=x;b>1;b>>=1) text.push_back(b&1);
        verify(text,7,max);
        verify(text,7,3);
    }
    std::mt19937 rng(591183);
    for (int tr=0;tr<5100;++tr) {
        Tokens text(rng()%13);
        const int alphabet=1+rng()%9;
        for (auto& a:text) a=rng()%alphabet;
        verify(text,rng()%14,tr%3==0 ? max : U(rng()%77));
    }

    Tokens wide(150);
    std::iota(wide.begin(),wide.end(),0);
    for (int i=0;i<95;++i) wide.push_back(rng()%150);
    CappedDistinctSubsequenceLengths<int> profile(190,max);
    for (Id i=0;i<wide.size();++i) {
        profile.append(wide[i]);
        if (i%25==0 || i+1==wide.size()) {
            const Tokens p(wide.begin(),wide.begin()+i+1);
            const auto want=canonical(p,190,150,max);
            for (Id j=0;j<want.size();++j) assert(profile.count(j)==want[j]);
        }
    }
    assert(profile.count(63)==max);

    const auto parity=[](int a,int b){return a%2 < b%2;};
    CappedDistinctSubsequenceLengths<int,decltype(parity)> eq(5,9,parity);
    for (int i=0;i<5;++i) eq.append(2*i);
    for (int i=0;i<=5;++i) assert(eq.count(i)==1);
    CappedDistinctSubsequenceLengths<int> zero(0,100);
    zero.append(3);
    assert(zero.size()==1 && zero.count(0)==1);
    bool caught=false;
    try { (void)zero.count(1); } catch (const std::out_of_range&) { caught=true; }
    assert(caught);

    CappedDistinctSubsequenceLengths<int> long_run(60,1000);
    for (int i=0;i<200000;++i) long_run.append(47);
    for (int i=0;i<=60;++i) assert(long_run.count(i)==1);
}
