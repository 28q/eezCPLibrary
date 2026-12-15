#include "../fast/linear-algebra/RankOneMatrix.hpp"
#include <cassert>
#include <random>

using eez::fast::RankOneMatrix;

template<int P>
struct Mint {
    int x;
    explicit Mint(int a) : x((a%P+P)%P) {}
    Mint operator+(Mint b) const {return Mint(x+b.x);}
    Mint operator-(Mint b) const {return Mint(x-b.x);}
    Mint operator*(Mint b) const {return Mint(x*b.x);}
    bool operator==(const Mint&) const = default;
    Mint inv() const {
        assert(x);
        for(int i=1;i<P;++i) if(x*i%P==1) return Mint(i);
        assert(false);
        return Mint(0);
    }
};

template<class F>
std::pair<int,F> eliminate(std::vector<std::vector<F>> a) {
    const int n=a.size(), m=n?a.front().size():0;
    int r=0;
    F det(1);
    for(int j=0;j<m && r<n;++j) {
        int i=r;
        while(i<n && a[i][j]==F(0))++i;
        if(i==n)continue;
        if(i!=r){std::swap(a[i],a[r]);det=F(0)-det;}
        const F pivot=a[r][j], inv=pivot.inv();
        det=det*pivot;
        for(int i=r+1;i<n;++i) {
            const F factor=a[i][j]*inv;
            for(int k=j;k<m;++k)a[i][k]=a[i][k]-factor*a[r][k];
        }
        ++r;
    }
    return {r,r==n?det:F(0)};
}

template<class F>
std::vector<F> times(const std::vector<std::vector<F>>& a, const std::vector<F>& u) {
    std::vector<F> result(a.size(),F(0));
    for(std::size_t i=0;i<a.size();++i)
        for(std::size_t j=0;j<u.size();++j)
            result[i]=result[i]+a[i][j]*u[j];
    return result;
}

template<int P>
void check() {
    using F=Mint<P>;
    using M=RankOneMatrix<F>;
    using Row=typename M::Row;
    using Matrix=typename M::Matrix;
    std::mt19937 rng(536812+P);
    M empty(0);
    assert(empty.rank()==0 && empty.determinant()==F(1) && !empty.kernel_vector());
    assert(empty.solve({})==Row());

    for(int trial=0;trial<360;++trial) {
        const int n=1+rng()%8;
        Matrix a(n,Row(n,F(0)));
        if(trial%3==0) for(auto& row:a) for(auto& x:row)x=F(rng()%P);
        M dyn(a);
        for(int t=0;t<36;++t) {
            auto [rank,det]=eliminate(a);
            assert(dyn.rank()==rank && dyn.determinant()==det);
            const auto kernel=dyn.kernel_vector();
            const Row zero(n,F(0));
            assert(kernel.has_value()==(rank<n));
            if(kernel)assert(*kernel!=zero && times(a,*kernel)==zero);

            Row b(n,F(0));
            if(t%2==0)for(auto& x:b)x=F(rng()%P);
            else {
                Row u(n,F(0));
                for(auto& x:u)x=F(rng()%P);
                b=times(a,u);
            }
            Matrix augmented=a;
            for(int i=0;i<n;++i)augmented[i].push_back(b[i]);
            const auto x=dyn.solve(b);
            assert(x.has_value()==(eliminate(augmented).first==rank));
            if(x)assert(times(a,*x)==b);

            const int col=rng()%n;
            if(rank==n) {
                Row inv_column;
                for(int i=0;i<n;++i)inv_column.push_back(*dyn.inverse_entry(i,col));
                Row unit(n,F(0));
                unit[col]=F(1);
                assert(times(a,inv_column)==unit);
            } else assert(!dyn.inverse_entry(0,col));

            if(t%3==0) {
                Row u(n,F(0)),v(n,F(0));
                for(auto& x:u)x=F(rng()%P);
                for(auto& x:v)x=F(rng()%P);
                dyn.add_outer(u,v);
                for(int i=0;i<n;++i)for(int j=0;j<n;++j)a[i][j]=a[i][j]+u[i]*v[j];
            } else {
                const int i=rng()%n,j=rng()%n;
                const F d(rng()%P);
                a[i][j]=a[i][j]+d;
                dyn.add(i,j,d);
            }
        }
    }

    M singular(3);
    for (int i=0;i<3;++i) singular.add(i,i,F(1));
    for (int t=0;t<30;++t) {
        const int i=t%3;
        singular.add(i,i,F(-1));
        assert(singular.rank()==2 && singular.determinant()==F(0));
        singular.add(i,i,F(1));
        assert(singular.rank()==3 && singular.determinant()==F(1));
    }
    singular.add_outer(Row{F(0),F(1),F(1)},Row{F(1),F(0),F(-1)});
    assert(singular.rank()==2 && !singular.inverse_entry(1,1));
}

int main() {
    check<2>();
    check<3>();
    check<7>();
    check<13>();
    using F=Mint<5>;
    using M=RankOneMatrix<F>;
    M a(1);
    try { M bad(-1); assert(false); } catch(const std::invalid_argument&) {}
    try { M bad(M::Matrix{{F(1),F(2)}}); assert(false); } catch(const std::invalid_argument&) {}
    try { a.add_outer({F(1)},{}); assert(false); } catch(const std::invalid_argument&) {}
    try { a.solve({}); assert(false); } catch(const std::invalid_argument&) {}
    try { a.add(0,1,F(1)); assert(false); } catch(const std::out_of_range&) {}
    try { a.inverse_entry(-1,0); assert(false); } catch(const std::out_of_range&) {}
}
