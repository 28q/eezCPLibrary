#include "../daily/string/LexicographicWithinAdjacentSwaps.hpp"
#include <algorithm>
#include <cassert>
#include <random>
#include <string>
#include <string_view>
#include <tuple>
#include <unordered_map>

using namespace eez::daily;
using Id=std::size_t;
using U=std::uint64_t;

static std::string materialize_order(std::string_view s,const LexicographicAdjacentSwapOrder& p) {
    std::string out;
    for (const auto i:p.indices) out.push_back(s[i]);
    return out;
}

static void verify(const std::string& s) {
    std::unordered_map<std::string,unsigned> dist{{s,0}};
    std::vector<std::string> queue{s};
    unsigned max_distance=0;
    for (Id i=0;i<queue.size();++i) {
        auto v=queue[i];
        const auto d=dist.at(v);
        for (Id j=1;j<v.size();++j) {
            std::swap(v[j-1],v[j]);
            if (dist.emplace(v,d+1).second) {
                queue.push_back(v);
                max_distance=std::max(max_distance,d+1);
            }
            std::swap(v[j-1],v[j]);
        }
    }
    for (bool reverse:{false,true}) {
        const auto cmp=[=](char x,char y){return reverse ? x>y : x<y;};
        const auto better=[&](const auto& x,const auto& y) {
            return std::lexicographical_compare(x.begin(),x.end(),y.begin(),y.end(),cmp);
        };
        std::vector<std::string> best(max_distance+3,s);
        for (const auto& [v,d]:dist) if (better(v,best[d])) best[d]=v;
        for (unsigned k=0;k<best.size();++k) {
            if (k && better(best[k-1],best[k])) best[k]=best[k-1];
            const auto out=lexicographic_within_adjacent_swaps(s,k,cmp);
            assert(out.indices.size()==s.size());
            std::vector<bool> used(s.size());
            U cost=0;
            for (Id i=0;i<out.indices.size();++i) {
                const auto x=out.indices[i];
                assert(x<s.size() && !used[x]);
                used[x]=true;
                for (Id j=0;j<i;++j) {
                    const auto y=out.indices[j];
                    if (y>x) {++cost;assert(s[x]!=s[y]);}
                }
            }
            const auto word=materialize_order(s,out);
            assert(word==best[k] && out.swaps_used==cost && cost==dist.at(word));
        }
    }
}

int main() {
    for (const auto& [s,k,want]:{std::tuple{"4321",4,"1342"},std::tuple{"100",1,"010"},
                                std::tuple{"36789",1000,"36789"}}) {
        const std::string_view text=s;
        assert(materialize_order(text,lexicographic_within_adjacent_swaps(text,k))==want);
    }
    verify("");
    for (unsigned mask=1;mask<512;++mask) {
        std::string s;
        for (unsigned bits=mask;bits>1;bits>>=1) s.push_back('a'+(bits&1));
        verify(s);
    }
    std::mt19937 rng(611505);
    for (int t=0;t<2100;++t) {
        std::string s(rng()%9,'\0');
        const auto alpha=1+rng()%5;
        for (char& c:s) c='a'+rng()%alpha;
        verify(s);
    }
    const std::vector<int> values{7,6,5,4,3,2,1,0};
    const auto odd=[&](int x,int y){return (x&1)<(y&1);};
    const auto eq=lexicographic_within_adjacent_swaps(values,~U(0),odd);
    const std::vector<Id> parity{1,3,5,7,0,2,4,6};
    assert(eq.indices==parity && eq.swaps_used==10);

    std::vector<int> many(200000);
    for (Id i=0;i<many.size();++i) many[i]=many.size()-i;
    const auto z=lexicographic_within_adjacent_swaps(many,~U(0));
    assert(z.indices.size()==many.size() && z.swaps_used==U(many.size())*(many.size()-1)/2);
    for (Id i=0;i<many.size();++i) assert(z.indices[i]==many.size()-1-i);
}
