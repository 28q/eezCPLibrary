#define PROBLEM "https://judge.yosupo.jp/problem/system_of_linear_equations"
#include "../../daily/convolution/ntt998.hpp"
#include "../../daily/linear-algebra/LinearConsistencyPlan.hpp"
#include <cstddef>
#include <cstdint>
#include <iostream>
#include <utility>
#include <vector>

int main() {
    std::ios::sync_with_stdio(false);
    std::cin.tie(nullptr);
    std::size_t n,m;
    if(!(std::cin>>n>>m)) return 0;
    using F=eez::daily::ntt998::mint;
    std::vector<std::vector<F>> a(n,std::vector<F>(m));
    std::vector<F> b(n);
    for(auto& row:a) for(auto& x:row) { std::uint32_t v;std::cin>>v;x=F(v); }
    for(auto& x:b) { std::uint32_t v;std::cin>>v;x=F(v); }
    const eez::daily::LinearConsistencyPlan<F> plan(m,std::move(a));
    const auto s=plan.solve(b);
    if(!s.consistent) { std::cout<<-1<<'\n';return 0; }
    const auto print=[](const std::vector<F>& row) {
        for(std::size_t i=0;i<row.size();++i) std::cout<<row[i].val()<<(i+1==row.size()?'\n':' ');
    };
    std::cout<<m-plan.rank()<<'\n';
    print(s.particular);
    for(const auto& v:plan.right_kernel()) print(v);
}
