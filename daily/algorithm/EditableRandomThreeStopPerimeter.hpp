#pragma once  // eez CP Library: https://github.com/28q/eezCPLibrary/blob/main/daily/algorithm/EditableRandomThreeStopPerimeter.hpp
// https://28q.github.io/eezCPLibrary/daily/algorithm/EditableRandomThreeStopPerimeter.hpp.html
#include "detail/TransportTree.hpp"

namespace eez::daily {
class EditableRandomThreeStopPerimeter {
    using U=std::uint64_t;int n,root;std::vector<U> coeff;std::vector<std::uint32_t> w;U total=0;
    static U times(U x,U y){if(y&&x>std::numeric_limits<U>::max()/y)throw std::overflow_error("trip perimeter");return x*y;}
public:
    EditableRandomThreeStopPerimeter(std::span<const int> p,std::span<const std::uint32_t> lengths):n(transport_detail::size(p.size())),coeff(n),w(lengths.begin(),lengths.end()){
        using namespace transport_detail;Tree t(p);root=t.root;check(n>=3&&p.size()==w.size());std::vector<int> sub(n,1);
        for(auto i=t.order.rbegin();i!=t.order.rend();++i){int u=*i;if(p[u]>=0){coeff[u]=U(sub[u])*(n-sub[u]);total=add(total,times(coeff[u],w[u]));sub[p[u]]+=sub[u];}}}
    void set(int v,std::uint32_t length){transport_detail::check(0<=v&&v<n&&v!=root);
        U next=transport_detail::add(total-times(coeff[v],w[v]),times(coeff[v],length));total=next;w[v]=length;}
    U pair_sum()const{return total;}
    long double expectation()const{return 6.0L*total/(static_cast<long double>(n)*(n-1));}
};
} // namespace eez::daily
