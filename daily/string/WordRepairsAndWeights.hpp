#pragma once // eez CP Library: https://github.com/28q/eezCPLibrary/blob/main/daily/string/WordRepairsAndWeights.hpp
// https://28q.github.io/eezCPLibrary/daily/string/WordRepairsAndWeights.hpp.html
#include <algorithm>
#include <array>
#include <bit>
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
inline std::string balanced_abc_without_two_pairs(std::size_t n,std::string_view p,std::string_view q){
    for(auto s:{p,q})if(s.size()!=2||s.find_first_not_of("abc")!=s.npos)throw std::invalid_argument("two a/b/c bytes required");
    if(n>std::string().max_size()/3)throw std::length_error("word too long");
    std::string order="abc";
    do{for(bool blocks:{false,true}){std::string word;word.reserve(3*n);
        if(blocks)for(char c:order)word.append(n,c);else for(std::size_t i=0;i<n;++i)word+=order;
        if(word.find(p)==word.npos&&word.find(q)==word.npos)return word;
    }}while(std::next_permutation(order.begin(),order.end()));
    throw std::logic_error("unreachable abc pair constraints");
}

struct MirrorPeriodRepair {std::size_t changes;std::string word;};
inline MirrorPeriodRepair repair_palindromic_period(std::string_view s,std::size_t k){
    if(!k)throw std::invalid_argument("positive period required");
    k=std::min(k,s.size());MirrorPeriodRepair out{0,std::string(s)};
    for(std::size_t r=0;r<k;++r){auto other=(s.size()-1-r)%k;if(other<r)continue;
        std::array<std::size_t,256> count{};auto scan=[&](auto f){for(auto i=r;i<s.size();i+=k)f(i);
            if(other!=r)for(auto i=other;i<s.size();i+=k)f(i);};
        scan([&](auto i){++count[static_cast<unsigned char>(s[i])];});
        auto c=static_cast<unsigned char>(std::max_element(count.begin(),count.end())-count.begin());
        scan([&](auto i){out.changes+=static_cast<unsigned char>(s[i])!=c;out.word[i]=char(c);});
    }
    return out;
}

// Each symbol class consistently becomes '(' or ')'.
inline std::optional<std::string> bracket_by_symbol_class(std::string_view s,unsigned class_cap=16){
    if(s.empty())return std::string();
    if(s.size()%2||s.front()==s.back())return {};
    std::array<int,256> index;index.fill(-1);int n=0;for(unsigned char c:s)if(index[c]<0)index[c]=n++;
    if(unsigned(n)>class_cap||n>=31)throw std::length_error("class choice cap");
    const auto begin=index[static_cast<unsigned char>(s.front())],end=index[static_cast<unsigned char>(s.back())];
    for(std::uint32_t m=0;m<(std::uint32_t(1)<<n);++m)if((m>>begin&1)&&!(m>>end&1)){
        std::size_t depth=0;bool ok=true;std::string w;for(unsigned char c:s)if(m>>index[c]&1){++depth;w+='(';}
            else{if(!depth){ok=false;break;}--depth;w+=')';}
        if(ok&&!depth)return w;
    }
    return {};
}

inline std::string minimum_increment_reinserted_digits(std::string_view s){
    std::array<std::size_t,10> supply{};int floor=10;
    for(auto i=s.size();i>0;){char c=s[--i];if(c<'0'||c>'9')throw std::invalid_argument("decimal digit required");
        int d=c-'0';if(d>floor)d=std::min(9,d+1);else floor=d;++supply[d];}
    std::string out;for(int i=0;i<10;++i)out.append(supply[i],char('0'+i));return out;
}

struct BinaryTrimCost {std::size_t cost,l,r;};
inline BinaryTrimCost min_zero_inside_one_outside(std::string_view s){
    std::size_t ones=0;for(char c:s){if(c!='0'&&c!='1')throw std::invalid_argument("binary word required");ones+=c=='1';}
    std::size_t zeros=std::count(s.begin(),s.begin()+ones,'0');BinaryTrimCost ans{zeros,0,ones};
    for(std::size_t r=ones;r<s.size();++r){zeros+=s[r]=='0';zeros-=s[r-ones]=='0';if(zeros<ans.cost)ans={zeros,r-ones+1,r+1};}
    return ans;
}

inline std::optional<std::string> least_equidistant_binary_word(std::string_view a,std::string_view b){
    if(a.size()!=b.size())throw std::invalid_argument("unequal binary lengths");
    std::size_t diff=0;for(std::size_t i=0;i<a.size();++i){
        if((a[i]!='0'&&a[i]!='1')||(b[i]!='0'&&b[i]!='1'))throw std::invalid_argument("binary words required");
        diff+=a[i]!=b[i];}
    if(diff%2)return {};
    std::size_t x=diff/2,y=x;std::string w(a.size(),'0');
    for(std::size_t i=0;i<a.size();++i)if(a[i]!=b[i]){
        if(x&&(a[i]=='0'||!y)){w[i]=a[i];--x;}else{w[i]=b[i];--y;}}
    return w;
}

