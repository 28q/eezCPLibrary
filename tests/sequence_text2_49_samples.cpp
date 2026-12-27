#include "../daily/string/DecimalTapeAndTextReports.hpp"
#include <iomanip>
#include <iostream>
#include <sstream>
using namespace eez::daily;using S=std::string;using V=std::vector<S>;
int main(int argc,char**argv){if(argc!=2)return 1;S id=argv[1],s,t;int n,k;
if(id=="UVa10706"){std::cin>>n;while(n--){std::uint32_t p;std::cin>>p;std::cout<<digit_in_concatenation_of_decimal_prefixes(p)<<'\n';}}
else if(id=="UVa1262"){std::cin>>n;while(n--){std::cin>>k;V a(6),b(6);for(auto&x:a)std::cin>>x;for(auto&x:b)std::cin>>x;std::cout<<unrank_common_column_alphabet_words(a,b,5,k).value_or("NO")<<'\n';}}
else if(id=="UVa10260"){while(std::cin>>s)std::cout<<consonant_class_soundex_digits(s)<<'\n';}
else if(id=="UVa10361"){std::cin>>n;std::getline(std::cin,s);while(n--){std::getline(std::cin,s);std::getline(std::cin,t);auto x=complete_marked_crossed_phrase(s,t);std::cout<<x.plain<<'\n'<<x.completed<<'\n';}}
else if(id=="UVa10393"){while(std::cin>>n>>k){V groups={"qaz","wsx","edc","rfvtgb"," "," ","yhnujm","ik,","ol.","p;/"};std::vector<bool>off(10);while(n--){int x;std::cin>>x;off[x-1]=true;}V w(k);for(auto&x:w)std::cin>>x;auto rs=longest_typeable_words_with_unavailable_fingers(w,groups,off);std::cout<<rs.size()<<'\n';for(auto&x:rs)std::cout<<x<<'\n';}}
else if(id=="UVa10188"){int i=0;while(std::cin>>n&&n){std::getline(std::cin,s);V a(n);for(auto&x:a)std::getline(std::cin,x);std::cin>>k;std::getline(std::cin,s);V b(k);for(auto&x:b)std::getline(std::cin,x);auto r=compare_report_lines_and_digit_stream(a,b);std::cout<<"Run #"<<++i<<": "<<(r==TextComparisonVerdict::identical?"Accepted":r==TextComparisonVerdict::different_digits?"Wrong Answer":"Presentation Error")<<'\n';}}
else if(id=="UVa11340"){std::cin>>n;while(n--){std::cin>>k;std::getline(std::cin,s);std::array<std::uint64_t,256> rates{};while(k--){std::getline(std::cin,s);rates[static_cast<unsigned char>(s[0])]=std::stoull(s.substr(1));}std::cin>>k;std::getline(std::cin,s);V w(k);for(auto&x:w)std::getline(std::cin,x);auto v=sum_per_byte_publication_tariff(w,rates).value();std::cout<<v/100<<'.'<<std::setw(2)<<std::setfill('0')<<v%100<<"$\n";}}
else if(id=="UVa537"){std::cin>>n;std::getline(std::cin,s);for(int i=1;i<=n;++i){std::getline(std::cin,s);auto r=missing_pui_quantity_in_text(s);std::cout<<"Problem #"<<i<<'\n'<<r.symbol<<'='<<std::fixed<<std::setprecision(2)<<r.value<<r.unit<<"\n\n";}}
else if(id=="UVa10093"){while(std::cin>>s){auto x=smallest_base_dividing_value_by_base_minus_one(s);if(x)std::cout<<*x<<'\n';else std::cout<<"such number is impossible!\n";}}
else if(id=="AoC2023D12"){std::uint64_t sum=0;while(std::cin>>s>>t){std::replace(t.begin(),t.end(),',',' ');std::istringstream in(t);std::vector<std::size_t>groups;std::size_t a;while(in>>a)groups.push_back(a);sum+=count_completions_with_prescribed_damaged_runs(s,groups).value();}std::cout<<sum<<'\n';}
else{return 1;}}
