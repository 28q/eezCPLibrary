#define PROBLEM "https://judge.yosupo.jp/problem/composition_of_formal_power_series"
#include "../../daily/fps/SeriesComposition.hpp"
#include <iostream>

int main() {
    std::ios::sync_with_stdio(false);
    std::cin.tie(nullptr);
    using namespace eez::daily::fps998;
    std::size_t n;
    if (!(std::cin>>n)) return 0;
    auto read=[&]() {
        Series f(n);
        for (auto& a:f) { unsigned v; std::cin>>v; a=v; }
        return f;
    };
    const auto f=read();
    const auto g=read();
    const auto y=compose(f,g,n);
    for (std::size_t i=0;i<n;++i) std::cout<<y[i].val()<<(i+1==n?'\n':' ');
}
