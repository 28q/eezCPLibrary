#include "../daily/string/FixedTextParsersAndReplay.hpp"
#include <iostream>
#include <sstream>
using namespace eez::daily;using S=std::string;using V=std::vector<S>;using Z=std::size_t;
int main(int argc,char**argv){if(argc!=2)return 1;S s,t,id=argv[1];
if(id=="AoC2017D9"){std::cin>>s;std::cout<<scan_groups_with_cancelled_garbage(s).depth_score;}
else if(id=="AoC2022D13"){Z acc=0,i=0;while(std::cin>>s>>t){++i;if(compare_nested_integer_packets(s,t)<0)acc+=i;}std::cout<<acc;}
else if(id=="AoC2015D8"){Z count=0;while(std::getline(std::cin,s))count+=s.size()-measure_and_requote_hex_byte_literal(s).decoded.size();std::cout<<count;}
else if(id=="AoC2016D9"){std::cin>>s;std::cout<<*expanded_size_of_source_span_markers(s,false);}
else if(id=="AoC2022D7"){LiteralDirectoryListing d;while(std::getline(std::cin,s)){if(s=="$ cd /")d.to_root();else if(s=="$ cd ..")d.up();else if(s.starts_with("$ cd "))d.enter(s.substr(5));else if(s=="$ ls")continue;else if(s.starts_with("dir "))d.directory(s.substr(4));else{auto split=s.find(' ');d.file(s.substr(split+1),std::stoull(s));}}std::uint64_t ans=0;for(auto&v:d.totals())if(v.bytes<=100000)ans+=v.bytes;std::cout<<ans;}
else if(id=="UVa12364"){Z n;while(std::cin>>n&&n){char mode;std::cin>>mode;std::vector<DigitBrailleCell> cells(n);if(mode=='S'){std::cin>>s;for(Z i=0;i<n;++i)cells[i]=decimal_braille_cell(s[i]);for(Z j=0;j<3;++j){for(auto&c:cells)std::cout<<c[j]<<' ';std::cout<<'\n';}}else{for(Z j=0;j<3;++j)for(auto&c:cells)std::cin>>c[j];for(auto&c:cells)std::cout<<read_decimal_braille_cell(c).value();std::cout<<'\n';}}}
else if(id=="CF1421C"){std::cin>>s;auto r=make_palindrome_with_inner_endpoint_mirrors(s);if(r.size()>30)return 2;for(auto q:r){if(!q.position||q.position+1>=s.size())return 3;s=apply_endpoint_mirror_step(s,q);}if(!std::equal(s.begin(),s.end(),s.rbegin())||s.size()>1000000)return 4;std::cout<<"PALINDROME";}
else if(id=="CF2052E"){std::cin>>s;auto r=repair_sum_equality_by_one_digit_move(s);if(r.status==DigitMoveEquationStatus::already)std::cout<<"Correct";else if(r.status==DigitMoveEquationStatus::impossible)std::cout<<"Impossible";else{char c=s.at(r.source);s.erase(r.source,1);s.insert(r.insert_at,1,c);if(s!=r.equality||repair_sum_equality_by_one_digit_move(s).status!=DigitMoveEquationStatus::already)return 5;std::cout<<"REPAIRED";}}
else if(id=="AoC2024D3"){std::getline(std::cin,s);std::cout<<sum_embedded_short_multiplications(s);}
else if(id=="AoC2022D5"){V rows;while(std::getline(std::cin,s)&&!s.empty())rows.push_back(s);if(rows.empty())return 2;int n=0;std::istringstream rank(rows.back());while(rank>>n){}rows.pop_back();V stacks(n);for(auto it=rows.rbegin();it!=rows.rend();++it)for(Z j=0;j<stacks.size();++j){auto x=4*j+1;if(x<it->size()&&(*it)[x]!=' ')stacks[j]+=(*it)[x];}std::vector<LabeledStackMove> moves;Z k,x,y;while(std::cin>>s>>k>>s>>x>>s>>y)moves.push_back({k,x-1,y-1});for(auto&w:replay_labeled_batch_stack_moves(stacks,moves,false))std::cout<<w.back();}
else {return 1;}std::cout<<'\n';}
