#include "../daily/dp/RookPolynomial.hpp"
#include "../daily/math/ModInt.hpp"
#include <cassert>
#include <random>

using namespace eez::daily;
using F=ModInt<998244353>;

template<class T>
static std::vector<T> brute(const std::vector<T>& a,unsigned n,unsigned m) {
    std::vector<T> count(std::min(n,m)+1);
    std::vector<bool> used(m);
    const auto go=[&](const auto& self,unsigned row,unsigned k,T weight)->void {
        if (row==n) { count[k]+=weight;return; }
        self(self,row+1,k,weight);
        for (unsigned col=0;col<m;++col) if (!used[col]&&a[row*m+col]!=T{}) {
            used[col]=true;
            self(self,row+1,k+1,weight*a[row*m+col]);
            used[col]=false;
        }
    };
    go(go,0,0,T{1});
    return count;
}

static F binom(std::size_t n,unsigned k) {
    F x{1};
    for (unsigned j=0;j<k;++j) x=x*F(n-j)/F(j+1);
    return x;
}

int main() {
    std::mt19937 rng(486569);
    for (unsigned trial=0;trial<2000;++trial) {
        const unsigned n=rng()%8,m=rng()%8;
        std::vector<F> board(n*m);
        for (auto& w:board) w=F(int(rng()%11)-5);
        const auto expected=brute(board,n,m);
        assert(rook_polynomial<F>(board,n,m)==expected);
        std::vector<F> transposed(n*m);
        for (unsigned r=0;r<n;++r)
            for (unsigned c=0;c<m;++c) transposed[c*n+r]=board[r*m+c];
        assert(rook_polynomial<F>(transposed,m,n)==expected);
    }
    for (unsigned trial=0;trial<1600;++trial) {
        std::vector<std::size_t> lengths(rng()%9);
        std::size_t m=0;
        for (auto& w:lengths) { w=rng()%9;m=std::max(m,w); }
        std::vector<F> board(lengths.size()*m);
        for (std::size_t i=0;i<lengths.size();++i)
            for (auto j=std::size_t{0};j<lengths[i];++j) board[i*m+j]=1;
        assert(ferrers_rook_polynomial<F>(lengths)==brute(board,lengths.size(),m));
    }
    const auto extended=ferrers_rook_polynomial<F>(std::vector<std::size_t>(100000,7));
    F fact=1;
    for (unsigned k=0;k<=7;++k) {
        if (k) fact*=F(k);
        assert(extended[k]==binom(100000,k)*binom(7,k)*fact);
    }
    const auto max=std::numeric_limits<std::size_t>::max();
    const auto huge=ferrers_rook_polynomial<F>({max,max});
    assert(huge[0]==F(1)&&huge[1]==F(max)+F(max)&&huge[2]==F(max)*F(max-1));
    assert((rook_polynomial<ModInt<8>>(std::vector<ModInt<8>>(9,1),3,3)==
            std::vector<ModInt<8>>{1,1,2,6}));
    assert((rook_polynomial<int>({},0,200)==std::vector<int>{1}));
    try { (void)rook_polynomial<int>({},1,1);assert(false); }
    catch (const std::invalid_argument&) {}
    try { (void)rook_polynomial<int>({},max,2);assert(false); }
    catch (const std::length_error&) {}
    try { (void)rook_polynomial<int>(std::vector<int>(16,1),4,4,8);assert(false); }
    catch (const std::length_error&) {}
}
