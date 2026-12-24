#pragma once  // eez CP Library: https://github.com/28q/eezCPLibrary/blob/main/daily/string/ConstrainedWordErases.hpp
// https://28q.github.io/eezCPLibrary/daily/string/ConstrainedWordErases.hpp.html
#include <algorithm>
#include <array>
#include <cstddef>
#include <limits>
#include <optional>
#include <set>
#include <stdexcept>
#include <string>
#include <string_view>
#include <utility>
#include <vector>

namespace eez::daily {

// Minimum unit deletions making a SINGLE prescribed word cease to be a subsequence.
// Updating only states whose literal equals P[i] also works when Q has repeated bytes.
inline std::optional<std::size_t> break_literal_subsequence(std::string_view p,std::string_view q) {
    if(q.empty())return std::nullopt;
    if(p.size()<q.size())return 0;
    std::array<std::vector<std::size_t>,256> states;
    for(std::size_t j=0;j<q.size();++j)states[static_cast<unsigned char>(q[j])].push_back(j);
    const auto inf=std::numeric_limits<std::size_t>::max();
    std::vector<std::size_t> dp(q.size(),inf);dp[0]=0;
    for(unsigned char c:p){
        for(auto it=states[c].rbegin();it!=states[c].rend();++it) {
            const auto j=*it;
            if(dp[j]==inf)continue;
            if(j+1<q.size())dp[j+1]=std::min(dp[j+1],dp[j]);
            ++dp[j]; // forbid the match by deleting P[i]
        }
    }
    return *std::min_element(dp.begin(),dp.end());
}
struct HistogramPatch {std::size_t left;std::string replacement;};
// Replace one interval by an equally long literal to match Q's histogram.
inline std::optional<HistogramPatch> histogram_patch(std::string_view p,std::string_view q) {
    if(p.size()!=q.size())return std::nullopt;
    std::array<std::size_t,256> a{},b{};
    for(unsigned char c:p)++a[c];
    for(unsigned char c:q)++b[c];
    std::size_t over=0;
    for(unsigned c=0;c<256;++c)over+=a[c]>b[c];
    if(!over)return HistogramPatch{0,{}};
    std::size_t lo=0,start=0,len=p.size();
    for(std::size_t r=0;r<p.size();++r) {
        auto c=static_cast<unsigned char>(p[r]);
        if(--a[c]==b[c])--over;
        while(!over) {
            if(r-lo+1<len){start=lo;len=r-lo+1;}
            auto d=static_cast<unsigned char>(p[lo++]);
            if(a[d]++==b[d])++over;
        }
    }
    a.fill(0);
    for(std::size_t i=0;i<p.size();++i)if(i<start||i>=start+len)++a[static_cast<unsigned char>(p[i])];
    std::string replacement;
    for(unsigned c=0;c<256;++c)replacement.append(b[c]-a[c],static_cast<char>(c));
    return HistogramPatch{start,std::move(replacement)};
}
// One move removes a nonempty uniform prefix and nonempty uniform suffix of the
// SAME byte. They cannot overlap. Returns an interval of minimum residual length.
inline std::pair<std::size_t,std::size_t> equal_end_peel(std::string_view p) {
    std::size_t l=0,r=p.size();
    while(r-l>=2 && p[l]==p[r-1]){
        char c=p[l];
        while(l<r && p[l]==c)++l;
        while(l<r && p[r-1]==c)--r;
    }
    return {l,r};
}
// In one move erase any TWO surviving positions carrying DIFFERENT bytes.
// Pair indices refer to the original P; each appears at most once.
inline std::optional<std::vector<std::pair<std::size_t,std::size_t>>> erase_unlike_pairs(
        std::string_view p,std::string_view q) {
    if(p.size()<q.size() || (p.size()-q.size())%2)return std::nullopt;
    std::array<std::vector<std::size_t>,256> buckets;
    std::size_t j=0,n=(p.size()-q.size())/2;
    for(std::size_t i=0;i<p.size();++i) {
        if(j<q.size() && p[i]==q[j])++j;
        else buckets[static_cast<unsigned char>(p[i])].push_back(i);
    }
    if(j!=q.size())return std::nullopt;
    std::vector<std::size_t> flat;
    for(const auto& b:buckets) {
        if(b.size()>n)return std::nullopt;
        flat.insert(flat.end(),b.begin(),b.end());
    }
    std::vector<std::pair<std::size_t,std::size_t>> out;
    for(std::size_t i=0;i<n;++i)out.emplace_back(flat[i],flat[i+n]);
    return out;
}
struct StarErase {std::string word; std::vector<std::size_t> erased;};
// At each '*' erase it and an occurrence of the smallest byte to its left.
// Choose ties to obtain the lexicographically smallest final byte string.
inline std::optional<StarErase> star_erase_minimum(std::string_view p) {
    std::array<std::vector<std::size_t>,256> loc;
    std::set<unsigned> active;
    std::vector<bool> dead(p.size());
    StarErase out;
    for(std::size_t i=0;i<p.size();i++){
        unsigned char c=p[i];
        if(c!='*'){if(loc[c].empty())active.insert(c);loc[c].push_back(i);continue;}
        if(active.empty())return std::nullopt;
        auto it=active.begin();auto& xs=loc[*it];
        dead[i]=dead[xs.back()]=true;out.erased.push_back(xs.back());xs.pop_back();
        if(xs.empty())active.erase(it);
    }
    for(std::size_t i=0;i<p.size();++i)if(!dead[i])out.word.push_back(p[i]);
    return out;
}
} // namespace eez::daily
