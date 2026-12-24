#pragma once  // eez CP Library: https://github.com/28q/eezCPLibrary/blob/main/daily/string/DictionarySpellingOperations.hpp
// https://28q.github.io/eezCPLibrary/daily/string/DictionarySpellingOperations.hpp.html
#include <algorithm>
#include <array>
#include <cstddef>
#include <cstdint>
#include <limits>
#include <map>
#include <optional>
#include <span>
#include <stdexcept>
#include <string>
#include <string_view>
#include <utility>
#include <vector>
#include "AhoCorasick.hpp"

namespace eez::daily {

struct WordPiece {std::size_t word,begin,end;};
// Exact dictionary OCCURRENCES; overlaps permitted; spell every position of q.
inline std::optional<std::vector<WordPiece>> overlap_word_cover(std::span<const std::string_view> words,std::string_view q){
    for(auto s:words)if(s.empty())throw std::invalid_argument("empty cover word");
    AhoCorasick<> ac(words);std::vector<WordPiece> far(q.size());
    ac.for_each_match(q,[&](std::size_t id,std::size_t l,std::size_t r){if(r>far[l].end)far[l]={id,l,r};});
    std::vector<WordPiece> out;
    for(std::size_t current=0,next=0;current<q.size();){WordPiece best{0,0,current};
        while(next<=current){if(far[next].end>best.end)best=far[next];++next;}
        if(best.end==current)return std::nullopt;
        out.push_back(best);current=best.end;
    }return out;
}
// Pieces may be any nonempty PREFIX of a dictionary word, with no overlap.
inline std::optional<std::vector<WordPiece>> dictionary_prefix_pieces(std::span<const std::string_view> words,std::string_view q){
    AhoCorasick<> ac(words);std::vector<std::size_t> owner(ac.states()),depth(ac.states()),last(q.size());
    for(std::size_t id=0;id<words.size();id++){int v=0;for(char c:words[id]){
        v=ac.advance(v,c);owner[v]=id;depth[v]=depth[ac.parent(v)]+1;}}
    int v=0;for(std::size_t i=0;i<q.size();i++){v=ac.advance(v,q[i]);last[i]=std::size_t(v);}
    std::vector<WordPiece> out;for(auto r=q.size();r;){auto u=last[r-1],d=depth[u];if(!d)return std::nullopt;
        out.push_back({owner[u],r-d,r});r-=d;}
    std::reverse(out.begin(),out.end());return out;
}
// Choose strictly increasing column indices; for each chosen column select any row.
inline std::uint64_t column_word_spell_count(std::span<const std::string_view> words,std::string_view q,std::uint64_t mod){
    if(!mod)throw std::invalid_argument("zero modulus");
    const auto n=words.empty()?0:words[0].size(),m=q.size();
    for(auto s:words)if(s.size()!=n)throw std::invalid_argument("ragged dictionary");
    if(m>n)return 0;
    auto add=[&](std::uint64_t a,std::uint64_t b){return a>=mod-b?a-(mod-b):a+b;};
    auto times=[&](std::uint64_t a,std::size_t b){std::uint64_t x=0;while(b){if(b&1)x=add(x,a);a=add(a,a);b>>=1;}return x;};
    std::vector<std::uint64_t>d(m+1);d[0]=1%mod;
    for(std::size_t col=0;col<n;++col){std::array<std::size_t,256> cnt{};for(auto w:words)++cnt[static_cast<unsigned char>(w[col])];
        for(auto j=std::min(m,col+1);j;j--){auto count=cnt[static_cast<unsigned char>(q[j-1])];d[j]=add(d[j],times(d[j-1],count));}}
    return d[m];
}
// Delete same column indices from every row so the resulting rows, in GIVEN order,
// form a lexicographically nondecreasing list. Return a minimum list of deleted columns.
inline std::vector<std::size_t> lexicographic_column_erases(std::span<const std::string_view> words){
    if(words.empty())return {};
    const auto n=words.front().size();for(auto s:words)if(s.size()!=n)throw std::invalid_argument("ragged dictionary");
    std::vector<bool> strict(words.size()-1);std::vector<std::size_t> out;
    for(std::size_t j=0;j<n;++j){bool bad=false;for(std::size_t i=0;i+1<words.size();++i){
            if(!strict[i] && static_cast<unsigned char>(words[i][j])>static_cast<unsigned char>(words[i+1][j]))bad=true;
        }
        if(bad){out.push_back(j);continue;}
        for(std::size_t i=0;i+1<words.size();++i)if(words[i][j]!=words[i+1][j])strict[i]=true;
    }return out;
}
// Start anywhere in the supplied dictionary and insert one byte per step.
inline std::vector<std::size_t> dictionary_insertion_chain(std::span<const std::string_view> words){
    std::vector<std::size_t> ids(words.size());for(std::size_t i=0;i<ids.size();++i)ids[i]=i;
    std::stable_sort(ids.begin(),ids.end(),[&](auto a,auto b){return words[a].size()<words[b].size();});
    struct Link {std::size_t length=1;std::optional<std::size_t> parent;};
    std::map<std::string_view,std::size_t> best;std::vector<Link> dp(ids.size());
    std::optional<std::size_t> last;
    for(auto i:ids){const auto s=words[i];std::string cut;
        for(std::size_t j=0;j<s.size();j++){cut.assign(s.substr(0,j));cut.append(s.substr(j+1));auto it=best.find(cut);
            if(it!=best.end()&&dp[it->second].length+1>dp[i].length){dp[i]={dp[it->second].length+1,it->second};}}
        if(!best.count(s))best[s]=i;
        if(!last||dp[i].length>dp[*last].length)last=i;
    }
    std::vector<std::size_t> out;while(last){out.push_back(*last);last=dp[*last].parent;}
    std::reverse(out.begin(),out.end());return out;
}
} // namespace eez::daily
