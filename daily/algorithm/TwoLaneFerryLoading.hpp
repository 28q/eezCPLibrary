#pragma once  // eez CP Library: https://github.com/28q/eezCPLibrary/blob/main/daily/algorithm/TwoLaneFerryLoading.hpp
// https://28q.github.io/eezCPLibrary/daily/algorithm/TwoLaneFerryLoading.hpp.html
#include "detail/TransportTree.hpp"
#include <string>
namespace eez::daily {
// Maximize the loaded prefix; every car goes on exactly one of the independent decks.
inline std::string two_lane_ferry_loading(std::span<const int> cars,int left,int right){
    using namespace transport_detail;check(left>=0 && right>=0);size(cars.size());
    for(int x:cars)check(x>0);
    std::vector<std::string> row(1,std::string(std::size_t(left)+1,'?'));row[0][0]='*';
    std::int64_t pref=0;
    for(int w:cars){
        const auto& prev=row.back();std::string next(prev.size(),'?');bool any=false;
        for(std::size_t l=0;l<prev.size();++l)if(prev[l]!='?'){
            if(w<=left-int(l)){next[l+std::size_t(w)]='L';any=true;}
            if(pref-std::int64_t(l)+w<=right){next[l]='R';any=true;}
        }
        if(!any)break;
        pref+=w;row.push_back(std::move(next));
    }
    const auto count=row.size()-1;std::string ans(count,'?');
    auto l=row.back().find_first_not_of('?');
    for(auto k=count;k>0;--k){ans[k-1]=row[k][l];if(ans[k-1]=='L')l-=cars[k-1];}
    return ans;
}
}
