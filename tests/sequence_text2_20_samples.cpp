#include "../daily/string/WordPrefixesAndCopyEdits.hpp"
#include <iostream>
using namespace eez::daily;
int main(int argc,char**argv){
    if(argc!=2)return 2;
    std::string op=argv[1],s,t;std::size_t n,k,m;std::uint64_t pos;
    if(op=="CF1886C"){std::cin>>n;while(n--){std::cin>>s>>pos;std::cout<<*nested_least_deletions_tape_letter(s,pos-1);}std::cout<<'\n';}
    else if(op=="CF1849C"){std::cin>>k;while(k--){std::cin>>n>>m>>s;std::vector<std::pair<std::size_t,std::size_t>> q(m);for(auto& [l,r]:q){std::cin>>l>>r;--l;}
        std::cout<<distinct_independently_sorted_binary_intervals(s,q)<<'\n';}}
    else if(op=="CF1721E"){std::cin>>s>>n;TemporaryPrefixExtensionIndex idx(s);while(n--){std::cin>>t;for(auto x:idx.after(t))std::cout<<x<<' ';std::cout<<'\n';}}
    else if(op=="CF963D"){std::cin>>s>>n;std::vector<MultiplicityWindowRequest> q(n);for(auto& v:q)std::cin>>v.copies>>v.pattern;
        for(auto v:minimum_windows_by_pattern_multiplicity(s,q))std::cout<<(v?std::to_string(v->second-v->first):"-1")<<'\n';}
    else if(op=="CF1102D"){std::cin>>n>>s;std::array<std::size_t,256> h{};h['0']=h['1']=h['2']=n/3;std::cout<<least_word_with_target_histogram(s,h).word<<'\n';}
    else if(op=="CF1555D"){std::cin>>n>>m>>s;TernaryNoPalindromeReplacementIndex idx(s);while(m--){std::size_t l,r;std::cin>>l>>r;std::cout<<idx.minimum(l-1,r)<<'\n';}}
    else if(op=="CF1675E"){std::cin>>m;while(m--){std::cin>>n>>k>>s;std::cout<<minimum_word_with_global_letter_demotions(s,k).result<<'\n';}}
    else if(op=="CF1499E"){std::cin>>s>>t;std::cout<<chaotic_substring_interleaving_count(s,t)<<'\n';}
    else if(op=="CF940C"){std::cin>>n>>k>>s;std::cout<<*least_longer_rank_in_observed_alphabet(s,k)<<'\n';}
    else if(op=="CF1560D"){std::cin>>m;while(m--){std::cin>>s;std::vector<std::string> powers;std::string v="1";while(v.size()<=2*s.size()+1){powers.push_back(v);
        int carry=0;for(auto j=v.size();j-- >0;){auto d=2*(v[j]-'0')+carry;v[j]=char('0'+d%10);carry=d/10;}if(carry)v.insert(v.begin(),char('0'+carry));}
        std::cout<<nearest_by_deletion_and_right_appends(s,powers)->cost<<'\n';}}
    else return 3;
}
