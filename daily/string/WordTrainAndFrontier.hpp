#pragma once // eez CP Library: https://github.com/28q/eezCPLibrary/blob/main/daily/string/WordTrainAndFrontier.hpp
// https://28q.github.io/eezCPLibrary/daily/string/WordTrainAndFrontier.hpp.html
#include "PrefixFunction.hpp"
#include "../math/SignedDecimalInteger.hpp"
#include <algorithm>
#include <array>
#include <bit>
#include <cstddef>
#include <cstdint>
#include <deque>
#include <limits>
#include <map>
#include <optional>
#include <set>
#include <stdexcept>
#include <string>
#include <string_view>
#include <utility>
#include <vector>

namespace eez::daily {
// Each word index at most once; each nonempty witnessing common suffix at most once.
inline std::size_t most_words_with_distinct_rhymes(const std::vector<std::string>& words){
    struct Node{std::size_t parent=0,available=0;std::map<unsigned char,std::size_t> next;};
    std::vector<Node> tree(1);
    for(auto& w:words){std::size_t v=0;for(auto it=w.rbegin();it!=w.rend();++it){auto [edge,fresh]=tree[v].next.try_emplace(static_cast<unsigned char>(*it),tree.size());
        auto target=edge->second;if(fresh){Node node;node.parent=v;tree.push_back(std::move(node));}v=target;}++tree[v].available;}
    std::size_t used=0;for(auto z=tree.size();z>1;){--z;auto& t=tree[z];if(t.available>=2){used+=2;t.available-=2;}tree[t.parent].available+=t.available;}
    return used;
}

// Every byte must form a single run across the concatenation of all input blocks.
inline std::optional<std::vector<std::size_t>> single_run_word_train(const std::vector<std::string>& blocks){
    const auto none=blocks.size();std::array<std::size_t,256> prev,next,seen{};prev.fill(none);next.fill(none);
    std::array<bool,256> internal{};std::array<std::vector<std::size_t>,256> pure;std::vector<std::size_t> order;
    for(std::size_t i=0;i<blocks.size();++i){const auto&w=blocks[i];if(w.empty()){order.push_back(i);continue;}
        std::string runs;std::array<bool,256> inside{};for(unsigned char c:w)if(runs.empty()||static_cast<unsigned char>(runs.back())!=c){
            if(inside[c])return {};
            inside[c]=true;++seen[c];runs+=char(c);}
        auto a=static_cast<unsigned char>(runs.front()),b=static_cast<unsigned char>(runs.back());
        if(runs.size()==1)pure[a].push_back(i);else{
            if(next[a]!=none||prev[b]!=none)return {};
            next[a]=prev[b]=i;for(std::size_t j=1;j+1<runs.size();++j)internal[static_cast<unsigned char>(runs[j])]=true;}}
    for(std::size_t c=0;c<256;++c)if(internal[c]&&seen[c]>1)return {};
    for(std::size_t start=0;start<256;++start)if(prev[start]==none&&(!pure[start].empty()||next[start]!=none)){
        auto c=start;for(;;){order.insert(order.end(),pure[c].begin(),pure[c].end());auto i=next[c];if(i==none)break;
            order.push_back(i);c=static_cast<unsigned char>(blocks[i].back());}}
    if(order.size()!=blocks.size())return {};
    return order;
}

inline std::string greatest_front_back_insertion_word(std::string_view s){
    std::deque<char> d;for(unsigned char c:s)if(d.empty()||c>=static_cast<unsigned char>(d.front()))d.push_front(char(c));else d.push_back(char(c));
    return {d.begin(),d.end()};
}

// Lexicographically smallest unlisted word using only columnwise observed symbols (unsigned byte order).
inline std::optional<std::string> first_missing_column_word(const std::vector<std::string>& observed){
    if(observed.empty())return {};
    const auto n=observed.front().size();std::set<std::string> present;std::vector<std::set<unsigned char>> columns(n);
    for(auto&w:observed){if(w.size()!=n)throw std::invalid_argument("equal word lengths required");
        present.insert(w);for(std::size_t i=0;i<n;++i)columns[i].insert(static_cast<unsigned char>(w[i]));}
    std::vector<std::vector<unsigned char>> chars;for(auto& c:columns)chars.emplace_back(c.begin(),c.end());
    std::vector<std::size_t> at(n);std::string w(n,' ');for(std::size_t i=0;i<n;++i)w[i]=char(chars[i][0]);
    for(;;){if(!present.contains(w))return w;std::size_t i=n;while(i&&at[i-1]+1==chars[i-1].size()){
            --i;at[i]=0;w[i]=char(chars[i][0]);}
        if(!i)return {};
        --i;w[i]=char(chars[i][++at[i]]);}
}

inline std::uint32_t count_pattern_free_lex_interval(std::string_view low,std::string_view high,std::string_view forbidden){
    constexpr std::uint32_t mod=1000000007;
    if(low.size()!=high.size()||low>high)throw std::invalid_argument("invalid lexical interval");
    for(auto w:{low,high,forbidden})for(char c:w)if(c<'a'||c>'z')throw std::invalid_argument("lowercase letters required");
    if(forbidden.empty())return 0;
    auto pi=prefix_function(forbidden);std::vector<std::array<std::size_t,26>> jump(pi.size());
    for(std::size_t p=0;p<pi.size();++p)for(int c=0;c<26;++c)jump[p][c]=forbidden[p]==char('a'+c)?p+1:p?jump[pi[p-1]][c]:0;
    std::vector<std::array<std::uint32_t,4>> dp(pi.size()),nx=dp;dp[0][3]=1;
    for(std::size_t i=0;i<low.size();++i){std::fill(nx.begin(),nx.end(),std::array<std::uint32_t,4>{});
        for(std::size_t p=0;p<dp.size();++p)for(unsigned flags=0;flags<4;++flags)if(dp[p][flags]){
            auto a=flags&1?low[i]:'a',b=flags&2?high[i]:'z';
            for(char c=a;c<=b;++c){auto q=jump[p][c-'a'];if(q==pi.size())continue;
                auto f=(flags&unsigned(c==low[i]))|((flags&2)*unsigned(c==high[i]));auto& v=nx[q][f];
                v+=dp[p][flags];if(v>=mod)v-=mod;}}
        dp.swap(nx);}
    std::uint32_t ans=0;for(auto& v:dp)for(auto x:v){ans+=x;if(ans>=mod)ans-=mod;}return ans;
}

inline std::optional<std::string> smallest_subsequence_with_quota(std::string_view s,std::size_t length,unsigned char symbol,std::size_t required){
    std::size_t remaining=0;for(unsigned char c:s)remaining+=c==symbol;
    if(length>s.size()||required>length||remaining<required)return {};
    std::string out;std::size_t chosen=0;for(std::size_t i=0;i<s.size();++i){auto c=static_cast<unsigned char>(s[i]);
        while(!out.empty()&&static_cast<unsigned char>(out.back())>c&&s.size()-i>=length-(out.size()-1)){
            bool tag=static_cast<unsigned char>(out.back())==symbol;if(tag&&chosen-1+remaining<required)break;
            out.pop_back();chosen-=tag;}
        if(out.size()<length&&(c==symbol||length-out.size()>(chosen<required?required-chosen:0))){out+=char(c);chosen+=c==symbol;}
        remaining-=c==symbol;}
    return out;
}

inline std::string longest_unequal_adjacent_pairs(std::string_view s){
    std::string out;for(char c:s){if(out.size()%2==0||out.back()!=c)out+=c;}
    if(out.size()%2)out.pop_back();
    return out;
}

struct UniformEraseRounds {std::size_t rounds;std::optional<unsigned char> retained;};
inline UniformEraseRounds min_independent_delete_rounds(std::string_view s){
    if(s.empty())return {0,{}};
    std::array<bool,256> used{};for(unsigned char c:s)used[c]=true;
    UniformEraseRounds ans{s.size(),{}};
    for(unsigned b=0;b<256;++b)if(used[b]){std::size_t gap=0,mx=0;
        for(unsigned char c:s){if(c==b)gap=0;else mx=std::max(mx,++gap);}auto rounds=std::size_t(std::bit_width(mx));
        if(!ans.retained||rounds<ans.rounds)ans={rounds,static_cast<unsigned char>(b)};}
    return ans;
}

// Sum values of all expressions formed by inserting '+' in any subset of digit gaps.
inline std::uint32_t sum_all_plus_insertions_mod(std::string_view s,std::uint32_t mod=998244353){
    if(!mod||s.empty())throw std::invalid_argument("positive modulus and nonempty digit word required");
    std::uint64_t count=1%mod,sum=0,last=0;for(std::size_t i=0;i<s.size();++i){char c=s[i];if(c<'0'||c>'9')throw std::invalid_argument("decimal digits required");
        auto d=static_cast<unsigned>(c-'0');if(!i){sum=last=d%mod;continue;}auto both=2*count*d;
        sum=(2*sum+9*last+both)%mod;last=(10*last+both)%mod;count=2*count%mod;}
    return std::uint32_t(sum);
}
inline std::string sum_all_plus_insertions_exact(std::string_view s){
    if(s.empty())throw std::invalid_argument("nonempty digit word required");
    using B=SignedDecimalInteger;B count("1"),sum,last;const B two("2"),nine("9"),ten("10");
    for(std::size_t i=0;i<s.size();++i){if(s[i]<'0'||s[i]>'9')throw std::invalid_argument("decimal digits required");
        B d(s.substr(i,1));if(!i){sum=last=d;continue;}auto both=two*d*count;
        sum=two*sum+nine*last+both;last=ten*last+both;count=count+count;}
    return sum.str();
}

// Starting from a seed, repeatedly append a one-place right rotation of the entire word.
inline char rotated_append_tape_byte(std::string_view s,std::uint64_t k){
    if(s.empty()||!k)throw std::invalid_argument("nonempty seed and one-based position required");
    std::uint64_t len=s.size();while(len<= (k-1)/2)len*=2;
    for(;;){if(k>len){auto j=k-len;k=j==1?len:j-1;}
        if(len==s.size())break;
        len/=2;}
    return s[std::size_t(k-1)];
}
} // namespace eez::daily
