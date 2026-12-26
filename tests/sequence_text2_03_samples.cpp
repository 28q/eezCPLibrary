#include "../daily/string/WordSplicesAndFactors.hpp"
#include <iostream>
using namespace eez::daily;
int main(int argc,char**argv){
    if(argc!=2)return 2;
    const std::string op=argv[1];std::size_t n;std::string s,t;
    if(op=="abc284_f"){std::cin>>n>>s;auto v=undo_reverse_word_insert(s);if(!v)std::cout<<-1;else std::cout<<v->word<<'\n'<<v->cut;}
    else if(op=="abc287_d"){std::cin>>s>>t;auto cuts=wildcard_end_splice_cuts(s,t);for(std::size_t i=0;i<=t.size();++i)std::cout<<(std::binary_search(cuts.begin(),cuts.end(),i)?"Yes":"No")<<'\n';}
    else if(op=="abc324_e"){std::cin>>n>>t;std::vector<std::string> w(n);for(auto& x:w)std::cin>>x;std::cout<<ordered_join_subsequence_pairs(w,t);}
    else if(op=="abc171_f"){std::cin>>n>>s;std::cout<<distinct_insertion_superwords(s.size(),n,26);}
    else if(op=="abc307_d"){std::cin>>n>>s;std::cout<<erase_matched_parenthetical_blocks(s);}
    else if(op=="abc135_f"){std::cin>>s>>t;auto r=longest_periodic_word_run(s,t);if(r.unbounded)std::cout<<-1;else std::cout<<r.copies;}
    else return 3;
    std::cout<<'\n';
}
