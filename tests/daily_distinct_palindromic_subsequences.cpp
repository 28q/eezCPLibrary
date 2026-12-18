#include "../daily/string/DistinctPalindromicSubsequences.hpp"
#include <algorithm>
#include <cassert>
#include <random>
#include <set>
#include <span>
#include <cstdlib>
#include <string>
#include <string_view>
using P=eez::daily::DistinctPalindromicSubsequences;
using U=std::uint64_t;
using Z=std::size_t;
U brute(std::span<const int> a) {
    std::set<std::vector<int>> distinct;
    for (unsigned m=1;m<(1U<<a.size());++m) {
        std::vector<int> w;
        for (Z i=0;i<a.size();++i) if ((m>>i)&1U) w.push_back(a[i]);
        if (std::equal(w.begin(),w.end(),w.rbegin())) distinct.insert(std::move(w));
    }
    return distinct.size();
}
int main() {
    using namespace std::literals;
    assert(P("bccb"sv).count()==6);
    assert(P("abcdabcdabcdabcdabcdabcdabcdabcddcbadcbadcbadcbadcbadcbadcbadcba"sv).count()==104860361);
    constexpr U top=std::numeric_limits<U>::max();
    std::mt19937 rng(498843);
    for (int t=0;t<4500;++t) {
        std::vector<int> s(rng()%13);
        for (auto& x:s) x=int(rng()%7)-3;
        const U mod=(t%3==0?top:t%3==1?top-28:1+rng()%180U);
        const P idx(s,mod);
        for (Z l=0;l<=s.size();++l) for (Z r=l;r<=s.size();++r)
            assert(idx.count(l,r)==brute(std::span(s).subspan(l,r-l))%mod);
        assert(idx.count()==idx.count(0,s.size()));
    }
    std::vector<int> mirror;
    for (int i=0;i<80;++i) mirror.push_back(i);
    for (int i=79;i>=0;--i) mirror.push_back(i);
    assert(P(mirror,top).count()==131070 && P(mirror,top-28).count()==3801086);
    const auto eq=[](int a,int b){return std::abs(a)<std::abs(b);};
    const std::vector<int> tokens={-1,2,1,-2,1}, normalized={1,2,1,2,1};
    assert(P(tokens,top,eq).count()==brute(normalized));
    try { P bad("abc"sv,0); assert(false); } catch (const std::invalid_argument&) {}
    try { P("abc"sv).count(3,2); assert(false); } catch (const std::out_of_range&) {}
    const P solid(std::string(2300,'a'));
    assert(solid.count()==2300 && solid.count(1,2300)==2299);
}
