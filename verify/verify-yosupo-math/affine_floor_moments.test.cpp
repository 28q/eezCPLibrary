#define PROBLEM "https://judge.yosupo.jp/problem/sum_of_floor_of_linear"
#include <iostream>
#include <limits>
#include "../../daily/math/AffineFloorMoments.hpp"

int main() {
    using U = std::uint64_t;
    std::ios::sync_with_stdio(false);
    std::cin.tie(nullptr);
    int t;
    if (!(std::cin >> t)) return 0;
    while (t--) {
        U n,m;
        std::int64_t a,b;
        std::cin >> n >> m >> a >> b;
        // The stock problem's nonnegative sum is strictly below this modulus.
        std::cout << eez::daily::affine_floor_moments(n,m,a,b,std::numeric_limits<U>::max()).sum << '\n';
    }
}
