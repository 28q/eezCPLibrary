#pragma once  // eez CP Library: https://github.com/28q/eezCPLibrary/blob/main/daily/string/WordAssemblyPuzzles.hpp
// https://28q.github.io/eezCPLibrary/daily/string/WordAssemblyPuzzles.hpp.html
#include <algorithm>
#include <array>
#include <cstddef>
#include <limits>
#include <map>
#include <optional>
#include <queue>
#include <set>
#include <span>
#include <stdexcept>
#include <string>
#include <string_view>
#include <tuple>
#include <utility>
#include <vector>

namespace eez::daily {

enum class WordSearchStatus {found,impossible,limit};
struct WordSquareResult {WordSearchStatus status;std::vector<std::size_t> rows;};
// Select an n-by-n symmetric word square from n-byte dictionary entries. Reuse is allowed.
inline WordSquareResult dictionary_word_square(std::size_t n,std::span<const std::string_view> words,std::size_t visits=100000){
    for(auto s:words)if(s.size()!=n)throw std::invalid_argument("wrong word square width");
    std::vector<std::size_t> rows;
    if(!n)return {WordSearchStatus::found,{}};
    if(words.empty())return {WordSearchStatus::impossible,{}};
    std::vector<std::size_t> next(n);std::size_t r=0;
    while(true){
        if(next[r]==words.size()){next[r]=0;if(!r)return {WordSearchStatus::impossible,{}};--r;rows.pop_back();continue;}
        if(!visits)return {WordSearchStatus::limit,{}};
        --visits;auto id=next[r]++;bool ok=true;
        for(std::size_t j=0;j<r;j++)if(words[id][j]!=words[rows[j]][r]){ok=false;break;}
        if(!ok)continue;
        rows.push_back(id);if(++r==n)return {WordSearchStatus::found,std::move(rows)};
    }
}
struct ZumaMove {std::size_t before;char byte;};
struct ZumaHandResult {WordSearchStatus status;std::vector<ZumaMove> moves;};
// A stable board has no run of >=3 equal bytes. Insert ONE available hand byte;
// delete all newly formed runs of length >=3 until the board is stable.
inline ZumaHandResult zuma_hand_clear(std::string_view board,std::string_view hand,std::size_t states=100000){
    auto settle=[](std::string s){for(;;){std::string t;for(std::size_t l=0;l<s.size();){auto r=l+1;while(r<s.size()&&s[r]==s[l])++r;
        if(r-l<3){t.append(s,l,r-l);} l=r;}if(t.size()==s.size())return s;s=std::move(t);}};
    if(settle(std::string(board))!=board)throw std::invalid_argument("initial board is not stable");
    if(board.empty())return {WordSearchStatus::found,{}};
    if(!states)return {WordSearchStatus::limit,{}};
    struct Node{std::string board,hand;std::size_t pred;ZumaMove move;};
    std::string h(hand);std::sort(h.begin(),h.end());
    std::vector<Node> nodes{{std::string(board),h,0,{0,0}}};std::set<std::pair<std::string,std::string>> seen{{std::string(board),h}};
    for(std::size_t id=0;id<nodes.size();++id){const auto s=nodes[id].board,stock=nodes[id].hand;
        for(std::size_t j=0;j<stock.size();j++){char c=stock[j];if(j&&c==stock[j-1])continue;
            auto rem=stock;rem.erase(j,1);
            for(std::size_t i=0;i<=s.size();++i){if(i&&s[i-1]==c)continue;
                auto t=s;t.insert(i,1,c);t=settle(std::move(t));
                if(t.empty()){std::vector<ZumaMove> moves{{i,c}};for(auto u=id;u;u=nodes[u].pred)moves.push_back(nodes[u].move);
                    std::reverse(moves.begin(),moves.end());return {WordSearchStatus::found,std::move(moves)};}
                if(seen.count({t,rem}))continue;
                if(nodes.size()>=states)return {WordSearchStatus::limit,{}};
                seen.emplace(t,rem);nodes.push_back({std::move(t),rem,id,{i,c}});
            }
        }
    }return {WordSearchStatus::impossible,{}};
}
// Add each next NONEMPTY word to either end; fuse exactly one equal boundary byte.
// Lowercase ASCII. Return minimum final length.
inline std::size_t boundary_fusion_length(std::span<const std::string_view> words){
    if(words.empty())return 0;
    auto inf=std::numeric_limits<std::size_t>::max();std::size_t total=0;
    for(auto s:words){if(s.empty()||s.find_first_not_of("abcdefghijklmnopqrstuvwxyz")!=s.npos)throw std::invalid_argument("expected lowercase word");
        if(s.size()>inf-total){throw std::length_error("combined length");} total+=s.size();}
    std::array<std::size_t,26*26>d;d.fill(inf);auto idx=[](char c){return int(c-'a');};
    d[26*idx(words[0].front())+idx(words[0].back())]=words[0].size();
    for(std::size_t i=1;i<words.size();++i){int a=idx(words[i].front()),b=idx(words[i].back());std::array<std::size_t,26*26> next;next.fill(inf);
        for(int l=0;l<26;l++)for(int r=0;r<26;r++)if(d[26*l+r]!=inf){auto size=d[26*l+r]+words[i].size();
            next[26*l+b]=std::min(next[26*l+b],size-(r==a));next[26*a+r]=std::min(next[26*a+r],size-(l==b));}
        d=next;
    }return *std::min_element(d.begin(),d.end());
}
enum class WordBagStatus {recovered,impossible,undetermined};
struct WordBagResult {WordBagStatus status;std::vector<std::size_t> count;};
// Exact recovery with UNIQUE-LITERAL elimination only. Unresolved nonempty residue
// is not classified as impossible. Empty dictionary words are not allowed.
inline WordBagResult recover_pivot_word_bag(std::string_view shuffled,std::span<const std::string_view> words){
    std::array<std::size_t,256> left{},owners{};for(unsigned char c:shuffled)++left[c];
    std::vector<std::array<std::size_t,256>> hist(words.size());std::vector<std::vector<unsigned>> letters(words.size());
    std::array<std::size_t,256> xor_ids{};std::vector<bool> live(words.size(),true);
    for(std::size_t i=0;i<words.size();++i){if(words[i].empty())throw std::invalid_argument("empty bag word");
        for(unsigned char c:words[i])if(hist[i][c]++==0){++owners[c];xor_ids[c]^=i;letters[i].push_back(c);}}
    std::vector<std::size_t> count(words.size());
    auto remove=[&](std::size_t id,std::size_t cnt){for(auto c:letters[id])if(cnt>left[c]/hist[id][c])return false;
        for(auto c:letters[id]){left[c]-=cnt*hist[id][c];--owners[c];xor_ids[c]^=id;}live[id]=false;count[id]=cnt;return true;};
    while(true){bool changed=false;
        for(unsigned c=0;c<256;c++){if(left[c]&&!owners[c])return {WordBagStatus::impossible,{}};
            if(owners[c]==1){auto id=xor_ids[c];auto h=hist[id][c];
                if(left[c]%h||!remove(id,left[c]/h))return {WordBagStatus::impossible,{}};
                changed=true;}}
        if(changed)continue;
        // A missing letter also forbids EVERY remaining word using it, even shared.
        for(std::size_t i=0;i<words.size();i++)if(live[i]){bool zero=false;for(auto c:letters[i])if(!left[c])zero=true;
            if(zero){remove(i,0);changed=true;}}
        if(!changed)break;
    }
    for(auto n:left)if(n)return {WordBagStatus::undetermined,{}};
    return {WordBagStatus::recovered,std::move(count)};
}
// In a subsequence of supplied word IDs, adjacent groups differ and adjacent
// words of equal length differ in EXACTLY one byte. Return a longest chain.
inline std::vector<std::size_t> grouped_one_letter_chain(std::span<const std::string_view> w,std::span<const int> group) {
    if(group.size()!=w.size())throw std::invalid_argument("group length");
    const auto n=w.size();std::vector<std::size_t>d(n,1),prev(n,n);auto last=n;
    for(std::size_t i=0;i<n;++i){for(std::size_t j=0;j<i;++j)if(group[j]!=group[i]&&w[j].size()==w[i].size()&&d[j]+1>d[i]){
        unsigned diff=0;for(std::size_t k=0;k<w[i].size()&&diff<=1;++k)diff+=w[j][k]!=w[i][k];
        if(diff==1){d[i]=d[j]+1;prev[i]=j;}}
        if(last==n||d[i]>d[last])last=i;
    }std::vector<std::size_t> out;while(last!=n){out.push_back(last);last=prev[last];}std::reverse(out.begin(),out.end());return out;
}
} // namespace eez::daily
