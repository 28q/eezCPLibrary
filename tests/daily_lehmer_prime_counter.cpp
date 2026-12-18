#include "../daily/math/LehmerPrimeCounter.hpp"
#include <cassert>
#include <random>

using namespace eez::daily;
using U=std::uint64_t;

int main() {
    constexpr unsigned limit=5000000;
    // Sieve with smallest prime factor, independent of the tested wheel/recursion and prime sieve.
    std::vector<unsigned> sp(limit+1),primes,pi(limit+1);
    for (unsigned n=2;n<=limit;++n) {
        if (!sp[n]) { sp[n]=n;primes.push_back(n); }
        for (const auto p:primes) {
            if (p>sp[n]||p>limit/n) break;
            sp[n*p]=p;
        }
        pi[n]=static_cast<unsigned>(primes.size());
    }
    LehmerPrimeCounter a(1000000000ULL),uncached(1000000000ULL,4000000,0),
                       tiny(63,63,2),empty(0,0);
    for (U n=0;n<=63;++n) assert(tiny.count(n)==pi[n]);
    assert(empty.count(0)==0&&empty.count_range(0,0)==0);
    assert(tiny.count_range(12,12)==0&&tiny.count_range(13,13)==1);
    const auto cache_guard=a.count(999999937);
    std::mt19937 rng(888730);
    for (int z=0;z<2600;++z) {
        const U x=rng()%(limit+1),y=rng()%(limit+1);
        assert(a.count(x)==pi[x]);
        assert(a.count_range(x,y)==(x<=y?pi[y]-(x?pi[x-1]:0):0));
        if (z%13==0) assert(uncached.count(x)==pi[x]);
    }
    assert(a.count(999999937)==cache_guard&&a.count(1000000000)==50847534);
    LehmerPrimeCounter wide(100000000000ULL,4000000,7);
    assert(wide.count(1000000000)==50847534);
    assert(wide.count(10000000000ULL)==455052511);
    assert(wide.count(100000000000ULL)==4118054813);
    assert(wide.count_range(10000000001ULL,100000000000ULL)==4118054813ULL-455052511);
    try { (void)tiny.count(64);assert(false); }
    catch (const std::out_of_range&) {}
    try { (void)LehmerPrimeCounter(100000000000ULL,10);assert(false); }
    catch (const std::length_error&) {}
}
