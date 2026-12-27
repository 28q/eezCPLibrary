#pragma once // eez CP Library: https://github.com/28q/eezCPLibrary/blob/main/daily/string/OneWayCopyAndRunGrammar.hpp
// https://28q.github.io/eezCPLibrary/daily/string/OneWayCopyAndRunGrammar.hpp.html
#include "Manacher.hpp"
#include "SuffixIndex.hpp"
#include <algorithm>
#include <array>
#include <cstddef>
#include <cstdint>
#include <deque>
#include <limits>
#include <map>
#include <optional>
#include <stdexcept>
#include <string>
#include <string_view>
#include <utility>
#include <vector>
namespace eez::daily {
struct ParallelCopyFromLeftPlan {std::size_t rounds;std::vector<std::size_t> origin;};
inline std::optional<ParallelCopyFromLeftPlan> shortest_parallel_left_copy(std::string_view s,std::string_view t){
    if(s.size()!=t.size())return {};
    auto n=s.size(),j=n;ParallelCopyFromLeftPlan plan{0,std::vector<std::size_t>(n)};
    for(auto i=n;i-- >0;){j=std::min(i,j);while(s[j]!=t[i]){if(!j)return {};--j;}plan.origin[i]=j;plan.rounds=std::max(plan.rounds,i-j);}return plan;
}
template<class F>inline std::optional<std::size_t> emit_parallel_left_copy_rounds(std::string s,std::string_view t,std::size_t limit,F emit){
    auto p=shortest_parallel_left_copy(s,t);if(!p||p->rounds>limit)return {};
    for(std::size_t left=p->rounds;left>0;--left){auto row=s;for(std::size_t i=0;i<t.size();++i){auto j=std::max(p->origin[i],i<std::size_t(left-1)?0:i-(left-1));row[j]=t[i];}
        emit(std::as_const(row));s=std::move(row);}return p->rounds;
}
inline std::optional<std::vector<std::pair<std::size_t,std::size_t>>> minimum_nonpalindromic_partition(std::string_view s){
    using Parts=std::vector<std::pair<std::size_t,std::size_t>>;auto n=s.size();if(!n)return Parts{};Manacher m(s);
    if(!m.is_palindrome(0,n))return Parts{{0,n}};
    for(std::size_t i=1;i<n;++i)if(!m.is_palindrome(0,i)&&!m.is_palindrome(i,n))return Parts{{0,i},{i,n}};
    return {};
}
class DoubleOneSlideIndex {
    std::vector<std::size_t> count_;std::optional<SuffixIndex> suffix_;std::size_t split_;
public:
    explicit DoubleOneSlideIndex(std::string_view s):count_(s.size()+1){std::string p;
        for(std::size_t i=0;i<s.size();++i){if(s[i]!='0'&&s[i]!='1')throw std::invalid_argument("binary word");
            count_[i+1]=count_[i]+(s[i]=='0');if(s[i]=='0')p+=char('0'+i%2);}
        split_=p.size()+1;auto text=p+"#";for(char c:p)text+=(c=='0'?'1':'0');suffix_.emplace(std::string_view(text));}
    bool equivalent(std::size_t a,std::size_t b,std::size_t len)const{
        auto n=count_.size()-1;if(a>n||b>n||len>n-a||len>n-b)throw std::out_of_range("factor");
        auto z=count_[a+len]-count_[a];if(z!=count_[b+len]-count_[b])return false;
        return !z||std::size_t(suffix_->lce(int(count_[a]),int(count_[b]+((a%2!=b%2)?split_:0))))>=z;}
};
inline std::optional<std::uint64_t> minimum_double_one_slides(std::string_view s,std::string_view t){
    if(s.find_first_not_of("01")!=s.npos||t.find_first_not_of("01")!=t.npos)throw std::invalid_argument("binary words");
    if(s.size()!=t.size())return {};
    std::uint64_t ans=0;
    for(auto p=s.find('0'),q=t.find('0');;p=s.find('0',p+1),q=t.find('0',q+1)){
        if(p==s.npos||q==t.npos)return p==q?std::optional<std::uint64_t>{ans}:std::nullopt;
        if(p%2!=q%2)return {};
        auto d=(std::max(p,q)-std::min(p,q))/2;if(d>std::numeric_limits<std::uint64_t>::max()-ans)throw std::overflow_error("slide count");ans+=d;}
}
struct RepeatedPhraseAbbreviation {std::size_t length,word_count;std::vector<std::size_t> starts;};
inline RepeatedPhraseAbbreviation minimum_length_with_one_acronym(const std::vector<std::string>& words){
    auto n=words.size();std::vector<std::size_t> ids(n),pref(n+1);std::map<std::string_view,std::size_t> dict;
    for(std::size_t i=0;i<n;++i){auto& w=words[i];if(w.empty()||w.find(' ')!=w.npos)throw std::invalid_argument("nonempty space-free word");
        if(w.size()>std::numeric_limits<std::size_t>::max()-pref[i])throw std::overflow_error("text length");
        pref[i+1]=pref[i]+w.size();ids[i]=dict.try_emplace(w,dict.size()).first->second;}
    if(n&&n-1>std::numeric_limits<std::size_t>::max()-pref[n])throw std::overflow_error("text length");
    auto original=pref[n]+(n?n-1:0);RepeatedPhraseAbbreviation best{original,0,{}};
    if(!n)return best;
    std::vector<std::vector<std::size_t>> lcp(n+1,std::vector<std::size_t>(n+1));
    for(auto i=n;i-- >0;)for(auto j=n;j-- >i;)if(ids[i]==ids[j])lcp[i][j]=1+lcp[i+1][j+1];
    for(std::size_t i=0;i<n;++i)for(std::size_t m=1;m<=(n-i)/2;++m){auto saving=pref[i+m]-pref[i]-1;
        std::vector<std::size_t> starts{i};for(auto j=i+m;j<=n-m;){if(lcp[i][j]>=m){starts.push_back(j);j+=m;}else ++j;}
        if(starts.size()>=2&&original-saving*starts.size()<best.length)best={original-saving*starts.size(),m,std::move(starts)};}
    return best;
}
struct JoinedRadixValue {std::uint64_t minimum;std::vector<std::uint64_t> digits;};
inline std::optional<JoinedRadixValue> minimum_value_of_joined_radix_digits(std::string_view s,std::uint64_t base){
    using U=std::uint64_t;constexpr U lim=std::numeric_limits<U>::max();if(base<2||s.empty()||s.find_first_not_of("0123456789")!=s.npos)throw std::invalid_argument("base or spelling");
    if(s[0]=='0'&&s.size()!=1)return {};
    struct State{bool valid=false,over=false;U val=0,digit=0;std::size_t prev=0;};std::vector<State> dp(s.size()+1);dp[0].valid=true;
    for(std::size_t i=0;i<s.size();++i)if(dp[i].valid){U d=0;for(std::size_t j=i;j<s.size();++j){
        U a=unsigned(s[j]-'0');if((s[i]=='0'&&j>i)||a>=base||d>(base-1-a)/10)break;d=10*d+a;
        bool over=dp[i].over||dp[i].val>(lim-d)/base;U v=over?0:dp[i].val*base+d;auto& cell=dp[j+1];
        if(!cell.valid||(!over&&(cell.over||v<cell.val)))cell={true,over,v,d,i};}}
    if(!dp.back().valid)return {};
    if(dp.back().over)throw std::overflow_error("minimum radix value");
    JoinedRadixValue ans{dp.back().val,{}};for(auto j=s.size();j;j=dp[j].prev)ans.digits.push_back(dp[j].digit);std::reverse(ans.digits.begin(),ans.digits.end());return ans;
}
inline std::optional<std::size_t> split_at_self_filtered_echo(std::string_view word,char omitted='a'){
    auto kept=word.size()-std::count(word.begin(),word.end(),omitted);if(kept%2)return {};auto cut=word.size()-kept/2,j=cut;
    for(std::size_t i=0;i<cut;++i)if(word[i]!=omitted){if(j==word.size()||word[i]!=word[j++])return {};}
    return j==word.size()?std::optional<std::size_t>{cut}:std::nullopt;
}
inline std::string undo_successive_left_median_erasure(std::string_view trace){
    std::deque<char> q;for(std::size_t i=0;i<trace.size();++i){if((trace.size()-i)%2==0)q.push_front(trace[i]);else q.push_back(trace[i]);}
    // The left/right placement of the forward trace alternates; parity is fixed by the original length.
    return {q.begin(),q.end()};
}
struct CyclicBlockMaximum {std::size_t blocks;std::vector<std::size_t> starts;};
inline CyclicBlockMaximum rotations_with_most_equal_runs(std::string_view s){
    auto n=s.size();if(!n)return {0,{0}};std::size_t cuts=0;for(std::size_t i=0;i<n;++i)cuts+=s[i]!=s[i?i-1:n-1];CyclicBlockMaximum out{0,{}};
    for(std::size_t i=0;i<n;++i){auto val=1+cuts-(s[i]!=s[i?i-1:n-1]);if(val>out.blocks){out.blocks=val;out.starts.clear();}if(val==out.blocks)out.starts.push_back(i);}return out;
}
inline std::vector<std::size_t> erase_nested_subsequence_until_none(std::string_view s){
    if(s.find_first_not_of("()")!=s.npos)throw std::invalid_argument("brackets");
    std::size_t i=0,j=s.size();std::vector<std::size_t> a,b;while(i<j){
        while(i<j&&s[i]!= '(')++i;
        while(i<j&&s[j-1]!=')')--j;
        if(j-i<2)break;
        a.push_back(i++);b.push_back(--j);}
    a.insert(a.end(),b.rbegin(),b.rend());return a;
}
inline std::vector<std::size_t> binary_run_signatures_after_optional_internal_flip(std::string_view s){
    if(s.find_first_not_of("01")!=s.npos)throw std::invalid_argument("binary word");
    if(s.empty())return {0};
    std::size_t runs=1;for(std::size_t i=1;i<s.size();++i)runs+=s[i]!=s[i-1];std::vector<std::size_t> v{runs};
    bool lower=false,higher=false;for(std::size_t i=1;i+1<s.size();++i)if(s[i-1]==s[i+1]){if(s[i]==s[i-1])higher=true;else lower=true;}
    if(lower)v.insert(v.begin(),runs-2);
    if(higher)v.push_back(runs+2);
    return v;
}
}
