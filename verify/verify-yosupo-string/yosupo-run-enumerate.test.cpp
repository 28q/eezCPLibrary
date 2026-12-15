#define PROBLEM "https://judge.yosupo.jp/problem/runenumerate"
#include "../../daily/string/Runs.hpp"

#include <iostream>
#include <string>

int main() {
    std::ios::sync_with_stdio(false);
    std::cin.tie(nullptr);
    std::string s;
    if (!(std::cin>>s)) return 0;
    auto runs=eez::daily::enumerate_runs(s);
    std::cout<<runs.size()<<'\n';
    for(auto [p,l,r]:runs) std::cout<<p<<' '<<l<<' '<<r<<'\n';
}
