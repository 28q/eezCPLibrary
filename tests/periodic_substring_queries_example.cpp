// Custom local entry point: read a string, q, and q half-open intervals.
#include "../daily/string/PeriodicSubstringQueries.hpp"

#include <iostream>
#include <string>

int main() {
    std::ios::sync_with_stdio(false);
    std::cin.tie(nullptr);
    std::string text;
    int q;
    if (!(std::cin>>text>>q)) return 0;
    if(q<0) return 1;
    std::vector<std::pair<int,int>> queries(q);
    for(auto& [l,r]:queries) std::cin>>l>>r;
    for(const auto& a:eez::daily::periodic_substring_queries(text,queries)) {
        if(a) std::cout<<a->period<<' '<<a->left<<' '<<a->right<<'\n';
        else std::cout<<"-1\n";
    }
}
