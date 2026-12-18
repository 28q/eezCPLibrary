#define PROBLEM "https://judge.yosupo.jp/problem/longest_increasing_subsequence"
#include "../../daily/algorithm/LongestIncreasingSubsequence.hpp"
#include <iostream>
#include <vector>
int main(){
    std::ios::sync_with_stdio(false); std::cin.tie(nullptr);
    int n; std::cin >> n;
    std::vector<int> a(n); for(int& x:a) std::cin >> x;
    const auto ids=eez::daily::longest_increasing_subsequence(a).indices;
    std::cout << ids.size() << '\n';
    for(auto i:ids) std::cout << i << ' ';
    std::cout << '\n';
}
