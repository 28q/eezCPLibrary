#pragma once // eez CP Library: https://github.com/28q/eezCPLibrary/blob/main/daily/string/AtCoderWordTransformations.hpp
// https://28q.github.io/eezCPLibrary/daily/string/AtCoderWordTransformations.hpp.html
#include <algorithm>
#include <array>
#include <cstddef>
#include <cstdint>
#include <limits>
#include <map>
#include <optional>
#include <stdexcept>
#include <string>
#include <string_view>
#include <utility>
#include <vector>

namespace eez::daily {
// Each block is a task requiring 'need' unmatched opens and returning 'give'.
inline std::optional<std::vector<std::size_t>> order_into_balanced_parentheses(const std::vector<std::string>& blocks){
    struct Block{std::size_t need,give,id;};std::vector<Block> order;
    for(std::size_t i=0;i<blocks.size();++i){std::size_t need=0,give=0;for(char c:blocks[i]){
        if(c=='(')++give;else if(c==')'){if(give)--give;else ++need;}else throw std::invalid_argument("parenthesis required");}
        order.push_back({need,give,i});}
    std::sort(order.begin(),order.end(),[](auto x,auto y){bool up=x.give>=x.need,v=y.give>=y.need;if(up!=v)return up>v;
        if(up&&x.need!=y.need)return x.need<y.need;
        if(!up&&x.give!=y.give)return x.give>y.give;
        return x.id<y.id;});
    std::size_t open=0;std::vector<std::size_t> ids;for(auto b:order){if(open<b.need)return {};
        open-=b.need;if(open>std::numeric_limits<std::size_t>::max()-b.give)throw std::overflow_error("parenthesis depth");
        open+=b.give;ids.push_back(b.id);}
    return open?std::nullopt:std::optional{std::move(ids)};
}

inline std::optional<std::string> next_nonrepeating_word(std::string_view s,std::string_view alphabet="abcdefghijklmnopqrstuvwxyz"){
    std::array<int,256> rank;rank.fill(-1);for(std::size_t j=0;j<alphabet.size();++j){auto c=static_cast<unsigned char>(alphabet[j]);
        if(rank[c]!=-1)throw std::invalid_argument("duplicate alphabet symbol");
        rank[c]=int(j);}
    std::array<bool,256> used{};for(unsigned char c:s){if(rank[c]<0||used[c])throw std::invalid_argument("input is not a diverse word");used[c]=true;}
    for(unsigned char c:alphabet)if(!used[c])return std::string(s)+char(c);
    std::array<bool,256> suffix{};for(auto j=s.size();j>0;){auto c=static_cast<unsigned char>(s[--j]);
        for(auto p=std::size_t(rank[c])+1;p<alphabet.size();++p)if(suffix[static_cast<unsigned char>(alphabet[p])])return std::string(s.substr(0,j))+alphabet[p];
        suffix[c]=true;}
    return {};
}

inline std::uint64_t count_reverse_two_color_readings(std::string_view s,unsigned max_half=18){
    if(s.size()%2)return 0;
    const auto n=s.size()/2;if(n>std::min(max_half,22u))throw std::length_error("half enumeration cap");
    using Key=std::pair<std::string,std::string>;std::map<Key,std::uint64_t> left;
    for(std::uint32_t m=0;m<(std::uint32_t(1)<<n);++m){Key k;
        for(std::size_t j=0;j<n;++j)((m>>j&1)?k.first:k.second)+=s[j];
        ++left[k];}
    std::uint64_t answer=0;
    for(std::uint32_t m=0;m<(std::uint32_t(1)<<n);++m){Key k;
        for(std::size_t j=0;j<n;++j)((m>>j&1)?k.second:k.first)+=s[s.size()-1-j];
        if(auto it=left.find(k);it!=left.end())answer+=it->second;}
    return answer;
}

// Positive word lengths; no words are materialized even if a length is enormous.
inline std::size_t min_alphabet_for_increasing_lengths(const std::vector<std::size_t>& lengths){
    if(lengths.empty())return 0;
    if(std::find(lengths.begin(),lengths.end(),0)!=lengths.end())throw std::invalid_argument("positive word lengths required");
    auto possible=[&](std::size_t base){std::map<std::size_t,std::size_t> nonzero;
        for(std::size_t i=1;i<lengths.size();++i){auto p=lengths[i];if(p>lengths[i-1])continue;
            if(base==1)return false;
            nonzero.erase(nonzero.upper_bound(p),nonzero.end());
            for(;;){if(!p)return false;auto it=nonzero.find(p);
                if(it==nonzero.end()){nonzero[p]=1;break;}
                if(it->second<base-1){++it->second;break;}nonzero.erase(it);--p;}}
        return true;};
    std::size_t lo=1,hi=lengths.size();while(lo<hi){auto m=lo+(hi-lo)/2;if(possible(m))hi=m;else lo=m+1;}return lo;
}

inline std::vector<std::size_t> maximum_adjacent_distinct_factor_ends(std::string_view s){
    // In an optimal partition no block can have length >=5: among >=4 cuts,
    // at most one equals the left neighbour, one the right, and one cuts into equal halves.
    using Row=std::array<std::size_t,5>;std::vector<Row> dp(s.size()+1);
    std::vector<std::array<unsigned char,5>> from(dp.size());
    for(std::size_t r=1;r<=s.size();++r)for(std::size_t k=1;k<=std::min<std::size_t>(4,r);++k){
        auto l=r-k;if(!l){dp[r][k]=1;continue;}
        for(std::size_t j=1;j<=std::min<std::size_t>(4,l);++j)if(dp[l][j]&&(j!=k||s.substr(l-j,j)!=s.substr(l,k)))
            if(dp[r][k]<dp[l][j]+1){dp[r][k]=dp[l][j]+1;from[r][k]=static_cast<unsigned char>(j);}}
    std::vector<std::size_t> ends;std::size_t p=s.size(),k=std::size_t(std::max_element(dp.back().begin(),dp.back().end())-dp.back().begin());
    while(p){ends.push_back(p);auto j=from[p][k];p-=k;k=j;}std::reverse(ends.begin(),ends.end());return ends;
}

// A witness in coordinates of the current word, never more than two deletions.
inline std::optional<std::vector<std::pair<std::size_t,std::size_t>>> erase_unequal_endpoint_intervals(std::string_view s){
    using V=std::vector<std::pair<std::size_t,std::size_t>>;
    if(s.empty())return V{};
    if(s.front()!=s.back())return V{{0,s.size()}};
    for(std::size_t i=1;i<s.size();++i)if(s[i-1]!=s.front()&&s[i]!=s.front())return V{{0,i},{0,s.size()-i}};
    return {};
}

inline std::uint64_t maximum_following_pair_overwrites(std::string_view s){
    std::array<std::uint64_t,256> count{};std::uint64_t len=0,answer=0;
    for(auto i=s.size();i>0;){--i;auto c=static_cast<unsigned char>(s[i]);
        if(i+1<s.size()&&s[i+1]==s[i]){auto delta=len-count[c];
            if(answer>std::numeric_limits<std::uint64_t>::max()-delta)throw std::overflow_error("overwrite count");
            answer+=delta;count.fill(0);count[c]=len;}
        ++count[c];++len;}
    return answer;
}

// Replace any selected adjacent pair by the literal "AB". Return a palindrome witness (not shortest).
inline std::optional<std::vector<std::size_t>> overwrite_ab_to_palindrome(std::string_view s){
    if(s.find_first_not_of("AB")!=s.npos)throw std::invalid_argument("A/B word required");
    std::vector<std::size_t> ops;if(std::equal(s.begin(),s.end(),s.rbegin()))return ops;
    if(s.size()<=2||(s.front()=='A'&&s.back()=='B'))return {};
    if(s.front()=='B'){for(std::size_t i=1;i+1<s.size();++i)ops.push_back(i);}
    else{for(std::size_t i=s.size()-2;i>0;){--i;ops.push_back(i);}}
    return ops;
}

inline bool palindrome_in_both_concatenation_orders(std::string_view s,std::uint64_t k){
    if(s.empty())return true;
    auto n=std::uint64_t(s.size());if(n>std::numeric_limits<std::uint64_t>::max()/3)throw std::length_error("word length bound");
    k%=2*n;
    auto t=[&](std::uint64_t i){std::uint64_t j=(k>n&&i<n)?n-1-i:k-1-i;return s[std::size_t(j)];};
    auto value=[&](std::uint64_t i,bool before){if(before){if(i<k)return t(i);return s[std::size_t(i-k)];}
        if(i<n)return s[std::size_t(i)];
        return t(i-n);};
    for(bool before:{false,true})for(std::uint64_t i=0;i<(n+k)/2;++i)if(value(i,before)!=value(n+k-1-i,before))return false;
    return true;
}

struct RotationalOrbitRepair {std::size_t rotations,edits;std::string word;};
inline RotationalOrbitRepair minimize_rotations_after_substitution(std::string_view s,std::size_t budget){
    if(s.empty())return {1,0,{}};
    auto n=s.size();std::vector<std::size_t> divisors;
    for(std::size_t d=1;d<=n/d;++d)if(n%d==0){divisors.push_back(d);if(n/d!=d)divisors.push_back(n/d);}
    std::sort(divisors.begin(),divisors.end());
    for(auto d:divisors){std::string block(d,' ');std::size_t cost=0;
        for(std::size_t r=0;r<d;++r){std::array<std::size_t,256> count{};
            for(auto i=r;i<n;i+=d)++count[static_cast<unsigned char>(s[i])];
            auto it=std::max_element(count.begin(),count.end());block[r]=char(it-count.begin());cost+=n/d-*it;if(cost>budget)break;}
        if(cost<=budget){std::string w(s);for(std::size_t i=0;i<n;++i)w[i]=block[i%d];return {d,cost,std::move(w)};}}
    throw std::logic_error("unreachable word period");
}
} // namespace eez::daily
