#include "../../daily/graph/CertifiedMinimumMeanCycle.hpp"

#include <algorithm>
#include <iostream>
#include <string>

static std::string decimal(__int128 x) {
    const bool negative = x < 0;
    auto v = static_cast<__uint128_t>(x);
    if (negative) v = -v;
    std::string s;
    do {
        s.push_back(static_cast<char>('0' + v % 10));
        v /= 10;
    } while (v);
    if (negative) s.push_back('-');
    std::reverse(s.begin(), s.end());
    return s;
}

int main() {
    std::ios::sync_with_stdio(false);
    std::cin.tie(nullptr);
    int n, m;
    while (std::cin >> n >> m) {
        if (n < 0 || m < 0) return 1;
        std::vector<eez::daily::MeanCycleEdge> edges(m);
        for (auto& [u,v,w] : edges) if (!(std::cin >> u >> v >> w)) return 1;
        const auto ans = eez::daily::certified_minimum_mean_cycle(n, edges);
        if (!ans) {
            std::cout << "acyclic\n";
            continue;
        }
        std::cout << decimal(ans->numerator) << ' ' << ans->denominator << ' ' << ans->cycle.size();
        for (int e : ans->cycle) std::cout << ' ' << e;
        for (auto x : ans->potential) std::cout << ' ' << decimal(x);
        std::cout << '\n';
    }
}
