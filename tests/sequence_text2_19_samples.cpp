#include "../daily/string/BoundariesAndLetterWindows.hpp"
#include <iostream>
using namespace eez::daily;
int main(int argc,char**argv){
    if(argc!=2)return 2;
    std::string op=argv[1],s,p;std::size_t k;auto read=[](){std::size_t n;std::cin>>n;std::vector<std::string> w(n);for(auto& v:w)std::cin>>v;return w;};
    if(op=="LC2531"){std::string a,b;std::cin>>a>>b;std::cout<<(one_cross_swap_balancing_alphabets(a,b)?"true":"false");}
    else if(op=="lc2306"){std::cout<<count_legal_initial_swap_name_pairs(read());}
    else if(op=="lc3093"){LongestSuffixDictionaryChoice choice(read());auto q=read();for(std::size_t i=0;i<q.size();++i){if(i)std::cout<<' ';std::cout<<*choice.choose(q[i]);}}
    else{std::cin>>s;
        if(op=="lc1750"){auto [l,r]=shortest_after_matching_end_run_erasures(s);std::cout<<r-l;}
        else if(op=="lc3403"){std::cin>>k;auto [l,r]=*largest_fragment_among_k_pieces(s,k);std::cout<<s.substr(l,r-l);}
        else if(op=="lc3455"){std::cin>>p;auto a=p.find('*'),b=p.find('*',a+1);auto v=shortest_three_literal_gap_match(s,p.substr(0,a),p.substr(a+1,b-a-1),p.substr(b+1));std::cout<<(v?std::to_string(v->second-v->first):"-1");}
        else if(op=="lc3448")std::cout<<count_decimal_substrings_divisible_by_last_digit(s);
        else if(op=="lc2002")std::cout<<maximum_disjoint_subsequence_palindrome_product(s).product;
        else if(op=="lc2781"){auto [l,r]=longest_window_without_dictionary_factor(s,read());std::cout<<r-l;}
        else if(op=="lc2953"){std::cin>>k;std::cout<<count_uniform_repetitions_with_local_jumps(s,k);}
        else if(op=="lc3138")std::cout<<shortest_equal_anagram_block_width(s);
        else return 3;
    }std::cout<<'\n';
}
