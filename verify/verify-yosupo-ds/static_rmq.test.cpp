#define PROBLEM "https://judge.yosupo.jp/problem/staticrmq"
#include <iostream>
#include <utility>
#include <vector>
#include "../../daily/data-structure/RangeExtremumIndex.hpp"

int main() {
    std::ios::sync_with_stdio(false);
    std::cin.tie(nullptr);
    int n,q;
    if (!(std::cin>>n>>q)) return 0;
    std::vector<int> a(n);
    for (int& x:a) std::cin>>x;
    const eez::daily::RangeExtremumIndex index(std::move(a));
    while (q--) {
        int l,r;
        std::cin>>l>>r;
        std::cout<<index.values()[*index.arg_extremum(l,r)]<<'\n';
    }
}
