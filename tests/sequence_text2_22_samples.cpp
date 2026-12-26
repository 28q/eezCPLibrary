#include "../daily/string/WildcardEmbeddingsAndShuffles.hpp"
#include <iostream>
using namespace eez::daily;
int main(int argc,char**argv){if(argc!=2)return 2;std::string op=argv[1],s,t,u;std::size_t n,m,z;std::cin>>z;
    if(op=="CF2104E"){int k;std::cin>>k>>s>>m;ShortestAbsentAppendIndex idx(s,k);while(m--){std::cin>>t;std::cout<<idx.minimum(t)<<'\n';}return 0;}
    while(z--){if(op=="CF2005C"){std::cin>>n>>m;std::vector<std::string> w(n);for(auto& x:w)std::cin>>x;std::cout<<maximum_completed_cycle_block_score(w);}
        else if(op=="CF2050E"){std::cin>>s>>t>>u;std::cout<<repair_ordered_two_source_interleaving(s,t,u)->changes;}
        else if(op=="CF2069D"){std::cin>>s;auto q=shortest_interval_shuffle_to_palindrome(s);std::cout<<q->second-q->first;}
        else if(op=="CF2110B"){std::cin>>s;std::cout<<(count_open_close_erasures_breaking_dyck(s)?"YES":"NO");}
        else if(op=="CF2174A"){std::cin>>s>>t;std::cout<<least_bag_order_embedding(s,t).value_or("Impossible");}
        else if(op=="CF2176B"){std::cin>>n>>s;std::cout<<*minimum_cyclic_shift_union_price(s);}
        else return 3;
        std::cout<<'\n';}}
