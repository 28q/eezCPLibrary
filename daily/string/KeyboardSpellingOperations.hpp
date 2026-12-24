#pragma once  // eez CP Library: https://github.com/28q/eezCPLibrary/blob/main/daily/string/KeyboardSpellingOperations.hpp
// https://28q.github.io/eezCPLibrary/daily/string/KeyboardSpellingOperations.hpp.html
#include <algorithm>
#include <array>
#include <cstddef>
#include <limits>
#include <optional>
#include <span>
#include <stdexcept>
#include <string_view>
#include <vector>

namespace eez::daily {

inline std::optional<std::size_t> spelling_walk_turns(std::string_view tape,std::string_view q,
                                int first=0,std::size_t work=50'000'000){
    if(first < -1 || first>1)throw std::invalid_argument("first must be -1, 0, or +1");
    if(q.empty())return 0;
    auto n=tape.size(),m=q.size();if(!n)return std::nullopt;
    if(m>work/n)throw std::length_error("walk work limit");
    const auto inf=std::numeric_limits<std::size_t>::max();
    std::vector<std::array<std::size_t,2>> d(n,{inf,inf}),next=d;
    for(std::size_t i=0;i<n;++i)if(tape[i]==q[0])d[i]={0,0};
    for(std::size_t j=1;j<m;++j){
        std::fill(next.begin(),next.end(),std::array<std::size_t,2>{inf,inf});
        for(std::size_t i=0;i<n;++i)if(tape[i]==q[j])for(int v=0;v<2;++v){
            if((j==1 && first && first!=2*v-1)||(v && i==0)||(!v && i+1==n))continue;
            const auto& prev=d[v?i-1:i+1];
            next[i][v]=std::min(prev[v],prev[1-v]==inf?inf:prev[1-v]+1);
        }
        d.swap(next);
    }
    auto best=inf;for(const auto& v:d)best=std::min({best,v[0],v[1]});
    if(best==inf)return std::nullopt;
    return best;
}
// Dial starts at index 0; each step rotates one position or presses the current key.
inline std::optional<std::size_t> ring_dial_spelling(std::string_view ring,std::string_view q,
                                                  std::size_t work=50'000'000){
    if(q.empty())return 0;
    const auto n=ring.size();if(!n)return std::nullopt;
    if(q.size()>work/n)throw std::length_error("dial work limit");
    const auto inf=std::numeric_limits<std::size_t>::max();
    std::vector<std::size_t>d(n,inf);d[0]=0;
    for(char c:q){
        auto relax=[&](std::size_t i,std::size_t j){if(d[i]!=inf)d[j]=std::min(d[j],d[i]+1);};
        for(int sweep=0;sweep<2;sweep++)for(std::size_t i=0;i<n;++i)relax(i,i+1==n?0:i+1);
        for(int sweep=0;sweep<2;sweep++)for(auto i=n;i--;)relax(i,i?i-1:n-1);
        for(std::size_t i=0;i<n;++i)if(ring[i]==c&&d[i]!=inf){
            if(d[i]==inf-1)throw std::overflow_error("dial steps");
            ++d[i];
        }else d[i]=inf;
    }
    auto x=*std::min_element(d.begin(),d.end());if(x==inf)return std::nullopt;return x;
}
struct SpellingPass {bool backwards;std::size_t end;};
// Each fresh pass scans all of P in a freely chosen direction, emitting a subsequence.
inline std::optional<std::vector<SpellingPass>> bidirectional_spelling_passes(std::string_view p,std::string_view q){
    std::array<std::vector<std::size_t>,256> at;
    for(std::size_t i=0;i<p.size();++i)at[static_cast<unsigned char>(p[i])].push_back(i);
    std::vector<SpellingPass> out;
    for(std::size_t start=0;start<q.size();){
        std::size_t f=start,b=start,left=0,right=p.size();
        while(f<q.size()){const auto& v=at[static_cast<unsigned char>(q[f])];
            auto it=std::lower_bound(v.begin(),v.end(),left);if(it==v.end())break;left=*it+1;++f;}
        while(b<q.size()){const auto& v=at[static_cast<unsigned char>(q[b])];
            auto it=std::lower_bound(v.begin(),v.end(),right);if(it==v.begin())break;right=*--it;++b;}
        if(f==start&&b==start)return std::nullopt;
        start=std::max(f,b);out.push_back({b>f,start});
    }
    return out;
}
// Cover a target by unlimited copies of named literal stickers; letters on a
// sticker can be cut apart and reordered, unused letters may be discarded.
inline std::optional<std::vector<std::size_t>> sticker_spelling(std::span<const std::string_view> stickers,
        std::string_view q,std::size_t max_letters=18,std::size_t work=150'000'000){
    const auto m=q.size();if(!m)return std::vector<std::size_t>{};
    if(stickers.empty())return std::nullopt;
    if(m>max_letters||m>=std::numeric_limits<std::size_t>::digits)throw std::length_error("sticker mask limit");
    const std::size_t states=std::size_t(1)<<m;
    if(states>work/m/stickers.size())throw std::length_error("sticker work limit");
    std::vector<std::array<std::size_t,256>> cnt(stickers.size());
    for(std::size_t i=0;i<stickers.size();++i)for(unsigned char c:stickers[i])++cnt[i][c];
    std::array<int,256> compressed{};compressed.fill(-1);int a=0;
    std::vector<unsigned> key;for(unsigned char c:q){if(compressed[c]<0)compressed[c]=a++;key.push_back(unsigned(compressed[c]));}
    std::vector<std::size_t> d(states,m+1),prev(states),who(states);d[0]=0;
    for(std::size_t mask=0;mask+1<states;++mask)if(d[mask]<=m) {
        std::size_t first=0;while(mask&(std::size_t(1)<<first))++first;
        for(std::size_t id=0;id<stickers.size();++id){
            if(!cnt[id][static_cast<unsigned char>(q[first])])continue;
            std::array<std::size_t,256> used{};
            auto t=mask;for(std::size_t j=first;j<m;++j)if(!(t&(std::size_t(1)<<j))){
                auto c=static_cast<unsigned char>(q[j]);if(used[key[j]]<cnt[id][c]){++used[key[j]];t|=std::size_t(1)<<j;}
            }
            if(d[t]>d[mask]+1){d[t]=d[mask]+1;prev[t]=mask;who[t]=id;}
        }
    }
    if(d.back()>m)return std::nullopt;
    std::vector<std::size_t> out;for(auto t=states-1;t;t=prev[t])out.push_back(who[t]);
    std::reverse(out.begin(),out.end());return out;
}
// Two initially unplaced fingers on the row-major A..Z keyboard of the stated width.
inline std::optional<std::size_t> two_finger_spelling(std::string_view q,unsigned width=6){
    if(!width||width>26||q.find_first_not_of("ABCDEFGHIJKLMNOPQRSTUVWXYZ")!=q.npos)return std::nullopt;
    if(q.empty())return 0;
    auto dist=[&](unsigned a,unsigned b)->unsigned{if(a==26)return 0;return std::max(a/width,b/width)-std::min(a/width,b/width)+std::max(a%width,b%width)-std::min(a%width,b%width);};
    const auto inf=std::numeric_limits<std::size_t>::max();
    std::array<std::size_t,27> d{};d.fill(inf);d[26]=0;unsigned last=q[0]-'A';
    for(std::size_t j=1;j<q.size();++j){unsigned next=q[j]-'A';std::array<std::size_t,27> nd;nd.fill(inf);
        auto upd=[&](std::size_t &v,std::size_t x,unsigned dx){if(x<inf-dx)v=std::min(v,x+dx);};
        for(unsigned idle=0;idle<=26;++idle)if(d[idle]!=inf){upd(nd[idle],d[idle],dist(last,next));upd(nd[last],d[idle],dist(idle,next));}
        d=nd;last=next;
    }
    auto best=*std::min_element(d.begin(),d.end());if(best==inf)throw std::overflow_error("keyboard distance");
    return best;
}
} // namespace eez::daily
