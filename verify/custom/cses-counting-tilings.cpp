// Local sample verifier for https://cses.fi/problemset/task/2181/
#include "../../daily/dp/GridDimerCover.hpp"
#include "../../daily/math/ModInt.hpp"
#include <algorithm>
#include <cstddef>
#include <iostream>
#include <string>
#include <vector>

int main() {
    std::ios::sync_with_stdio(false);
    std::cin.tie(nullptr);
    std::size_t n,m;
    if(!(std::cin>>n>>m)) return 0;
    if(n<m) std::swap(n,m);
    using F=eez::daily::ModInt<1000000007>;
    std::cout<<eez::daily::count_domino_tilings<F>(std::vector<std::string>(n,std::string(m,'.'))) << '\n';
}
