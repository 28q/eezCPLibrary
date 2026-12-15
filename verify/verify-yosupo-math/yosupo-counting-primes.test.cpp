#define PROBLEM "https://judge.yosupo.jp/problem/counting_primes"
#include "../../daily/math/PrimeFloorTable.hpp"
#include <cstdint>
#include <iostream>

int main() {
    std::uint64_t n;
    if (std::cin >> n) std::cout << eez::daily::prime_count(n) << '\n';
}
