#include "../daily/string/WordInventoriesAndKeyboardPlans.hpp"
#include <iomanip>
#include <iostream>
using namespace eez::daily;
int main(int argc,char**argv){if(argc!=2)return 1;std::string id=argv[1],s,t;int T,a,b,c;
if(id=="alien_language"){std::cin>>a>>b>>T;std::vector<std::string>w(b);for(auto&x:w)std::cin>>x;PositionClassDictionary d(a,w);for(int i=1;i<=T;++i){std::cin>>s;std::cout<<"Case #"<<i<<": "<<d.count(s)<<'\n';}return 0;}
std::cin>>T;for(int i=1;i<=T;++i){std::cout<<"Case #"<<i<<": ";
if(id=="all_your_base"){std::cin>>s;std::cout<<minimal_injective_symbol_numeral(s).value.value();}
else if(id=="the_repeater"){std::cin>>a;std::vector<std::string>w(a);for(auto&x:w)std::cin>>x;auto r=equalize_words_by_neighbor_replication(w);if(r)std::cout<<r->moves;else std::cout<<"Fegla Won";}
else if(id=="typewriter_monkey"){std::cin>>a>>b>>c>>s>>t;auto r=random_keyboard_word_occurrences(s,t,c);std::cout<<std::fixed<<std::setprecision(6)<<r.maximum-r.expected;}
else if(id=="robot_programming_strategy"){std::cin>>a;std::vector<std::string>w(a);for(auto&x:w)std::cin>>x;auto r=beat_all_periodic_rps_words(w);if(!r)std::cout<<"IMPOSSIBLE";else{for(auto&x:w){bool beat=false;for(std::size_t j=0;j<r->size();++j){char u=(*r)[j],v=x[j%x.size()];if(u==v)continue;if(!((u=='R'&&v=='S')||(u=='P'&&v=='R')||(u=='S'&&v=='P')))return 2;beat=true;break;}if(!beat)return 3;}std::cout<<"POSSIBLE";}}
else if(id=="nesting_depth"){std::cin>>s;std::cout<<wrap_digits_at_prescribed_depths(s);}
else if(id=="roaring_years"){std::uint64_t y;std::cin>>y;std::cout<<next_consecutive_decimal_concatenation(y);}
else if(id=="lazy_spelling_bee"){std::cin>>s;std::cout<<count_neighbor_copy_words(s);}
else if(id=="bundling"){std::cin>>a>>b;std::vector<std::string>w(a);for(auto&x:w)std::cin>>x;std::cout<<maximum_grouped_prefix_score(w,b);}
else if(id=="touchbar_typing"){std::cin>>a;std::vector<int>w(a);for(int&x:w)std::cin>>x;std::cin>>b;std::vector<int>k(b);for(int&x:k)std::cin>>x;std::cout<<minimum_duplicate_touchbar_distance(k,w).value();}
else {return 1;}std::cout<<'\n';}}
