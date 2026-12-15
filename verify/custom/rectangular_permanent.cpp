#include <iostream>
#include <limits>
#include <vector>
#include "../../daily/convolution/ntt998.hpp"
#include "../../daily/linear-algebra/RectangularPermanent.hpp"

int main() {
    using eez::daily::ntt998::mint;
    std::ios::sync_with_stdio(false);
    std::cin.tie(nullptr);
    std::size_t m,n;
    int with_gradient;
    while (std::cin>>m>>n>>with_gradient) {
        if (n && m>std::numeric_limits<std::size_t>::max()/n) return 1;
        std::vector<mint> a(m*n);
        for (auto& x:a) { long long v; if (!(std::cin>>v)) return 1; x=v; }
        const auto p=eez::daily::rectangular_permanent<mint>(m,n,a,0,1,with_gradient!=0);
        std::cout<<p.value.val();
        for (const auto x:p.gradient) std::cout<<' '<<x.val();
        std::cout<<'\n';
    }
}