inline std::string longest_repeatable_subsequence_word(std::string_view s,std::size_t k,unsigned max_len=7){
    if(!k)throw std::invalid_argument("positive repetition required");
    if(k==1)return std::string(s);
    std::array<std::size_t,256> quota{};for(unsigned char c:s)++quota[c];
    std::vector<unsigned char> letters;std::size_t total=0;for(int i=0;i<256;++i){quota[i]/=k;total+=quota[i];if(quota[i])letters.push_back(static_cast<unsigned char>(i));}
    if(total>std::min(max_len,10u))throw std::length_error("candidate length exceeds budget");
    std::string w,best;
    auto fits=[&](){std::size_t phase=0,cycles=0;for(char c:s)if(c==w[phase]){if(++phase==w.size()){phase=0;if(++cycles==k)return true;}}return false;};
    auto dfs=[&](auto&& self)->void{for(auto it=letters.rbegin();it!=letters.rend();++it){auto c=*it;if(!quota[c])continue;
        --quota[c];w+=char(c);if(fits()){if(w.size()>best.size())best=w;self(self);}w.pop_back();++quota[c];}};
    dfs(dfs);return best;
}

struct WeightedWordHarvest {std::size_t copies;std::uint64_t deleted_cost;};
// Keep arbitrary text between completed, contiguous copies; skipped bytes WITHIN a copy must be deleted.
inline WeightedWordHarvest best_costed_literal_harvest(std::string_view s,std::string_view pattern,
                                                        const std::vector<std::uint64_t>& deletion_cost){
    if(s.size()!=deletion_cost.size()||pattern.empty())throw std::invalid_argument("cost size or empty literal");
    std::uint64_t total=0;for(auto x:deletion_cost){if(x>std::numeric_limits<std::uint64_t>::max()-total)throw std::length_error("sum of costs exceeds uint64");total+=x;}
    std::vector<std::optional<WeightedWordHarvest>> dp(pattern.size()),next(dp.size());dp[0]=WeightedWordHarvest{0,0};
    auto offer=[&](std::size_t state,WeightedWordHarvest v){auto& x=next[state];
        if(!x||v.copies>x->copies||(v.copies==x->copies&&v.deleted_cost<x->deleted_cost))x=v;};
    for(std::size_t i=0;i<s.size();++i){std::fill(next.begin(),next.end(),std::nullopt);
        for(std::size_t p=0;p<dp.size();++p)if(dp[p]){
            auto v=*dp[p];offer(p,{v.copies,v.deleted_cost+(p?deletion_cost[i]:0)});
            if(s[i]==pattern[p]){if(p+1==pattern.size())offer(0,{v.copies+1,v.deleted_cost});else offer(p+1,v);}
        }
        dp.swap(next);}
    return *dp[0];
}

inline std::uint64_t distinct_cyclic_alphabet_factors(std::string_view s,std::string_view cycle="abcdefghijklmnopqrstuvwxyz"){
    if(cycle.empty())throw std::invalid_argument("nonempty cycle required");
    std::array<int,256> rank;rank.fill(-1);for(std::size_t i=0;i<cycle.size();++i){auto c=static_cast<unsigned char>(cycle[i]);
        if(rank[c]!=-1)throw std::invalid_argument("distinct cycle bytes required");
        rank[c]=int(i);}
    std::array<std::uint64_t,256> best{};int prev=-1;std::uint64_t len=0;
    for(unsigned char c:s){auto r=rank[c];if(r<0)len=0;
        else if(prev>=0&&r==(prev+1)%int(cycle.size()))++len;
        else len=1;
        if(r>=0)best[c]=std::max(best[c],len);
        prev=r;}
    std::uint64_t sum=0;for(auto n:best){if(n>std::numeric_limits<std::uint64_t>::max()-sum)throw std::overflow_error("distinct factor count");sum+=n;}
    return sum;
}

struct PianoDirectionPlan {std::size_t violations;std::vector<std::size_t> keys;};
inline PianoDirectionPlan fewest_key_direction_breaks(const std::vector<int>& notes,std::size_t keys=4,std::size_t state_cap=8000000){
    if(!keys)throw std::invalid_argument("positive key count required");
    if(notes.empty())return {0,{}};
    if(keys>state_cap/notes.size())throw std::length_error("piano state budget");
    std::vector<std::size_t> parent(notes.size()*keys),d(keys),nx(keys);using P=std::pair<std::size_t,std::size_t>;
    auto inf=std::numeric_limits<std::size_t>::max();std::vector<P> low(keys),high(keys);
    for(std::size_t i=1;i<notes.size();++i){P l{inf,0},h=l;
        for(std::size_t j=0;j<keys;++j){low[j]=l;l=std::min(l,P{d[j],j});auto t=keys-1-j;high[t]=h;h=std::min(h,P{d[t],t});}
        for(std::size_t j=0;j<keys;++j){auto ok=notes[i-1]<notes[i]?low[j]:notes[i-1]>notes[i]?high[j]:P{d[j],j};
            auto v=std::min(ok,P{l.first+1,l.second});nx[j]=v.first;parent[i*keys+j]=v.second;}d.swap(nx);}
    auto it=std::min_element(d.begin(),d.end());std::size_t j=std::size_t(it-d.begin());PianoDirectionPlan out{*it,std::vector<std::size_t>(notes.size())};
    for(auto i=notes.size();i>0;){--i;out.keys[i]=j;j=parent[i*keys+j];}return out;
}
} // namespace eez::daily
