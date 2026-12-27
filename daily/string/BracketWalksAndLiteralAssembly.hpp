#pragma once // eez CP Library: https://github.com/28q/eezCPLibrary/blob/main/daily/string/BracketWalksAndLiteralAssembly.hpp
// https://28q.github.io/eezCPLibrary/daily/string/BracketWalksAndLiteralAssembly.hpp.html
#include <algorithm>
#include <array>
#include <cstdint>
#include <limits>
#include <map>
#include <optional>
#include <set>
#include <span>
#include <stdexcept>
#include <string>
#include <string_view>
#include <utility>
#include <vector>
namespace eez::daily {
class DynamicDyckWalkOnWord{
    std::string s_;std::set<std::size_t> same_;
    void refresh(std::size_t i){if(i>=s_.size()||i+1==s_.size())return;if(s_[i]==s_[i+1])same_.insert(i);else same_.erase(i);}
public:
    explicit DynamicDyckWalkOnWord(std::string s):s_(std::move(s)){for(std::size_t i=0;i<s_.size();++i){if(s_[i]!='('&&s_[i]!=')')throw std::invalid_argument("expected brackets");refresh(i);}}
    bool possible()const{return !s_.empty()&&s_.size()%2==0&&s_.front()=='('&&s_.back()==')'&&(same_.empty()||(s_[*same_.begin()]=='('&&s_[*same_.rbegin()]==')'));}
    bool flip(std::size_t i){if(i>=s_.size())throw std::out_of_range("bracket");s_[i]=s_[i]=='('?')':'(';if(i)refresh(i-1);refresh(i);return possible();}
};
inline std::int64_t sum_balancing_costs_by_rotations_or_insertions(std::string_view s){
    if(s.size()>1000000)throw std::length_error("exact sum length limit");
    int n=int(s.size()),h=0;std::vector<std::int64_t> freq(2*n+1);std::vector<std::pair<int,int>> stack;
    std::int64_t mins=0,tail=0;auto accept=[&](int v){++freq[v+n];int count=1;while(!stack.empty()&&stack.back().first>=v){auto [u,k]=stack.back();stack.pop_back();tail-=std::int64_t(u)*k;count+=k;}stack.emplace_back(v,count);tail+=std::int64_t(v)*count;mins+=tail-v;};
    accept(0);for(char c:s){if(c!='('&&c!=')')throw std::invalid_argument("expected brackets");h+=c=='('?1:-1;accept(h);}
    std::int64_t maxima=0,less=0;for(int v=-n;v<=n;++v){auto f=freq[v+n];maxima+=v*(less*f+f*(f-1)/2);less+=f;}return maxima-mins;
}
struct SourceWordPiece{std::size_t row,start,length;};
inline std::optional<std::vector<SourceWordPiece>> spell_by_multiword_factors_of_length_at_least_two(std::span<const std::string> words,std::string_view target){
    std::map<std::string_view,SourceWordPiece> dict;for(std::size_t row=0;row<words.size();++row){std::string_view w=words[row];for(std::size_t i=0;i<w.size();++i)for(unsigned k:{2,3})if(w.size()-i>=k)dict.try_emplace(w.substr(i,k),row,i,k);}
    std::vector<std::optional<SourceWordPiece>> prev(target.size()+1);prev[0]=SourceWordPiece{};for(std::size_t i=0;i<target.size();++i)if(prev[i]){
        for(unsigned k:{2,3})if(target.size()-i>=k){auto it=dict.find(target.substr(i,k));if(it!=dict.end())prev[i+k]=it->second;}
    }
    if(!prev.back())return {};
    std::vector<SourceWordPiece> out;for(auto i=target.size();i;){auto v=*prev[i];out.push_back(v);i-=v.length;}std::reverse(out.begin(),out.end());return out;
}
inline std::optional<std::string> relabel_word_into_lexicographic_interval(std::string_view s,std::string_view lo,std::string_view hi,int alphabet){
    if(s.size()!=lo.size()||lo.size()!=hi.size()||alphabet<0||alphabet>26)throw std::invalid_argument("invalid bounds");
    for(auto w:{s,lo,hi})for(char c:w)if(c<'a'||c>='a'+alphabet)throw std::invalid_argument("letter outside alphabet");
    if(lo>hi)return {};
    using A=std::array<int,26>;A map;map.fill(-1);std::array<bool,26> used{};std::optional<A> pivot;bool exact=true;
    for(std::size_t i=0;i<s.size();++i){int c=s[i]-'a',v=lo[i]-'a';if(map[c]>=0){if(map[c]==v)continue;if(map[c]>v)pivot=map;exact=false;break;}
        for(int d=v+1;d<alphabet;++d)if(!used[d]){pivot=map;(*pivot)[c]=d;break;}
        if(used[v]){exact=false;break;}used[v]=true;map[c]=v;
    }
    if(!exact){if(!pivot)return {};map=*pivot;}used.fill(false);for(auto v:map)if(v>=0)used[v]=true;int next=0;
    auto fill=[&](int c){if(map[c]<0){while(used[next])++next;map[c]=next;used[next]=true;}};
    std::string image;image.reserve(s.size());for(char c:s){fill(c-'a');image+=char('a'+map[c-'a']);}
    if(image>hi)return {};
    std::string key(alphabet,'a');for(int j=0;j<alphabet;++j){fill(j);key[j]=char('a'+map[j]);}return key;
}
struct EqualPairRepaintPlan{std::size_t length;std::vector<std::pair<std::size_t,char>> steps;};
inline EqualPairRepaintPlan shortest_by_equal_pair_repaint_merge(std::string_view s,char final_letter='a'){
    auto eq=std::adjacent_find(s.begin(),s.end());if(eq==s.end())return {s.size(),{}};
    auto i=std::size_t(eq-s.begin()),right=i+2;EqualPairRepaintPlan out{1,{}};out.steps.reserve(s.size()-1);
    for(;;){char c=i?s[i-1]:(right<s.size()?s[right]:final_letter);out.steps.emplace_back(i,c);if(i)--i;else if(right<s.size())++right;else break;}return out;
}
inline std::string least_word_after_exact_reversals_or_mirror_appends(std::string_view w,std::uint64_t moves){
    if(!moves)return std::string(w);
    std::string s(w),r(w.rbegin(),w.rend());auto& base=moves%2?r:s;auto& other=moves%2?s:r;
    auto candidate=other+base;return std::min(base,candidate);
}
struct TypingInsertion{std::size_t index;char letter;std::uint64_t score;};
inline std::optional<TypingInsertion> maximize_typing_transitions_by_one_insertion(std::string_view s,std::string_view allowed="abcdefghijklmnopqrstuvwxyz"){
    if(allowed.empty())return {};
    std::uint64_t base=s.empty()?0:2;for(std::size_t i=1;i<s.size();++i)base+=1+(s[i]!=s[i-1]);std::optional<TypingInsertion> best;
    for(std::size_t i=0;i<=s.size();++i){for(char c:allowed){int add;if(s.empty())add=2;else if(i==0)add=1+(c!=s[0]);else if(i==s.size())add=1+(c!=s.back());else add=1+(c!=s[i-1])+(c!=s[i])-(s[i-1]!=s[i]);
        auto val=base+std::uint64_t(add);if(!best||val>best->score)best=TypingInsertion{i,c,val};
    }}
    return best;
}
struct NestedWordLevel{std::size_t words=0,longest=0;};
inline std::vector<NestedWordLevel> word_runs_by_parenthesis_depth(std::string_view s){
    std::vector<NestedWordLevel> prof(1);std::size_t d=0;auto letter=[](char c){return (c>='a'&&c<='z')||(c>='A'&&c<='Z');};for(std::size_t i=0;i<s.size();){
        if(letter(s[i])){auto j=i+1;while(j<s.size()&&letter(s[j]))++j;++prof[d].words;prof[d].longest=std::max(prof[d].longest,j-i);i=j;continue;}
        auto c=s[i++];if(c=='('){if(++d==prof.size())prof.emplace_back();}else if(c==')'){if(!d)throw std::invalid_argument("extra closing parenthesis");--d;}else if(c!='_')throw std::invalid_argument("invalid separator");
    }if(d)throw std::invalid_argument("unclosed parenthesis");return prof;
}
inline std::int64_t even_odd_factor_take_game_margin(std::string_view s){
    auto value=[](char c){if(c<'a'||c>'z')throw std::invalid_argument("expected lowercase");return c-'a'+1;};if(s.size()>std::uint64_t(std::numeric_limits<std::int64_t>::max())/26)throw std::length_error("game score");
    std::int64_t total=0;for(auto c:s)total+=value(c);return s.size()%2?total-2*std::min(value(s.front()),value(s.back())):total;
}
inline std::optional<std::vector<std::size_t>> erase_chosen_letters_first_occurrences(std::string_view s,std::string_view target){
    std::array<std::size_t,256> left{},need{};for(unsigned char c:s)++left[c];for(unsigned char c:target)++need[c];for(int c=0;c<256;++c){if(need[c]>left[c])return {};left[c]-=need[c];}
    std::vector<std::size_t> removed;std::size_t j=0;for(std::size_t i=0;i<s.size();++i){auto c=static_cast<unsigned char>(s[i]);if(left[c]){--left[c];removed.push_back(i);}else if(j==target.size()||s[i]!=target[j++])return {};}return removed;
}
} // namespace eez::daily
