#pragma once // eez CP Library: https://github.com/28q/eezCPLibrary/blob/main/daily/string/WordSupplyAndMatching.hpp
// https://28q.github.io/eezCPLibrary/daily/string/WordSupplyAndMatching.hpp.html
#include "Manacher.hpp"
#include <algorithm>
#include <array>
#include <bit>
#include <cstddef>
#include <cstdint>
#include <functional>
#include <limits>
#include <map>
#include <numeric>
#include <optional>
#include <queue>
#include <set>
#include <stdexcept>
#include <string>
#include <string_view>
#include <utility>
#include <vector>

namespace eez::daily {
struct SuffixTape { std::string tape; std::vector<std::size_t> offsets; };
// A word is read from its start offset until the next delimiter.
inline SuffixTape minimum_suffix_word_tape(const std::vector<std::string>& words,char delim='#') {
    for(const auto& w:words)if(w.find(delim)!=w.npos)throw std::invalid_argument("delimiter in word");
    std::vector<std::size_t> order(words.size());std::iota(order.begin(),order.end(),std::size_t(0));
    std::sort(order.begin(),order.end(),[&](auto i,auto j){auto& a=words[i];auto& b=words[j];
        return std::lexicographical_compare(b.rbegin(),b.rend(),a.rbegin(),a.rend());});
    SuffixTape out;out.offsets.resize(words.size());std::optional<std::size_t> prev;
    for(auto i:order){
        if(prev&&words[*prev].ends_with(words[i]))out.offsets[i]=out.offsets[*prev]+(words[*prev].size()-words[i].size());
        else{out.offsets[i]=out.tape.size();out.tape+=words[i];out.tape+=delim;}
        prev=i;
    }
    return out;
}

inline std::vector<std::pair<std::size_t,std::size_t>>
palindromic_ordered_join_pairs(const std::vector<std::string>& words) {
    std::map<std::string,std::vector<std::size_t>> indices;
    for(std::size_t i=0;i<words.size();++i)indices[words[i]].push_back(i);
    std::vector<std::pair<std::size_t,std::size_t>> out;
    for(std::size_t i=0;i<words.size();++i){
        const auto& w=words[i];Manacher pal(w);std::string rev(w.rbegin(),w.rend());
        for(std::size_t p=0;p<=w.size();++p){
            if(pal.is_palindrome(0,p))if(auto it=indices.find(rev.substr(0,w.size()-p));it!=indices.end())
                for(auto j:it->second)if(i!=j)out.emplace_back(j,i);
            if(p<w.size()&&pal.is_palindrome(p,w.size()))if(auto it=indices.find(rev.substr(w.size()-p));it!=indices.end())
                for(auto j:it->second)if(i!=j)out.emplace_back(i,j);
        }
    }
    return out;
}

class DictionaryRootShortener {
    struct Node {std::map<unsigned char,std::size_t> child;bool stop=false;};
    std::vector<Node> trie_{1};
public:
    explicit DictionaryRootShortener(const std::vector<std::string>& roots) {
        for(const auto& w:roots){if(w.empty())throw std::invalid_argument("empty dictionary root");std::size_t v=0;
            for(unsigned char c:w){auto [it,new_edge]=trie_[v].child.try_emplace(c,trie_.size());
                v=it->second;if(new_edge)trie_.emplace_back();}
            trie_[v].stop=true;}
    }
    std::string shorten(std::string_view w)const{
        std::size_t v=0;for(std::size_t i=0;i<w.size();++i){auto t=trie_[v].child.find(static_cast<unsigned char>(w[i]));
            if(t==trie_[v].child.end())break;
            v=t->second;if(trie_[v].stop)return std::string(w.substr(0,i+1));}return std::string(w);
    }
};

inline std::optional<std::string> longest_prefix_buildable_word(const std::vector<std::string>& words) {
    std::vector<std::string> order(words);
    std::sort(order.begin(),order.end(),[](const auto&a,const auto&b){return a.size()!=b.size()?a.size()<b.size():a<b;});
    std::set<std::string> good{""};std::optional<std::string> ans;
    for(const auto& w:order)if(!w.empty()&&good.contains(w.substr(0,w.size()-1))){
        good.insert(w);if(!ans||w.size()>ans->size())ans=w;}
    return ans;
}

inline std::string lexicographic_run_limited_supply(std::string_view s,std::size_t limit) {
    if(!limit)return {};
    std::array<std::size_t,256> count{};for(unsigned char c:s)++count[c];
    std::string out;int hi=255,sep=254;
    while(hi>=0){
        if(!count[hi]){--hi;continue;}
        auto take=std::min(limit,count[hi]);out.append(take,char(static_cast<unsigned char>(hi)));count[hi]-=take;
        if(count[hi]){sep=std::min(hi-1,sep);while(sep>=0&&!count[sep])--sep;
            if(sep<0)break;
            out+=char(static_cast<unsigned char>(sep));--count[sep];}
    }
    return out;
}

// Change as few positions as possible so adjacent lowercase ranks differ by >=2.
struct SpacedLetterReplacement {std::size_t edits;std::string word;};
inline SpacedLetterReplacement separate_almost_equal_neighbors(std::string_view s) {
    for(char c:s)if(c<'a'||c>'z')throw std::invalid_argument("lowercase word required");
    auto close=[](int a,int b){return -1<=a-b&&a-b<=1;};
    SpacedLetterReplacement out{0,std::string(s)};
    for(std::size_t i=1;i<s.size();++i)if(close(out.word[i-1],out.word[i])){
        for(char c='a';c<='z';++c)if(!close(out.word[i-1],c)&&(i+1==s.size()||!close(s[i+1],c))){out.word[i]=c;break;}
        ++out.edits;
    }
    return out;
}

struct FlexibleMatch { std::uint64_t intervals;std::string chosen; };
// For each chosen SOURCE byte, all its positions can match arbitrary target bytes.
inline FlexibleMatch maximize_flexible_match_intervals(std::string_view a,std::string_view b,
                                                        std::size_t k,unsigned symbol_cap=20) {
    if(a.size()!=b.size())throw std::invalid_argument("unequal lengths");
    if(a.size()>std::numeric_limits<std::uint32_t>::max())throw std::length_error("interval count cap");
    std::array<int,256> id;id.fill(-1);std::string letters;
    for(std::size_t i=0;i<a.size();++i)if(a[i]!=b[i]){auto c=static_cast<unsigned char>(a[i]);if(id[c]<0){id[c]=int(letters.size());letters+=a[i];}}
    std::uint64_t n=a.size();if(k>=letters.size())return {n*(n+1)/2,letters};
    if(letters.size()>symbol_cap||letters.size()>=32)throw std::length_error("symbol-set budget exceeded");
    std::uint32_t best_mask=0;FlexibleMatch best{0,{}};
    for(std::uint32_t m=0;m<(std::uint32_t(1)<<letters.size());++m)if(std::size_t(std::popcount(m))==k){
        std::uint64_t len=0,score=0;for(std::size_t i=0;i<a.size();++i){
            if(a[i]==b[i]||(m>>(id[static_cast<unsigned char>(a[i])])&1u)){++len;score+=len;}else len=0;}
        if(score>best.intervals){best.intervals=score;best_mask=m;}
    }
    for(std::size_t i=0;i<letters.size();++i)if(best_mask>>i&1u)best.chosen+=letters[i];
    return best;
}

// Each component exactly once, one or more underscores between consecutive words.
inline std::optional<std::string> unlisted_joined_username(std::vector<std::string> parts,
        const std::set<std::string>& forbidden,std::size_t lower=3,std::size_t upper=16) {
    if(lower>upper)throw std::invalid_argument("invalid length range");
    if(parts.size()>9||upper>32)throw std::length_error("username search cap");
    if(parts.empty())return {};
    std::size_t total=parts.size()-1;
    for(auto& w:parts){if(w.empty()||!std::all_of(w.begin(),w.end(),[](char c){return 'a'<=c&&c<='z';}))throw std::invalid_argument("nonempty lowercase components required");
        if(w.size()>upper||total>upper-w.size())return {};
        total+=w.size();}
    std::sort(parts.begin(),parts.end());
    do{
        std::string current=parts[0];std::optional<std::string> ans;
        auto go=[&](auto&& self,std::size_t i,std::size_t spare)->bool{
            if(i==parts.size()){if(current.size()>=lower&&!forbidden.contains(current)){ans=current;return true;}return false;}
            auto old=current.size();
            for(std::size_t extra=0;extra<=spare;++extra){
                current.append(1+extra,'_');current+=parts[i];if(self(self,i+1,spare-extra))return true;current.resize(old);}
            return false;};
        if(go(go,1,upper-total))return ans;
    }while(std::next_permutation(parts.begin(),parts.end()));
    return {};
}

inline std::uint64_t max_product_two_odd_palindromes(std::string_view s) {
    if(s.size()>std::numeric_limits<std::uint32_t>::max())throw std::length_error("product cap");
    if(s.size()<2)return 0;
    Manacher m(s);std::vector<std::uint64_t> pre(s.size(),1),suf=pre;
    for(std::size_t i=0;i<s.size();++i){auto h=m.odd()[i]-1;auto len=2*std::uint64_t(h)+1;
        pre[i+h]=std::max(pre[i+h],len);suf[i-h]=std::max(suf[i-h],len);}
    for(auto i=s.size()-1;i>0;--i)if(pre[i]>2)pre[i-1]=std::max(pre[i-1],pre[i]-2);
    for(std::size_t i=0;i+1<s.size();++i)if(suf[i]>2)suf[i+1]=std::max(suf[i+1],suf[i]-2);
    for(std::size_t i=1;i<s.size();++i)pre[i]=std::max(pre[i-1],pre[i]);
    for(auto i=s.size()-1;i>0;--i)suf[i-1]=std::max(suf[i-1],suf[i]);
    std::uint64_t best=0;for(std::size_t i=1;i<s.size();++i)best=std::max(best,pre[i-1]*suf[i]);return best;
}

class TimedBlockedWordComparison {
    using Tick=std::uint64_t;using Event=std::pair<Tick,std::size_t>;
    std::array<std::string,2> w_;std::vector<Tick> until_;
    std::priority_queue<Event,std::vector<Event>,std::greater<Event>> ends_;
    Tick now_=0;std::size_t bad_=0;
    std::size_t diff(std::size_t p)const{return until_[p]==0&&w_[0][p]!=w_[1][p];}
    void advance(Tick t){
        if(t<now_)throw std::invalid_argument("time moved backwards");
        now_=t;while(!ends_.empty()&&ends_.top().first<=t){auto [end,p]=ends_.top();ends_.pop();
            if(until_[p]==end){until_[p]=0;bad_+=diff(p);}}
    }
public:
    TimedBlockedWordComparison(std::string a,std::string b):w_{std::move(a),std::move(b)},until_(w_[0].size()){
        if(w_[0].size()!=w_[1].size())throw std::invalid_argument("unequal lengths");
        for(std::size_t i=0;i<until_.size();++i)bad_+=diff(i);
    }
    void block(Tick t,std::size_t p,Tick duration) {
        if(p>=until_.size())throw std::out_of_range("position");
        if(duration>std::numeric_limits<Tick>::max()-t)throw std::overflow_error("block deadline");
        advance(t);if(!duration)return;
        auto end=t+duration;if(until_[p]>=end)return;
        ends_.emplace(end,p);bad_-=diff(p);until_[p]=end;
    }
    void exchange(Tick t,unsigned row1,std::size_t p,unsigned row2,std::size_t q){
        if(row1>1||row2>1||p>=until_.size()||q>=until_.size())throw std::out_of_range("cell");
        advance(t);bad_-=diff(p);if(p!=q)bad_-=diff(q);std::swap(w_[row1][p],w_[row2][q]);
        bad_+=diff(p);if(p!=q)bad_+=diff(q);
    }
    bool equal(Tick t){advance(t);return bad_==0;}
};
} // namespace eez::daily
