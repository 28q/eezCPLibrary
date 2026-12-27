#pragma once // https://github.com/28q/eezCPLibrary/blob/main/daily/algorithm/FirstGenreShoppingReward.hpp
// https://28q.github.io/eezCPLibrary/daily/algorithm/FirstGenreShoppingReward.hpp.html
#include <algorithm>
#include <cstddef>
#include <cstdint>
#include <stdexcept>
#include <vector>

namespace eez::daily {
struct GenrePurchase{std::uint32_t price,value,genre;};
inline std::uint64_t first_genre_shopping_reward(std::vector<GenrePurchase> a,std::uint32_t budget,std::uint32_t bonus){
    if(budget>1000000||a.size()>1000000)throw std::length_error("budget or items");
    for(auto x:a)if(!x.price)throw std::invalid_argument("positive price");
    std::sort(a.begin(),a.end(),[](auto x,auto y){return x.genre<y.genre;});
    using S=std::int64_t;std::vector<S>d(budget+1),e(budget+1);
    for(std::size_t l=0;l<a.size();){std::size_t r=l;std::fill(e.begin(),e.end(),-1);
        while(r<a.size()&&a[r].genre==a[l].genre){auto [p,v,c]=a[r++];for(auto j=budget;j>=p;--j){
                auto first=d[j-p]+S(v)+bonus;e[j]=std::max(e[j],first);if(e[j-p]>=0)e[j]=std::max(e[j],e[j-p]+v);}}
        for(std::size_t j=0;j<e.size();++j)d[j]=std::max(d[j],e[j]);
        l=r;}
    return d.back();
}
} // namespace eez::daily
