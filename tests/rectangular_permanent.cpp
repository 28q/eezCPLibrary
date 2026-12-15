#include <algorithm>
#include <cassert>
#include <cstdint>
#include <iostream>
#include <limits>
#include <random>
#include <vector>
#include "../daily/linear-algebra/RectangularPermanent.hpp"

using eez::daily::rectangular_permanent;
struct Mod8 {
    unsigned x;
    explicit Mod8(unsigned v):x(v%8) {}
    friend Mod8 operator+(Mod8 a,Mod8 b){return Mod8(a.x+b.x);}
    friend Mod8 operator-(Mod8 a,Mod8 b){return Mod8(a.x+8-b.x);}
    friend Mod8 operator*(Mod8 a,Mod8 b){return Mod8(a.x*b.x);}
    bool operator==(const Mod8&)const=default;
};

int main() {
    std::mt19937 rng(4974U);
    std::uint64_t grads=0, finite_differences=0;
    for (int rep=0;rep<5200;++rep) {
        const int m=rng()%6,n=rng()%8;
        std::vector<Mod8> a(m*n,Mod8(0));
        for (auto& x:a) x=Mod8(rng()%8);
        if (rep%3==0 && m>=2) std::copy_n(a.begin(),n,a.begin()+n);
        const auto got=rectangular_permanent<Mod8>(m,n,a,Mod8(0),Mod8(1),true);
        const auto scalar=rectangular_permanent<Mod8>(m,n,a,Mod8(0),Mod8(1));
        assert(got.value==scalar.value && scalar.gradient.empty());
        std::vector<Mod8> grad(m*n,Mod8(0));
        std::vector<int> chosen(m);
        Mod8 value(0);
        const auto visit=[&](auto&& self,int row,unsigned used)->void {
            if (row==m) {
                Mod8 all(1);
                for (int j:chosen) all=all*a[j];
                value=value+all;
                for (int j:chosen) {
                    Mod8 partial(1);
                    for (int k:chosen) if(j!=k) partial=partial*a[k];
                    grad[j]=grad[j]+partial;
                }
                return;
            }
            for (int col=0;col<n;++col) if (!(used&(1U<<col))) {
                chosen[row]=row*n+col;
                self(self,row+1,used|(1U<<col));
            }
        };
        visit(visit,0,0U);
        assert(got.value==value && got.gradient==grad);
        grads+=grad.size();
        if (rep<300 && !a.empty()) {
            const auto k=rng()%a.size();
            a[k]=a[k]+Mod8(1);
            const auto shifted=rectangular_permanent<Mod8>(m,n,a,Mod8(0),Mod8(1));
            assert(shifted.value-value==got.gradient[k]);
            ++finite_differences;
        }
    }
    assert(rectangular_permanent<int>(0,1000,{},0,1,true,0).value==1);
    assert(rectangular_permanent<int>(3,0,{},0,1,true,0).value==0);
    try { (void)rectangular_permanent<int>(1,1,{},0,1); assert(false); }
    catch (const std::invalid_argument&) {}
    try { (void)rectangular_permanent<int>(std::numeric_limits<std::size_t>::max(),2,{},0,1); assert(false); }
    catch (const std::length_error&) {}
    const std::vector<int> mask(64);
    try { (void)rectangular_permanent<int>(1,64,mask,0,1); assert(false); }
    catch (const std::length_error&) {}
    const std::vector<int> b(15,1);
    try { (void)rectangular_permanent<int>(3,5,b,0,1,true,95); assert(false); }
    catch (const std::length_error&) {}
    assert(rectangular_permanent<int>(3,5,b,0,1,true,96).value==60);
    std::cout<<"5200 matrices, "<<grads<<" gradient entries, "
             <<finite_differences<<" finite differences\n";
}
