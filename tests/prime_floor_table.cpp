#include "../daily/math/PrimeFloorTable.hpp"
#include <cassert>
#include <cstddef>
#include <cstdint>
#include <iostream>
#include <limits>
#include <random>
#include <stdexcept>
#include <vector>

using eez::daily::PrimeFloorTable;
using eez::daily::prime_count;
using U = std::uint64_t;
using W = __int128_t;

struct Moments {
    W count, linear, square;
    Moments(W c, W l, W s) : count(c), linear(l), square(s) {}
    friend bool operator==(Moments, Moments) = default;
    friend Moments operator+(Moments a, Moments b) { return {a.count+b.count,a.linear+b.linear,a.square+b.square}; }
    friend Moments operator-(Moments a, Moments b) { return {a.count-b.count,a.linear-b.linear,a.square-b.square}; }
    friend Moments operator*(Moments a, Moments b) { return {a.count*b.count,a.linear*b.linear,a.square*b.square}; }
};

int main() {
    constexpr int bound = 1200000;
    std::vector<bool> prime(bound + 1, true);
    prime[0] = prime[1] = false;
    for (int p = 2; p*p <= bound; ++p)
        if (prime[p]) for (int j = p*p; j <= bound; j += p) prime[j] = false;
    std::vector<Moments> expected(bound + 1, Moments(0,0,0));
    std::vector<int> mod5(bound + 1), odd(bound + 1);
    for (int i = 1; i <= bound; ++i) {
        expected[i] = expected[i-1];
        mod5[i] = mod5[i-1];
        odd[i] = odd[i-1];
        if (prime[i]) {
            expected[i] = expected[i] + Moments(1,i,W(i)*i);
            mod5[i] = (mod5[i]+i) % 5;
            odd[i] += i % 2;
        }
    }
    const auto weight = [](U p) { return Moments(1,p,W(p)*p); };
    const auto prefix = [](U v) {
        const W x = v;
        return Moments(x-1,x*(x+1)/2-1,x*(x+1)*(2*x+1)/6-1);
    };
    const Moments zero(0,0,0);
    std::size_t queries = 0;
    std::mt19937 rng(138390);
    for (int t = 0; t <= 1300; ++t) {
        U n = t < 900 ? t : rng() % (bound+1);
        const PrimeFloorTable table(n, zero, weight, prefix);
        assert(table.at(0) == zero);
        U last = n + 1;
        for (std::size_t i = 0; i < table.size(); ++i) {
            const U x = table.quotient_at(i);
            assert(x && x < last && n / (n / x) == x);
            assert(table.at(x) == expected[x]);
            last = x;
            ++queries;
        }
        assert(table.at(n) == expected[n]);
        if (t % 8 == 0) assert(prime_count(n) == expected[n].count);
        if (t % 7 != 0) continue;
        struct Z {
            int x;
            explicit Z(int v) : x((v%5+5)%5) {}
            Z operator-(Z y) const { return Z(x-y.x); }
            Z operator*(Z y) const { return Z(x*y.x); }
        };
        const PrimeFloorTable mod(n, Z(0), [](U p) { return Z(p % 5); },
                                  [](U v) { return Z((v*(v+1)/2-1) % 5); });
        const PrimeFloorTable only_odd(n, 0, [](U p) { return int(p%2); },
                                      [](U v) { return int((v-1)/2); });
        for (std::size_t i = 0; i < table.size(); ++i) {
            const U x = table.quotient_at(i);
            assert(mod.at(x).x == mod5[x] && only_odd.at(x) == odd[x]);
        }
    }
    assert(prime_count(0,0) == 0 && prime_count(1,1) == 0);
    const PrimeFloorTable table(100, zero, weight, prefix, 19);
    assert(table.size() == 19 && table.at(100).count == 25);
    bool bad = false;
    try { (void)table.at(29); } catch (const std::out_of_range&) { bad = true; }
    assert(bad);
    bad = false;
    try { (void)table.at(101); } catch (const std::out_of_range&) { bad = true; }
    assert(bad);
    bad = false;
    try { (void)table.quotient_at(19); } catch (const std::out_of_range&) { bad = true; }
    assert(bad);
    bad = false;
    try { (void)prime_count(std::numeric_limits<U>::max(), 4); } catch (const std::length_error&) { bad = true; }
    assert(bad);
    assert(prime_count(100000000000ULL) == 4118054813ULL);
    std::cout << queries << " quotient moment vectors matched direct sieve\n";
}
