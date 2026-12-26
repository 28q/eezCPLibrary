#pragma once // eez CP Library: https://github.com/28q/eezCPLibrary/blob/main/daily/string/DecimalAndBinaryWordChanges.hpp
// https://28q.github.io/eezCPLibrary/daily/string/DecimalAndBinaryWordChanges.hpp.html
#include "../math/SignedDecimalInteger.hpp"
#include <algorithm>
#include <array>
#include <cstddef>
#include <cstdint>
#include <limits>
#include <optional>
#include <stdexcept>
#include <string>
#include <string_view>
#include <utility>
#include <vector>

namespace eez::daily {
namespace digit_change_detail {
inline void decimal(std::string_view s,bool canonical=false) {
    if(s.empty()||(canonical&&s.size()>1&&s.front()=='0')||
       !std::all_of(s.begin(),s.end(),[](char c){return '0'<=c&&c<='9';}))
        throw std::invalid_argument("invalid decimal word");
}
inline void binary(std::string_view s) {
    for(char c:s)if(c!='0'&&c!='1')throw std::invalid_argument("binary word required");
}
}
// Nearest DIFFERENT nonnegative canonical decimal palindrome; tie -> smaller.
inline std::string nearest_other_decimal_palindrome(std::string_view s) {
    digit_change_detail::decimal(s,true);
    const auto n=s.size(),h=n/2+n%2;
    using Big=SignedDecimalInteger;
    const Big value(s),one("1"),pref(s.substr(0,h)),zero;
    std::optional<Big> best,dist;
    auto offer=[&](const Big& cand){
        if(cand==value||cand<zero)return;
        const auto gap=cand>value?cand-value:value-cand;
        if(!dist||gap<*dist||(gap==*dist&&cand<*best)){best=cand;dist=gap;}
    };
    offer(Big(n==1?"0":std::string(n-1,'9')));offer(Big("1"+std::string(n-1,'0')+"1"));
    for(const auto& v:{pref-one,pref,pref+one})if(v>=zero){
        auto p=v.str();if(p.size()!=h||(p=="0"&&n>1))continue;
        auto w=p+p.substr(0,n/2);std::reverse(w.begin()+h,w.end());offer(Big(w));
    }
    return best->str();
}

// Split into at least two unsigned decimal numbers, each predecessor minus one.
// Leading zeroes belong to the individual original factors.
inline std::optional<std::vector<std::size_t>> descending_unit_decimal_cuts(std::string_view s) {
    digit_change_detail::decimal(s);
    const SignedDecimalInteger zero,one("1");
    for(std::size_t p=1;p<s.size();++p) {
        SignedDecimalInteger prev(s.substr(0,p));std::vector<std::size_t> ends{p};
        std::size_t i=p;
        while(prev>zero&&i<s.size()){
            prev=prev-one;
            if(prev==zero) {
                if(s.find_first_not_of('0',i)==std::string_view::npos){ends.push_back(s.size());return ends;}
                break;
            }
            while(i<s.size()&&s[i]=='0')++i;
            auto t=prev.str();if(!s.substr(i).starts_with(t))break;
            i+=t.size();ends.push_back(i);
        }
        if(ends.size()>1&&ends.back()==s.size())return ends;
    }
    return {};
}

// k nonempty parts, each length >= min_len, first digit in {2,3,5,7},
// final digit outside. Count modulo 1e9+7.
inline std::uint32_t prime_head_decimal_partitions(std::string_view s,std::size_t k,std::size_t min_len) {
    constexpr std::uint32_t mod=1000000007;
    for(char c:s)if(c<'0'||c>'9')throw std::invalid_argument("decimal digits required");
    if(!min_len)throw std::invalid_argument("positive part length required");
    if(!k)return s.empty();
    if(k>s.size()/min_len)return 0;
    auto prime=[](char c){return c=='2'||c=='3'||c=='5'||c=='7';};
    std::vector<std::uint32_t> dp(s.size()+1),next(dp.size());dp[0]=1;
    for(std::size_t j=0;j<k;++j){
        std::uint32_t ways=0;std::fill(next.begin(),next.end(),0u);
        for(std::size_t end=min_len;end<=s.size();++end){
            auto l=end-min_len;
            if(prime(s[l])){ways+=dp[l];if(ways>=mod)ways-=mod;}
            if(!prime(s[end-1]))next[end]=ways;
        }
        dp.swap(next);
    }
    return dp.back();
}

// Repeatedly halve even numbers and add one to odd numbers until 1.
inline std::size_t binary_increment_halve_steps(std::string_view bits) {
    digit_change_detail::binary(bits);
    if(bits.empty()||bits[0]!='1')throw std::invalid_argument("positive canonical binary word required");
    std::size_t ans=0; unsigned carry=0;
    auto add=[&](std::size_t n){if(ans>std::numeric_limits<std::size_t>::max()-n)throw std::overflow_error("step count");ans+=n;};
    for(auto i=bits.size();i>1;){--i; auto b=unsigned(bits[i]-'0')+carry;add(1+(b==1));carry=(b!=0);}
    add(carry);return ans;
}

// On a binary word allow local rules 00 -> 10 and 10 -> 01. Return max word.
inline std::string maximal_binary_pair_rewrite(std::string_view s) {
    digit_change_detail::binary(s);auto first=s.find('0');
    if(first==std::string_view::npos)return std::string(s);
    auto z=std::count(s.begin(),s.end(),'0');std::string out(s.size(),'1');out[first+std::size_t(z)-1]='0';return out;
}

// W1=0; W(i+1)=W(i) 1 reverse(complement(W(i))). Query one-based position
// without computing 2^level; valid for every positive level and uint64 position.
inline bool reflected_inverted_word_bit(std::size_t level,std::uint64_t k) {
    if(!level||!k||(level<64&&k>=(std::uint64_t(1)<<level)))throw std::out_of_range("word level/position");
    level=std::min<std::size_t>(64,level);bool flip=false;
    while(level>1) {
        auto mid=std::uint64_t(1)<<(level-1);
        if(k==mid)return !flip;
        if(k>mid){k=mid-(k-mid);flip=!flip;}
        --level;
    }
    return flip;
}

// Alice and Bob alternate filling one '?' with a digit; Alice wants different
// half sums, Bob wants equal half sums. Alice moves first.
inline bool unequal_halves_game_first_wins(std::string_view s) {
    if(s.size()%2)throw std::invalid_argument("even length required");
    if(s.size()>std::size_t(std::numeric_limits<std::int64_t>::max()/18))throw std::length_error("sum game cap");
    std::int64_t balance=0,holes=0;
    for(std::size_t i=0;i<s.size();++i){
        int sign=i<s.size()/2?1:-1;
        if(s[i]=='?')holes+=sign;
        else if(s[i]>='0'&&s[i]<='9')balance+=sign*(s[i]-'0');
        else throw std::invalid_argument("decimal digit or ? required");
    }
    return holes%2!=0 || 2*balance+9*holes!=0;
}

// Use any nonempty submultiset of the digit supply, no leading zero unless just "0".
inline std::string greatest_digit_bag_palindrome(std::string_view digits) {
    digit_change_detail::decimal(digits);
    std::array<std::size_t,10> have{};for(char c:digits)++have[c-'0'];
    std::string left;
    for(int i=9;i>=0;--i)if(i||!left.empty()){left.append(have[i]/2,char('0'+i));have[i]%=2;}
    auto out=left;
    for(int i=9;i>=0;--i)if(have[i]){out+=char('0'+i);break;}
    out.append(left.rbegin(),left.rend());return out;
}

// Exactly three nonempty pieces with equal numbers of one-bits.
inline std::uint32_t three_equal_onecount_splits(std::string_view s) {
    constexpr std::uint64_t mod=1000000007;
    digit_change_detail::binary(s);
    if(s.size()<3)return 0;
    const auto total=std::size_t(std::count(s.begin(),s.end(),'1'));
    if(total%3)return 0;
    if(!total){std::uint64_t a=s.size()-1,b=s.size()-2; if(a%2==0)a/=2;else b/=2;return std::uint32_t((a%mod)*(b%mod)%mod);}
    // Counts of prefix-boundary positions with exactly total/3 and 2total/3 ones.
    std::size_t sum=0,a=0,b=0;
    for(auto c:s){sum+=c=='1';a+=sum==total/3;b+=sum==2*(total/3);}
    return std::uint32_t((a%mod)*(b%mod)%mod);
}

// Choose one source digit and change all copies to one chosen digit;
// independently maximize/minimize the resulting canonical positive decimal word.
struct GlobalDigitExtremes {std::string maximum,minimum,difference;};
inline GlobalDigitExtremes nonzero_digit_remap_extremes(std::string_view s) {
    digit_change_detail::decimal(s,true);
    if(s=="0")throw std::invalid_argument("positive input required");
    std::string mx(s),mn(s);
    auto i=s.find_first_not_of('9');if(i!=s.npos)std::replace(mx.begin(),mx.end(),s[i],'9');
    if(s[0]!='1')std::replace(mn.begin(),mn.end(),s[0],'1');
    else {auto j=s.find_first_not_of("01");if(j!=s.npos)std::replace(mn.begin(),mn.end(),s[j],'0');}
    auto diff=(SignedDecimalInteger(mx)-SignedDecimalInteger(mn)).str();
    return {std::move(mx),std::move(mn),std::move(diff)};
}
} // namespace eez::daily
