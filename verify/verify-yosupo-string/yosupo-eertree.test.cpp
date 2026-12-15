#define PROBLEM "https://judge.yosupo.jp/problem/eertree"
#include "../../daily/string/Eertree.hpp"

#include <iostream>
#include <string>

int main() {
    std::ios::sync_with_stdio(false);
    std::cin.tie(nullptr);
    std::string s;
    if (!(std::cin>>s)) return 0;
    eez::daily::Eertree tree(s.size());
    std::vector<int> suffix;
    suffix.reserve(s.size());
    for(char c:s) suffix.push_back(tree.append(c)-1);
    std::cout<<tree.distinct_count()<<'\n';
    for(int id=2;id<tree.distinct_count()+2;++id)
        std::cout<<tree.parent(id)-1<<' '<<tree.suffix_link(id)-1<<'\n';
    for(std::size_t i=0;i<suffix.size();++i)
        std::cout<<suffix[i]<<(i+1==suffix.size()?'\n':' ');
}
