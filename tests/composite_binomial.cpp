#include <cassert>
#include <cstdint>
#include <limits>
#include <stdexcept>
#include <vector>
#include "../daily/math/CompositeBinomial.hpp"

using Plan = eez::daily::CompositeBinomial;
using U = Plan::Word;
using W = __uint128_t;

void pascal(U m, int n_max) {
    const Plan full(m), direct(m, 0, n_max), mixed(m, 7, n_max);
    std::vector<U> row(n_max+1);
    row[0] = 1 % m;
    for (int n = 0; n <= n_max; ++n) {
        for (int k = 0; k <= n; ++k) {
            assert(full.choose(n,k) == row[k]);
            assert(direct.choose(n,k) == row[k]);
            assert(mixed.choose(n,k) == row[k]);
        }
        assert(full.choose(n,n+1) == 0);
        if (n < n_max)
            for (int k = n+1; k > 0; --k) row[k] = U((W(row[k])+row[k-1]) % m);
    }
}

int main() {
    for (U m = 1; m <= 300; ++m) pascal(m, 39);
    constexpr U max = std::numeric_limits<U>::max();
    const U mods[] = {512, 59049, 720720, 999983, 1'000'000,
                      U(1) << 63, 18446744073709551557ULL, max};
    for (U m : mods) {
        pascal(m, 60);
        const Plan ctx(m);
        assert(ctx.modulus() == m);
        for (U n : {max, max-1, max/2}) {
            assert(ctx.choose(n,0) == 1);
            assert(ctx.choose(n,1) == n % m);
            assert(ctx.choose(n,n-2) == U(W(n)*(n-1)/2 % m));
            assert(ctx.choose(n,2) == U(W(n)*(n-1)/2 % m));
        }
    }
    assert(Plan(2, 0, 0).choose(100, 1) == 0); // Valuation bypass.
    assert(Plan(2, 2, 0).choose(99, 1) == 1);
    try { (void)Plan(2, 1, 0).choose(99, 1); assert(false); }
    catch (const std::length_error&) {}
    try { (void)Plan(0); assert(false); }
    catch (const std::invalid_argument&) {}
}
