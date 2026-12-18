#include "../daily/string/RepeatedSubsequenceCounter.hpp"
#include <cassert>
#include <random>
#include <string>
using R=eez::daily::RepeatedSubsequenceCounter;
using U=R::U;

U expanded(std::string_view a,std::string_view b,unsigned blocks) {
    std::string full;
    for (unsigned i=0;i<blocks;++i) full+=a;
    // Match each next copy by a direct subsequence position search in the materialized input.
    U copies=0;
    std::size_t i=0;
    for (;;) {
        for (auto c:b) {
            auto p=full.find(c,i);
            if (p==std::string::npos) return copies;
            i=p+1;
        }
        ++copies;
    }
}
int main() {
    assert(R("acb","ab").count(4).value/2==2);
    assert(R("acb","acb").count(1).value==1);
    std::mt19937 rng(90347);
    const unsigned char chars[]={0,'a','b',150,255};
    for (int t=0;t<4900;++t) {
        std::string a(rng()%14,'a'),b(1+rng()%10,'a');
        for (auto& c:a) c=static_cast<char>(chars[rng()%5]);
        for (auto& c:b) c=static_cast<char>(chars[rng()%5]);
        const R r(a,b);
        std::vector<U> expected;
        for (unsigned k=0;k<=120;++k) {
            expected.push_back(expanded(a,b,k));
            const auto p=r.count(k);
            assert(!p.overflow && p.value==expected.back());
        }
        for (unsigned k=0;k<=12;++k) {
            const auto it=std::lower_bound(expected.begin(),expected.end(),k);
            const auto p=r.minimum_base_copies(k);
            if (it==expected.end()) assert(!p);
            else assert(p==U(it-expected.begin()));
        }
    }
    constexpr auto m=std::numeric_limits<U>::max();
    const R twice("xx","x"),half("x","xx"),absent("x","xy");
    assert(twice.count(m/2).value==m-1 && !twice.count(m/2).overflow);
    assert(twice.count(m/2+1).value==m && twice.count(m/2+1).overflow);
    assert(twice.minimum_base_copies(m)==m/2+1);
    assert(half.count(m).value==m/2 && !half.minimum_base_copies(m/2+1));
    assert(absent.count(m).value==0 && !absent.minimum_base_copies(1));
    assert(R("x","x").count(m).value==m && !R("x","x").count(m).overflow);
    const R long_cycle("x",std::string(240001,'x'));
    assert(long_cycle.count(m).value==m/240001);
    assert(long_cycle.minimum_base_copies(m/240001)==(m/240001)*240001);
    assert(!long_cycle.minimum_base_copies(m/240001+1));
    try { R bad("x",""); assert(false); } catch (const std::invalid_argument&) {}
}
