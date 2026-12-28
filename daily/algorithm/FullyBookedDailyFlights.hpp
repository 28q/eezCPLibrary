#pragma once  // eez CP Library: https://github.com/28q/eezCPLibrary/blob/main/daily/algorithm/FullyBookedDailyFlights.hpp
// https://28q.github.io/eezCPLibrary/daily/algorithm/FullyBookedDailyFlights.hpp.html
#include "detail/TransportTree.hpp"
#include <optional>

namespace eez::daily {
struct FullyBookedDailyFlights {
    struct Flight{int day,from,to;std::uint32_t seats;};struct Shortage{int day,airport;std::uint64_t missing;};
    static std::optional<Shortage> shortage(const std::vector<std::vector<std::uint32_t>>& customers,const std::vector<Flight>& flights){
        using transport_detail::check;using U=std::uint64_t;int d=transport_detail::size(customers.size());int n=d?transport_detail::size(customers[0].size()):0;
        for(auto& row:customers)check(row.size()==std::size_t(n));
        std::vector<std::vector<Flight>> days(d);for(auto f:flights){check(f.day>=0&&f.day<d&&f.from>=0&&f.from<n&&f.to>=0&&f.to<n&&f.from!=f.to);days[f.day].push_back(f);}
        std::vector<U> stock(n),out(n),in(n);
        for(int a=0;a<d;++a){std::fill(out.begin(),out.end(),0);std::fill(in.begin(),in.end(),0);
            for(auto f:days[a]){out[f.from]=transport_detail::add(out[f.from],f.seats);in[f.to]=transport_detail::add(in[f.to],f.seats);}
            for(int v=0;v<n;++v){stock[v]=transport_detail::add(stock[v],customers[a][v]);if(stock[v]<out[v])return Shortage{a,v,out[v]-stock[v]};
                stock[v]=transport_detail::add(stock[v]-out[v],in[v]);}}
        return std::nullopt;
    }
};
} // namespace eez::daily
