#include "../daily/data-structure/SmallAlphabetRangePairs.hpp"
#include <algorithm>
#include <cassert>
#include <cstdint>
#include <numeric>
#include <random>
#include <vector>

using eez::daily::SmallAlphabetRangePairs;
void validate(SmallAlphabetRangePairs& ds, const std::vector<unsigned>& a,
              std::size_t l, std::size_t r) {
    const unsigned k = ds.alphabet_size();
    std::vector<std::uint64_t> count(k), matrix(k*k);
    std::uint64_t inversion = 0;
    for (auto i = l; i < r; ++i) {
        ++count[a[i]];
        for (auto j = i+1; j < r; ++j) {
            ++matrix[a[i]*k+a[j]];
            inversion += a[i] > a[j];
        }
    }
    auto s = ds.query(l,r);
    assert(s.counts() == count && s.inversions() == inversion);
    for (unsigned i = 0; i < k; ++i)
        for (unsigned j = 0; j < k; ++j) assert(s.pairs(i,j) == matrix[i*k+j]);
}
int main() {
    std::mt19937 gen(1273523);
    for (unsigned t = 0; t < 600; ++t) {
        const unsigned k = 1 + gen()%12;
        const std::size_t n = t % 75;
        std::vector<unsigned> a(n), mapping(k);
        for (auto& x : a) x = gen()%k;
        SmallAlphabetRangePairs ds(k,a,1+gen()%17);
        for (int iter = 0; iter < 100; ++iter) {
            auto l = gen()%(n+1), r = gen()%(n+1);
            if (r < l) std::swap(l,r);
            if (iter%13 == 0) l = 0, r = n;
            if (iter%3 == 0) {
                const auto old = ds.query(l,r);
                const auto saved = old.inversions();
                if (iter%9 == 0) {
                    const unsigned x = gen()%k;
                    ds.fill(l,r,x);
                    std::fill(a.begin()+l,a.begin()+r,x);
                } else {
                    for (auto& x : mapping) x = gen()%k;
                    ds.relabel(l,r,mapping);
                    for (auto i = l; i < r; ++i) a[i] = mapping[a[i]];
                }
                assert(old.inversions() == saved);
            }
            if (iter%3 == 2) {
                l = gen()%(n+1); r = gen()%(n+1);
                if (r < l) std::swap(l,r);
            }
            validate(ds,a,l,r);
        }
        validate(ds,a,0,n);
    }

    std::vector<unsigned> order(64);
    std::iota(order.rbegin(),order.rend(),0u);
    SmallAlphabetRangePairs upper(64,order,9);
    assert(upper.query(0,64).inversions() == 2016);
    const auto& temporary_counts = upper.query(0,64).counts();
    assert(temporary_counts.size() == 64 && temporary_counts[63] == 1);
    upper.relabel(0,64,order);
    assert(upper.query(0,64).inversions() == 0);
    upper.fill(1,63,5);
    assert(upper.query(0,64).pairs(5,5) == 1891);
    try { upper.relabel(0,63,{0}); assert(false); }
    catch (const std::invalid_argument&) {}
    order.front() = 64;
    try { upper.relabel(0,64,order); assert(false); }
    catch (const std::out_of_range&) {}
    assert(upper.query(0,64).pairs(5,5) == 1891);

    const std::size_t n = 200000, middle = n/2;
    std::vector<unsigned> binary(n);
    std::fill(binary.begin(),binary.begin()+middle,1);
    SmallAlphabetRangePairs big(2,binary);
    assert(big.query(0,n).inversions() == std::uint64_t(middle)*middle);
    big.relabel(0,n,{1,0});
    assert(big.query(0,n).inversions() == 0);
    for (std::size_t i = 0; i < middle; ++i) {
        // Paired flips compose to the identity; query between them on first/last few.
        const std::size_t l = (i*23)%middle, r = n - (i*17)%middle;
        if (i == 0) validate(big,{0,0},0,2);
        big.relabel(l,r,{1,0});
        if (i < 10) {
            const auto v = big.query(l,r);
            assert(v.inversions() == std::uint64_t(middle-l)*(r-middle));
        }
        big.relabel(l,r,{1,0});
    }
    assert(big.query(0,n).inversions() == 0);
}
