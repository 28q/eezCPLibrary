#define PROBLEM "https://judge.yosupo.jp/problem/matrix_product_mod_2"
#include "../../daily/linear-algebra/PackedBitMatrixProduct.hpp"
#include <iostream>
#include <string>
int main(){
    std::ios::sync_with_stdio(false);
    std::cin.tie(nullptr);
    std::size_t n,m,k;
    if(!(std::cin>>n>>m>>k))return 0;
    eez::daily::PackedBitMatrix a(n,m),b(m,k);
    const auto read=[](auto& x){
        for(std::size_t i=0;i<x.rows();++i){
            std::string row;std::cin>>row;
            for(std::size_t j=0;j<x.cols();++j)if(row[j]=='1')x.set(i,j);
        }
    };
    read(a);read(b);
    const auto c=a.multiply(b);
    std::string row(k,'0');
    for(std::size_t i=0;i<n;++i){
        for(std::size_t j=0;j<k;++j)row[j]=c.get(i,j)?'1':'0';
        std::cout<<row<<'\n';
    }
}
