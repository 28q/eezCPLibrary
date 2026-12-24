#pragma once  // eez CP Library: https://github.com/28q/eezCPLibrary/blob/main/daily/string/KeypadDisplayOperations.hpp
// https://28q.github.io/eezCPLibrary/daily/string/KeypadDisplayOperations.hpp.html
#include <algorithm>
#include <array>
#include <bit>
#include <cstddef>
#include <cstdint>
#include <limits>
#include <numeric>
#include <optional>
#include <span>
#include <stdexcept>
#include <string>
#include <string_view>
#include <vector>

namespace eez::daily {

struct CapsTyping {std::uint64_t cost=0;std::vector<bool> toggled;};
// Each byte: optionally toggle Caps Lock first, then press its letter with or without Shift.
inline std::optional<CapsTyping> caps_shift_typing(std::string_view s,std::uint64_t plain,std::uint64_t shift,std::uint64_t toggle){
    using U=std::uint64_t;using O=std::optional<U>;
    auto plus=[](O a,U b)->O{if(!a||b>std::numeric_limits<U>::max()-*a)return {};return *a+b;};
    std::array<O,2>d{0,std::nullopt};std::vector<std::array<unsigned,2>> parent(s.size());
    for(std::size_t i=0;i<s.size();++i){char c=s[i];bool upper=c>='A'&&c<='Z';if(!upper&&(c<'a'||c>'z'))return std::nullopt;
        std::array<O,2>nd{};
        for(unsigned v=0;v<2;v++)for(unsigned old=0;old<2;old++){
            auto cost=plus(plus(d[old],v==old?0:toggle),v==unsigned(upper)?plain:shift);
            if(cost&&(!nd[v]||*nd[v]>*cost)){nd[v]=cost;parent[i][v]=old;}
        }
        d=nd;
    }
    if(!d[0]&&!d[1])throw std::overflow_error("caps cost");
    unsigned v=!d[0]||(d[1]&&*d[1]<*d[0]);
    CapsTyping out{*d[v],std::vector<bool>(s.size())};
    for(auto i=s.size();i--;){auto old=parent[i][v];out.toggled[i]=v!=old;v=old;}return out;
}
struct TapBinding {unsigned char byte;std::size_t key,taps;};
struct TapLayout {std::size_t presses=0;std::vector<TapBinding> bindings;};
// Any distinct byte may occupy one slot on one of k symmetric keys. Slot d costs d taps.
inline std::optional<TapLayout> best_multitap_layout(std::string_view s,std::size_t k){
    if(!k&&!s.empty())return std::nullopt;
    std::array<std::size_t,256> count{};for(unsigned char c:s)++count[c];
    std::array<unsigned,256> idx;std::iota(idx.begin(),idx.end(),0u);
    std::sort(idx.begin(),idx.end(),[&](unsigned a,unsigned b){return count[a]!=count[b]?count[a]>count[b]:a<b;});
    TapLayout out;for(std::size_t i=0;i<256&&count[idx[i]];i++){auto depth=i/k+1;
        if(count[idx[i]]>(std::numeric_limits<std::size_t>::max()-out.presses)/depth)throw std::overflow_error("tap count");
        out.bindings.push_back({static_cast<unsigned char>(idx[i]),i%k,depth});out.presses+=count[idx[i]]*depth;
    }return out;
}
// Interpret raw 2..9 key presses under classic phone layouts, without pause marks.
// Every maximal identical-key run may be split into legal character groups.
inline std::optional<std::uint64_t> multitap_message_count(std::string_view keys,std::uint64_t mod){
    if(!mod)throw std::invalid_argument("zero modulus");
    std::array<std::uint64_t,5>d{};d[0]=1%mod;
    for(std::size_t i=0;i<keys.size();++i){auto c=keys[i];if(c<'2'||c>'9')return std::nullopt;
        unsigned cap=(c=='7'||c=='9')?4:3;std::uint64_t v=0;
        for(unsigned l=1;l<=cap && l<=i+1 && keys[i+1-l]==c;++l){auto b=d[(i+1-l)%5];v=(v>=mod-b)?v-(mod-b):v+b;}
        d[(i+1)%5]=v;
    }return d[keys.size()%5];
}
// Bit order: a,b,c,d,e,f,g = top, upper-right, lower-right, bottom, lower-left,
// upper-left, middle, at bits 0..6 respectively. Only OFF -> ON is allowed.
inline std::optional<std::string> brighten_seven_segments(std::span<const std::uint8_t> masks,std::size_t k,std::size_t cells=20'000'000){
    constexpr std::array<unsigned,10> digit{63,6,91,79,102,109,125,7,127,111};
    auto n=masks.size(),lim=std::numeric_limits<std::size_t>::max();for(auto v:masks)if(v>127)return std::nullopt;
    if(k/7>n || (k/7==n&&k%7))return std::nullopt;
    if(k==lim||n==lim||(n+1)>cells/(k+1))throw std::length_error("seven segment DP limit");
    std::vector<signed char> pick((n+1)*(k+1),-1);pick[n*(k+1)]=0;
    for(auto i=n;i--;)for(int d=0;d<=9;d++){
        const auto v=digit[std::size_t(d)];if(masks[i]&~v)continue;
        auto cost=unsigned(std::popcount(v^masks[i]));
        for(auto j=std::size_t(cost);j<=k;++j)if(pick[(i+1)*(k+1)+j-cost]>=0)pick[i*(k+1)+j]=static_cast<signed char>(d);
    }
    if(pick[k]<0)return std::nullopt;
    std::string out;
    const auto stride=k+1;for(std::size_t i=0;i<n;i++){auto d=unsigned(pick[i*stride+k]);out+=char('0'+d);k-=std::popcount(digit[d]^masks[i]);}return out;
}
} // namespace eez::daily
