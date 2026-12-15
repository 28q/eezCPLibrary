#define PROBLEM "https://judge.yosupo.jp/problem/suffixarray"
#include "../../daily/string/SuffixIndex.hpp"

#include <iostream>
#include <string>

int main() {
    std::ios::sync_with_stdio(false);
    std::cin.tie(nullptr);
    std::string s;
    if (!(std::cin>>s)) return 0;
    eez::daily::SuffixIndex index(s);
    auto sa=index.suffix_array();
    for(std::size_t i=0;i<sa.size();++i)
        std::cout<<sa[i]<<(i+1==sa.size()?'\n':' ');
}
