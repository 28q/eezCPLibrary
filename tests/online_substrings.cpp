#include "../fast/string/OnlineSubstrings.hpp"
#include <algorithm>
#include <cassert>
#include <random>
#include <string>
#include <tuple>
#include <vector>

using S=eez::fast::OnlineSubstrings;
void inspect(S& index, std::string_view text, std::string_view other) {
    std::vector<std::pair<std::string_view,int>> all;
    for (int i=0;i<int(text.size());++i)
        for (int k=1;k+i<=int(text.size());++k) all.emplace_back(text.substr(i,k),i);
    std::sort(all.begin(),all.end());
    std::uint64_t kinds=0;
    __uint128_t pairs=0;
    assert(index.size()==int(text.size()));
    for (std::size_t i=0,j=0;i<all.size();i=j) {
        for (j=i+1;j<all.size()&&all[j].first==all[i].first;++j) {}
        ++kinds;
        pairs+=__uint128_t(j-i)*(j-i-1)/2;
        auto [count,first]=index.find(all[i].first);
        assert(count==int(j-i)&&first==all[i].second);
    }
    assert(index.distinct()==kinds&&index.equal_pairs()==pairs);
    auto empty=index.find({});
    assert(empty.count==int(text.size())+1&&empty.first==0);
    auto absent=index.find(std::string(text.size()+1,'a'));
    assert(absent.count==0&&absent.first==-1);
    std::tuple<int,int,int> best{};
    for (int j=0;j<int(other.size());++j) for (int i=0;i<int(text.size());++i) {
        int l=0;
        while (i+l<int(text.size())&&j+l<int(other.size())&&text[i+l]==other[j+l]) ++l;
        best=std::min(best,std::tuple{-l,j,i});
    }
    auto [i,j,l]=index.longest_common(other);
    assert((best==std::tuple{-l,j,i}));
}
int main(int argc,char**) {
    if (argc>1) {
        S a;
        for (int i=0;i<5000000;++i) a.append(255);
        __uint128_t n=a.size();
        assert(a.equal_pairs()==(n-1)*n*(n+1)/6&&a.equal_pairs()>UINT64_MAX);
        assert(a.distinct()==n&&a.find(std::string(25,char(255))).count==4999976);
        return 0;
    }
    std::mt19937 rng(60);
    for (int k=0;k<900;++k) {
        S idx;
        std::string t;
        for (int n=0;n<=20;++n) {
            unsigned a=k%4==0?256:k%4+1;
            std::string other(rng()%24,0);
            for(auto& c:other)c=char(rng()%a);
            inspect(idx,t,other);
            unsigned char c=rng()%a;
            idx.append(c);
            t+=char(c);
        }
    }
    S repeated;
    for(auto c:std::string("aaa!aa"))repeated.append(c);
    auto fail=repeated.find("aaaa");
    assert(fail.count==0&&fail.first==-1);
    const auto tie=repeated.longest_common("!aaa");
    assert(tie.length==3&&tie.other==0&&tie.text==3);
}
