#include "../daily/data-structure/DynamicSubarrayBudget.hpp"
#include <algorithm>
#include <cassert>
#include <cstdint>
#include <limits>
#include <random>
#include <vector>

using eez::daily::DynamicSubarrayBudget;
using U = std::uint64_t;
constexpr U top = std::numeric_limits<U>::max();

void verify(const DynamicSubarrayBudget& ds,const std::vector<U>& a,
            std::size_t l,std::size_t r,unsigned k) {
    std::size_t start = l, best = 0;
    U count = 0;
    for (auto i = l; i < r; ++i) {
        U rem = k;
        for (auto j = i; j < r; ++j) {
            if (a[j] > rem) break;
            rem -= a[j];
            ++count;
            if (j+1-i > best) best = j+1-i, start = i;
        }
    }
    const auto x = ds.query(l,r,k);
    assert(x.count == count && bool(x.longest) == bool(best));
    if (best) assert(x.longest->l == start && x.longest->r == start+best);
}

int main() {
    for (unsigned code = 0; code < 729; ++code) {
        std::vector<U> a(6);
        auto m = code;
        for (auto& x : a) x = m%3, m /= 3;
        const DynamicSubarrayBudget ds(a,6,1+code%8);
        for (std::size_t l = 0; l <= a.size(); ++l)
            for (std::size_t r = l; r <= a.size(); ++r)
                for (unsigned k = 0; k <= 6; ++k) verify(ds,a,l,r,k);
    }
    std::mt19937 gen(7357857);
    for (unsigned run = 0; run < 600; ++run) {
        const std::size_t n = gen()%65;
        const unsigned cap = gen()%20;
        const auto value = [&]() -> U {
            switch (gen()%5) {
                case 0: return top;
                case 1: return cap+1;
                case 2: return 0;
                default: return gen()%12;
            }
        };
        std::vector<U> a(n);
        for (auto& x : a) x = value();
        DynamicSubarrayBudget ds(a,cap,1+gen()%24);
        for (unsigned iter = 0; iter < 75; ++iter) {
            if (n && iter%3 == 0) {
                const auto i = gen()%n;
                ds.set(i,a[i] = value());
                assert(ds.get(i) == a[i]);
            }
            auto l = gen()%(n+1), r = gen()%(n+1);
            if (l > r) std::swap(l,r);
            if (iter%7 == 0) l = 0, r = n;
            verify(ds,a,l,r,gen()%(cap+1));
        }
    }
    DynamicSubarrayBudget maximum({top,63,0,1,64,top},64,2);
    assert(maximum.query(0,6,64).count == 7);
    assert(maximum.query(0,6,64).longest->l == 1 && maximum.query(0,6,64).longest->r == 4);
    maximum.set(0,0);
    assert(maximum.query(0,6,64).longest->r == 4);
    try { maximum.set(6,1); assert(false); }
    catch (const std::out_of_range&) {}
    try { (void)maximum.query(0,6,65); assert(false); }
    catch (const std::out_of_range&) {}
    try { (void)maximum.query(2,1,0); assert(false); }
    catch (const std::out_of_range&) {}
    try { (void)DynamicSubarrayBudget({},65); assert(false); }
    catch (const std::invalid_argument&) {}
    try { (void)DynamicSubarrayBudget({},0,0); assert(false); }
    catch (const std::invalid_argument&) {}

    const std::size_t n = 140000;
    DynamicSubarrayBudget large(std::vector<U>(n,0),4);
    assert(large.query(0,n,0).count == U(n)*(n+1)/2);
    for (std::size_t i = 0; i < n; i += 5000) large.set(i,top);
    const auto result = large.query(0,n,4);
    assert(result.count == (n/5000)*U(4999)*5000/2);
    assert(result.longest->l == 1 && result.longest->r == 5000);
}
