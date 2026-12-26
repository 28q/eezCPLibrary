#include "../daily/string/WordProgramEditPlans.hpp"
#include <iostream>
#include <numeric>
using namespace eez::daily;
int main(int argc,char**argv){if(argc!=2)return 2;std::string op=argv[1],s,t;std::size_t n,m,k;
    if(op=="CF868D"){std::cin>>n;std::vector<std::string> seed(n);for(auto& w:seed)std::cin>>w;std::cin>>m;std::vector<std::pair<std::size_t,std::size_t>> q(m);
        for(auto& [a,b]:q){std::cin>>a>>b;--a;--b;}for(auto v:binary_factor_universality_of_concats(seed,q))std::cout<<v<<'\n';}
    else if(op=="CF1366G"){std::cin>>s>>t;auto v=minimum_skipped_keys_for_stack_output(s,t);std::cout<<(v?std::to_string(*v):"-1");}
    else if(op=="CF1336C"){std::cin>>s>>t;std::cout<<count_deque_builds_with_prefix(s,t);}
    else if(op=="CF1202E"){std::cin>>s>>n;std::vector<std::string> dict(n);for(auto& w:dict)std::cin>>w;auto score=dictionary_pair_counts_by_seam(s,dict);std::cout<<std::accumulate(score.begin(),score.end(),std::uint64_t{});}
    else if(op=="CF1149B"){std::cin>>n>>m>>s;struct Q{char act;unsigned lane;char c;};std::vector<Q> q(m);std::array<std::size_t,3> caps{},sizes{};
        for(auto& v:q){std::cin>>v.act>>v.lane;--v.lane;if(v.act=='+'){std::cin>>v.c;caps[v.lane]=std::max(caps[v.lane],++sizes[v.lane]);}else --sizes[v.lane];}
        ThreeSubsequenceDisjointEditor ed(s,caps);for(auto v:q){bool ok=v.act=='+'?ed.push(v.lane,v.c):ed.pop(v.lane);std::cout<<(ok?"YES":"NO")<<'\n';}}
    else if(op=="CF1301C"){std::cin>>m;while(m--){std::cin>>n>>k;std::cout<<*count_maximum_windows_containing_one(n,k)<<'\n';}}
    else if(op=="CF1411E"){std::int64_t target;std::cin>>n>>target>>s;std::cout<<(poman_parenthesization_signs(s,target)?"Yes":"No");}
    else if(op=="CF1422E"){std::cin>>s;OneShotPairDeletionSuffixIndex idx(s);for(std::size_t i=0;i<s.size();++i){auto len=idx.length(i);std::cout<<len<<' '<<(len<=10?idx.prefix(i,10):idx.prefix(i,5)+"..."+idx.last_two(i))<<'\n';}}
    else if(op=="CF1363F"){std::cin>>k;while(k--){std::cin>>n>>s>>t;auto v=minimum_right_rotations_to_word(s,t);std::cout<<(v?std::to_string(*v):"-1")<<'\n';}}
    else return 3;}
