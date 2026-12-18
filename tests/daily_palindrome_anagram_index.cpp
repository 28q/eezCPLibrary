#include "../daily/string/PalindromeAnagramIndex.hpp"
#include <algorithm>
#include <cassert>
#include <random>
#include <string>
#include <string_view>
using P=eez::daily::PalindromeAnagramIndex;
using Z=std::size_t;

template<class Seq>
void check(const Seq& s) {
    const P p(s);
    P::Summary even,pal;
    auto take=[](P::Summary& a,Z l,Z r) {
        ++a.count;
        if (!a.longest || r-l>a.longest->second-a.longest->first)
            a.longest=P::Window{l,r};
    };
    for (Z l=0;l<=s.size();++l) {
        std::map<std::ranges::range_value_t<Seq>,unsigned> freq;
        for (Z r=l;r<=s.size();++r) {
            if (r>l) ++freq[s[r-1]];
            unsigned odd=0;
            for (auto [x,c]:freq) odd+=c%2;
            assert(p.odd_count(l,r)==odd && p.minimum_changes(l,r)==odd/2);
            if (r!=l && !odd) take(even,l,r);
            if (r!=l && odd<=1) take(pal,l,r);
        }
    }
    const auto a=p.all_even(),b=p.rearrangeable();
    assert(a.count==even.count && a.longest==even.longest);
    assert(b.count==pal.count && b.longest==pal.longest);
}
int main() {
    auto even=[](std::string_view p){return P(p).all_even().count;};
    auto pal=[](std::string_view p){return P(p).rearrangeable().count;};
    assert(even("20230322")==4);
    assert(even("0112223333444445555556666666777777778888888889999999999")==185);
    assert(even("3141592653589793238462643383279502884197169399375105820974944")==9);
    assert(pal("aba")==4 && pal("aabb")==9 && pal("he")==2);

    std::mt19937 rng(102601);
    for (int i=0;i<3800;++i) {
        std::vector<std::int64_t> s(rng()%28);
        for (auto& c:s) c=int(rng()%int(1+i%23))-20;
        check(s);
    }
    std::string all(64,'\0');
    for (int i=0;i<64;++i) all[i]=static_cast<char>(i+128);
    check(all);
    all.push_back('x');
    try { P bad(all); assert(false); } catch (const std::invalid_argument&) {}
    constexpr P::U n=200000;
    const P long_run(std::string(n,'z'));
    assert(long_run.all_even().count==(n/2)*(n/2));
    assert(long_run.rearrangeable().count==n*(n+1)/2);
}
