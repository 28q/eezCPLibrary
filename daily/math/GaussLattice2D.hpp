#pragma once  // eez CP Library: https://github.com/28q/eezCPLibrary/blob/main/daily/math/GaussLattice2D.hpp
// https://28q.github.io/eezCPLibrary/daily/math/GaussLattice2D.hpp.html
#include <stdexcept>
#include <utility>

namespace eez::daily {

// All operations must be representable exactly in Z.
template<class Z>
struct LatticeVector2 {
    Z x{},y{};
    friend bool operator==(const LatticeVector2&,const LatticeVector2&)=default;
    friend LatticeVector2 operator+(const LatticeVector2& a,const LatticeVector2& b) {
        return {a.x+b.x,a.y+b.y};
    }
    friend LatticeVector2 operator-(const LatticeVector2& a,const LatticeVector2& b) {
        return {a.x-b.x,a.y-b.y};
    }
    friend LatticeVector2 operator*(const LatticeVector2& a,const Z& b) { return {a.x*b,a.y*b}; }
    Z dot(const LatticeVector2& b) const { return x*b.x+y*b.y; }
    Z cross(const LatticeVector2& b) const { return x*b.y-y*b.x; }
    Z norm2() const { return dot(*this); }
};

template<class Z>
class GaussLattice2D {
public:
    using Vec=LatticeVector2<Z>;
    struct BasisVector { Vec vector,coefficients; };
    struct Closest { Vec vector,coefficients;Z squared_distance; };
private:
    BasisVector u_,v_;

    static Z nearest(const Z& x,const Z& den) {
        Z q=x/den,r=x%den;
        if(r>Z{0} && r>den-r) q=q+Z{1};
        else if(r<Z{0} && -r>den+r) q=q-Z{1};
        return q;
    }

public:
    GaussLattice2D(Vec a,Vec b):u_{a,{Z{1},Z{0}}},v_{b,{Z{0},Z{1}}} {
        if(a.cross(b)==Z{0}) throw std::invalid_argument("lattice basis must have rank two");
        if(v_.vector.norm2()<u_.vector.norm2()) std::swap(u_,v_);
        for(;;) {
            const auto den=u_.vector.norm2();
            const auto k=nearest(u_.vector.dot(v_.vector),den);
            v_.vector=v_.vector-u_.vector*k;
            v_.coefficients=v_.coefficients-u_.coefficients*k;
            if(!(v_.vector.norm2()<den)) break;
            std::swap(u_,v_);
        }
    }

    const BasisVector& shortest_nonzero() const { return u_; }

    std::pair<BasisVector,BasisVector> reduced_basis() const { return {u_,v_}; }

    Closest closest(Vec x) const {
        Z num=u_.vector.cross(x),den=u_.vector.cross(v_.vector);
        if(den<Z{0}) { den=-den;num=-num; }
        Z floor=num/den;
        if(num%den<Z{0}) floor=floor-Z{1};
        const auto at=[&](const Z& k) {
            const auto base=v_.vector*k;
            const auto j=nearest(u_.vector.dot(x-base),u_.vector.norm2());
            const auto p=base+u_.vector*j;
            return Closest{p,v_.coefficients*k+u_.coefficients*j,(x-p).norm2()};
        };
        auto a=at(floor);
        if(num%den==Z{0}) return a;
        auto b=at(floor+Z{1});
        return b.squared_distance<a.squared_distance?b:a;
    }
};
}  // namespace eez::daily
