#define PROBLEM "https://judge.yosupo.jp/problem/bernoulli_number"
#include "../../daily/fps/fps998.hpp"
#include "../../daily/math/BernoulliNumbers.hpp"
#include <cstddef>
#include <iostream>

int main() {
    using namespace eez::daily;
    std::ios::sync_with_stdio(false);
    std::cin.tie(nullptr);
    std::size_t n;
    if (!(std::cin >> n)) return 0;
    const auto ans = bernoulli_numbers<fps998::mint>(n+1,[](const auto& p,std::size_t m) {
        return fps998::inv(p,m);
    });
    for(std::size_t i=0;i<ans.size();++i) {
        if(i) std::cout << ' ';
        std::cout << ans[i].val();
    }
    std::cout << '\n';
}
