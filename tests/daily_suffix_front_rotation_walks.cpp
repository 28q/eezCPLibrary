#include "../daily/algorithm/SuffixFrontRotationWalks.hpp"
#include <algorithm>
#include <array>
#include <cassert>
#include <cstdint>
#include <iostream>
#include <limits>
#include <map>
#include <string>
#include <vector>

using U=std::uint64_t;
using eez::daily::SuffixFrontRotationWalks;
static std::string step(const std::string& s,std::size_t d) {
    return s.substr(s.size()-d)+s.substr(0,s.size()-d);
}
static std::size_t exhaust(int n,int alphabet) {
    int z=1;for(int i=0;i<n;++i)z*=alphabet;
    std::vector<std::string> words;
    for(int i=0;i<z;++i) {
        int id=i;std::string v(n,'a');for(char& c:v){c=static_cast<char>('a'+id%alphabet);id/=alphabet;}words.push_back(v);
    }
    std::size_t queries=0;
    for(const auto& p:words){
        std::array<std::map<std::string,U>,8> labels;
        labels[0][p]=1;
        for(std::size_t k=1;k<labels.size();++k)for(auto& [s,count]:labels[k-1]){
            for(std::size_t d=1;d<s.size();++d)labels[k][step(s,d)]+=count;
        }
        for(const auto& q:words){
            SuffixFrontRotationWalks w(p,q);
            std::optional<std::size_t> shortest;std::size_t offsets=0;
            for(std::size_t d=0;d<std::max<std::size_t>(1,p.size());++d)if(step(p,d)==q){
                if(!shortest)shortest=d;
                ++offsets;
            }
            assert(w.shortest_suffix()==shortest&&w.matching_offsets()==offsets);
            for(std::size_t k=0;k<labels.size();++k){
                const U want=labels[k][q];assert(w.reachable_exactly(k)==(want!=0));
                for(U m : std::array<U,5>{1,2,6,1000000007,std::numeric_limits<U>::max()}){assert(w.ways_exactly(k,m)==want%m);}
                ++queries;
            }
        }
    }
    return queries;
}
int main(){
    std::size_t queries=0;
    for(int n=0;n<=6;++n)queries+=exhaust(n,2);
    for(int n=1;n<=4;++n)queries+=exhaust(n,3);
    const SuffixFrontRotationWalks e1(std::string("abcd"),std::string("cdab")),e2(std::string("ababab"),std::string("ababab"));
    assert(e1.ways_exactly(2)==2&&e2.ways_exactly(1)==2);
    const SuffixFrontRotationWalks a(std::vector<int>{9,-5,10},std::vector<int>{9,-5,10});
    const SuffixFrontRotationWalks b(std::vector<int>{9,-5,10},std::vector<int>{10,9,-5});
    const U max=std::numeric_limits<U>::max();
    // Independent closed count for 3 offsets (computed with exact integer division before taking the modulus).
    assert(a.ways_exactly(max,max)==3074457345618258602ULL&&b.ways_exactly(max,max)==3074457345618258603ULL);
    assert(a.ways_exactly(max,max-1)==10922&&b.ways_exactly(max,max-1)==10923);
    const SuffixFrontRotationWalks none(std::string(""),std::string("a"));
    assert(!none.shortest_suffix()&&!none.reachable_exactly(0)&&none.ways_exactly(0,1)==0);
    bool invalid=false;try{(void)none.ways_exactly(0,0);}catch(const std::invalid_argument&){invalid=true;}assert(invalid);
    const std::string large(200000,'x');const SuffixFrontRotationWalks c(large,large);
    assert(c.matching_offsets()==large.size()&&c.ways_exactly(max,max-1)==517815530107512547ULL);
    std::cout<<queries<<" literal-rotation target/depth oracles, five moduli each, full uint64 and N=200000 passed\n";
}
