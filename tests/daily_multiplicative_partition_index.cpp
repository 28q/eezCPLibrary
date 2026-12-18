#include "../daily/math/MultiplicativePartitionIndex.hpp"
#include <array>
#include <cassert>
#include <cstdint>
#include <limits>

using namespace eez::daily;
using U=std::uint64_t;
using V=std::vector<U>;

static void literal(U n,U least,V& a,std::vector<V>& result) {
    if (n==1) { result.push_back(a);return; }
    for (U f=least;f<=n;++f) if (n%f==0) {
        a.push_back(f);
        literal(n/f,f,a,result);
        a.pop_back();
    }
}

int main() {
    for (U n=1;n<=2400;++n) {
        std::vector<V> all;
        V empty;
        literal(n,2,empty,all);
        MultiplicativePartitionIndex index(n),small(n,5);
        assert(index.number()==n&&index.count().value==all.size()&&!index.count().truncated);
        assert(small.count().value==std::min<std::size_t>(5,all.size()));
        assert(small.count().truncated==(all.size()>5));
        for (std::size_t j=0;j<all.size();++j) {
            assert(index.kth(j)==all[j]&&index.rank_of(all[j])==j);
            if (j<5) assert(small.kth(j)==all[j]&&small.rank_of(all[j])==j);
            else assert(!small.kth(j)&&!small.rank_of(all[j]));
        }
        assert(!index.kth(all.size())&&!index.rank_of(V{1,n}));
        assert(!index.rank_of(V{n,2}));
    }
    // If all prime factors are distinct, each set partition makes a single product multiset.
    const V primes{2,3,5,7,11,13,17,19,23};
    auto squarefree=MultiplicativePartitionIndex::from_prime_factors(primes);
    std::array<std::array<U,10>,10> stirling{};
    stirling[0][0]=1;
    for (unsigned n=1;n<=9;++n)
        for (unsigned j=1;j<=n;++j) stirling[n][j]=stirling[n-1][j-1]+j*stirling[n-1][j];
    U bell=0;
    for (const auto s:stirling[9]) bell+=s;
    assert(squarefree.count().value==bell&&!squarefree.count().truncated);
    for (U k:{U{0},U{500},bell-1}) assert(squarefree.rank_of(*squarefree.kth(k))==k);
    // Powers of two reduce to additive partitions of the exponent.
    auto power=MultiplicativePartitionIndex::from_prime_factors(V(63,2));
    std::array<U,64> counts{};
    counts[0]=1;
    for (unsigned part=1;part<=63;++part)
        for (unsigned sum=part;sum<=63;++sum) counts[sum]+=counts[sum-part];
    assert(power.number()==(U{1}<<63)&&power.count().value==counts[63]&&!power.count().truncated);
    assert(power.kth(0)==V(63,2)&&power.kth(counts[63]-1)==V{U{1}<<63});
    const U large_prime=18446744073709551557ULL;
    auto prime=MultiplicativePartitionIndex::from_prime_factors(V{large_prime});
    assert(prime.count().value==1&&prime.kth(0)==V{large_prime});
    try { (void)MultiplicativePartitionIndex::from_prime_factors(V{2,large_prime});assert(false); }
    catch (const std::overflow_error&) {}
    try { (void)MultiplicativePartitionIndex(large_prime,100,100,11);assert(false); }
    catch (const std::length_error&) {}
    try { (void)MultiplicativePartitionIndex(48,100,1).count();assert(false); }
    catch (const std::length_error&) {}
    try { (void)MultiplicativePartitionIndex(0);assert(false); }
    catch (const std::invalid_argument&) {}
}
