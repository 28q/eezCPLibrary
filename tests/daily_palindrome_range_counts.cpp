#include "../daily/string/PalindromeRangeCounts.hpp"
#include <cassert>
#include <random>
#include <string>
#include <string_view>
using namespace eez::daily;
using Z=std::size_t;
using Q=std::pair<Z,Z>;
using U=std::uint64_t;

template<class Seq>
void check(const Seq& s) {
    const Z n=s.size();
    std::vector<Q> queries;
    std::vector<U> expected;
    for (Z l=0;l<=n;++l) for (Z r=l;r<=n;++r) {
        U count=0;
        for (Z a=l;a<r;++a) for (Z b=a+1;b<=r;++b) {
            bool pal=true;
            for (Z k=0;k<(b-a)/2;++k) if (s[a+k]!=s[b-1-k]) { pal=false; break; }
            count+=pal;
        }
        queries.emplace_back(l,r);
        expected.push_back(count);
    }
    assert(palindrome_range_counts(s,queries)==expected);
    const Manacher m(s);
    std::reverse(queries.begin(),queries.end());
    std::reverse(expected.begin(),expected.end());
    assert(palindrome_range_counts(m,queries)==expected);
}
int main() {
    const Q sample[]={{0,1},{0,4},{1,3},{3,6},{3,5}};
    assert(palindrome_range_counts(std::string_view("caaaba"),sample)==std::vector<U>({1,7,3,4,2}));
    for (Z n=0;n<=9;++n) for (unsigned mask=0;mask<(1U<<n);++mask) {
        std::string s(n,'\0');
        for (Z i=0;i<n;++i) if ((mask>>i)&1) s[i]=static_cast<char>(255);
        check(s);
    }
    std::mt19937 rng(383);
    for (int i=0;i<2200;++i) {
        const std::int64_t tokens[]={std::numeric_limits<std::int64_t>::min(),-1,0,
                                    std::numeric_limits<std::int64_t>::max()};
        std::vector<std::int64_t> s(rng()%22);
        for (auto& a:s) a=tokens[rng()%4];
        check(s);
    }
    const Q bad[]={{1,0}};
    try { palindrome_range_counts(std::string_view("z"),bad); assert(false); }
    catch (const std::out_of_range&) {}
    const Z n=220000;
    std::vector<Q> q{{0,n}};
    for (int i=0;i<200000;++i) {
        const Z l=rng()%(n+1),r=rng()%(n+1);
        q.emplace_back(std::min(l,r),std::max(l,r));
    }
    const auto counts=palindrome_range_counts(std::string(n,'x'),q);
    for (Z i=0;i<q.size();++i) {
        const U len=q[i].second-q[i].first;
        assert(counts[i]==len*(len+1)/2);
    }
}
