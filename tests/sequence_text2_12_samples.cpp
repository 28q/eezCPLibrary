#include "../daily/string/WordCatalogAndIntervals.hpp"
#include <iostream>
using namespace eez::daily;
int main(int argc,char**argv){
    if(argc!=2)return 2;
    std::string op=argv[1],s;std::size_t n;std::cin>>n;
    if(op=="abc175_f"){
        std::vector<std::string> a(n);std::vector<std::uint64_t> cost(n);
        for(std::size_t i=0;i<n;++i)std::cin>>a[i]>>cost[i];
        auto ans=cheapest_palindrome_block_concatenation(a,cost);std::cout<<(ans?std::to_string(*ans):"-1");
    }else if(op=="abc354_g"){
        std::vector<std::string> a(n);std::vector<std::int64_t> w(n);
        for(auto& x:a)std::cin>>x;
        for(auto& x:w)std::cin>>x;
        std::cout<<max_weight_substring_incomparable_set(a,w).weight;
    }else if(op=="abc264_g"){
        std::vector<std::pair<std::string,std::int64_t>> r(n);for(auto& [w,v]:r)std::cin>>w>>v;
        auto ans=maximum_trigram_word_beauty(r);std::cout<<(ans.unbounded?"Infinity":std::to_string(ans.value));
    }else if(op=="arc163_a"){
        while(n--){std::size_t len;std::cin>>len>>s;std::cout<<(increasing_two_factor_cuts(s).empty()?"No":"Yes")<<'\n';}return 0;
    }else return 3;
    std::cout<<'\n';
}
