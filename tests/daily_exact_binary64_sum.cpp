#include "../daily/math/ExactBinary64Sum.hpp"
#include <algorithm>
#include <cassert>
#include <cmath>
#include <random>
#include <vector>

using namespace eez::daily;

static double added(std::initializer_list<double> values) {
    ExactBinary64Sum x;
    for (const auto p:values) x.add(p);
    return x.value();
}

int main() {
    const double denorm=std::numeric_limits<double>::denorm_min();
    const double max=std::numeric_limits<double>::max();
    const double normal=std::numeric_limits<double>::min();
    const double inf=std::numeric_limits<double>::infinity();
    assert(added({max,1,-max})==1);
    assert(added({max,max,-max,-max,denorm})==denorm);
    assert(added({-max,-max,max,max,-denorm})==-denorm);
    assert(added({normal,-denorm})==std::nextafter(normal,0));
    assert(added({std::nextafter(normal,0),denorm})==normal);
    const auto half=std::ldexp(1.0,-53);
    assert(added({1,half})==1);
    assert(added({1,half,denorm})==std::nextafter(1.0,2.0));
    assert(added({std::nextafter(1.0,2.0),half})==1+std::ldexp(1.0,-51));
    assert(added({-1,-half})==-1);
    assert(added({max,std::ldexp(1.0,970)})==inf);
    assert(added({max,std::ldexp(1.0,970),-denorm})==max);
    assert(added({max,max})==inf&&added({-max,-max})==-inf);
    assert(!std::signbit(added({-0.0,-1,1})));

    std::mt19937_64 rng(402733);
    for (int z=0;z<2000;++z) {
        std::vector<double> v;
        std::int64_t expected=0;
        const int p=int(rng()%1200)-600;
        for (int j=0;j<80;++j) {
            const auto x=static_cast<std::int64_t>(rng()%100000)-50000;
            expected+=x;
            v.push_back(std::ldexp(static_cast<double>(x),p));
        }
        v.push_back(max);
        v.push_back(-max);
        std::shuffle(v.begin(),v.end(),rng);
        ExactBinary64Sum a,b,c;
        for (std::size_t i=0;i<v.size();++i) {
            a.add(v[i]);
            (i%2?b:c).add(v[i]);
        }
        b.merge(c);
        assert(b.size()==v.size());
        assert(a.value()==std::ldexp(static_cast<double>(expected),p)&&b.value()==a.value());
    }
    ExactBinary64Sum huge;
    huge.add(max);
    for (int j=0;j<63;++j) huge.merge(huge);
    assert(huge.size()==(std::uint64_t{1}<<63)&&huge.value()==inf);
    try { huge.merge(huge);assert(false); }
    catch (const std::overflow_error&) {}
    assert(huge.size()==(std::uint64_t{1}<<63));
    try { huge.add(inf);assert(false); }
    catch (const std::invalid_argument&) {}
    assert(huge.value()==inf);
}
