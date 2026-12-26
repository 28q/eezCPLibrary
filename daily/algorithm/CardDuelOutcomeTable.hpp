#pragma once // https://github.com/28q/eezCPLibrary/blob/main/daily/algorithm/CardDuelOutcomeTable.hpp
// https://28q.github.io/eezCPLibrary/daily/algorithm/CardDuelOutcomeTable.hpp.html
#include <algorithm>
#include <array>
#include <cstddef>
#include <cstdint>
#include <limits>
#include <map>
#include <numeric>
#include <optional>
#include <set>
#include <span>
#include <stdexcept>
#include <utility>
#include <vector>

namespace eez::daily {
class CardDuelOutcomeTable{
    using V=std::uint32_t;using U=std::uint64_t;V mod_;std::vector<std::vector<V>> choose_,d_;std::vector<V> fact_;
    void check(V n)const{if(n>=fact_.size())throw std::out_of_range("table size");}
public:
    CardDuelOutcomeTable(V max_n,V mod=1000000007):mod_(mod){if(!mod||max_n>5000)throw std::invalid_argument("positive modulus and bound <=5000");
        choose_.resize(max_n+1);d_.resize(max_n+1);fact_.resize(max_n+1);choose_[0]={1%mod};d_[0]={1%mod};fact_[0]=1%mod;
        for(V n=1;n<=max_n;++n){fact_[n]=V(U(fact_[n-1])*n%mod);choose_[n].assign(n+1,1%mod);d_[n].assign(n+1,0);
            for(V k=1;k<n;++k){choose_[n][k]=V((U(choose_[n-1][k-1])+choose_[n-1][k])%mod);
                U x=U(k)*d_[n-1][k]+U(n-k)*d_[n-1][k-1];if(n>1)x+=U(n-1)*d_[n-2][k-1];d_[n][k]=V(x%mod);}}}
    V count(V n,V a,V b)const{check(n);if(U(a)+b>n)return 0;auto m=a+b;return V(U(fact_[n])*choose_[n][m]%mod_*d_[m][a]%mod_);}
    std::optional<std::pair<std::vector<V>,std::vector<V>>> example(V n,V a,V b)const{check(n);if(U(a)+b>n||((a==0)!=(b==0)))return std::nullopt;auto m=a+b;
        std::vector<V> p(n),q(n);for(V i=0;i<n;++i){p[i]=i+1;q[i]=i<m?(i+a)%m+1:i+1;}return std::pair{std::move(p),std::move(q)};}
};
} // namespace eez::daily
