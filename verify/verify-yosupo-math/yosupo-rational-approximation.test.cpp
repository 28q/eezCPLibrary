#define PROBLEM "https://judge.yosupo.jp/problem/rational_approximation"
#include "../../daily/math/BoundedRationalNeighbors.hpp"

#include <iostream>

int main() {
    std::ios::sync_with_stdio(false);
    std::cin.tie(nullptr);
    int t;
    if (!(std::cin>>t)) return 0;
    while(t--) {
        std::uint64_t n,x,y;
        std::cin>>n>>x>>y;
        auto [lo,hi]=eez::daily::bounded_rational_neighbors(x,y,n,n);
        std::cout<<lo.numerator<<' '<<lo.denominator<<' '
                 <<hi.numerator<<' '<<hi.denominator<<'\n';
    }
}
