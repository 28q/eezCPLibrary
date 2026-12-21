#pragma once  // eez CP Library: https://github.com/28q/eezCPLibrary/blob/main/daily/fps/LabeledStructures.hpp
// https://28q.github.io/eezCPLibrary/daily/fps/LabeledStructures.hpp.html
#include "CountingSeries.hpp"
#include "SeriesComposition.hpp"

namespace eez::daily::fps998 {

// block[i] counts structures on a fixed i-element label set (not divided by i!).
inline Series assemblies(const Series& block) {
    return from_egf(labeled_set(to_egf(block)));
}
inline Series components(const Series& all) {
    return from_egf(to_egf(all).log(all.size()));
}

// Count assemblies on exactly n labels, separated by the number k of blocks.
// n! [x^n] B(x)^k/k! for B(x) = sum_i block[i] x^i/i!.
inline Series assembly_profile(const Series& block,usize n) {
    if (n>=ntt998::max_size/8) throw std::length_error("assembly profile length");
    auto p=power_coefficients(to_egf(block.pre(n+1)),{1},n);
    return to_egf(std::move(p))*counting_detail::factorial(n,false)[n];
}

inline Series permutations_by_cycle_weight(const Series& weight) {
    counting_detail::check(weight);
    Series block=weight;
    mint fact=1;
    for (usize i=1; i<weight.size(); ++i) {
        block[i]*=fact;
        fact*=i;
    }
    return assemblies(block);
}

// Connected undirected simple labeled graphs. Each chosen edge contributes w.
inline Series connected_graphs(usize n,mint w=1) {
    Series all(counting_detail::length(n),1);
    mint factor=1;
    for (usize i=1; i<=n; ++i) {
        all[i]=all[i-1]*factor;
        factor*=1+w;
    }
    return components(all);
}

// Inclusion-exclusion on the nonempty set of sources, normalized by
// n! * 2^binom(n,2), turns the recurrence into one formal inverse.
inline Series labeled_dags(usize n) {
    auto q=counting_detail::factorial(n,true);
    Series scale(n+1,1);
    mint p=1,ip=1,inv=1;
    const mint half=mint(2).inv();
    for (usize i=1; i<=n; ++i) {
        scale[i]=scale[i-1]*p;
        inv*=ip;
        q[i]*=i%2 ? -inv : inv;
        p*=2;
        ip*=half;
    }
    Series a=from_egf(q.inv(n+1));
    for (usize i=1; i<=n; ++i) a[i]*=scale[i];
    return a;
}

// A functional graph is a set of cycles of rooted labeled trees.
inline Series functional_graphs(usize n,const Series& cycle_weight) {
    if (n>=ntt998::max_size/8) throw std::length_error("functional graph length");
    const auto len=counting_detail::length(n);
    counting_detail::check(cycle_weight);
    Series rooted(len);
    for (usize i=1; i<=n; ++i) rooted[i]=mint(i).pow(i-1);
    Series weights=cycle_weight.pre(len);
    Series outer(len);
    if (n) outer=(weights>>1).integral();
    return from_egf(compose(outer,to_egf(rooted),len).exp(len));
}

// Prufer words: degree v is one plus the number of occurrences of v.
inline mint degree_weighted_trees(usize n,const Series& weight) {
    if (!n) throw std::invalid_argument("positive vertex count required");
    if (n==1) return weight.coeff(0);
    const auto len=counting_detail::length(n-2);
    auto f=to_egf(weight.pre(len+1)>>1);
    return f.pow(n,len)[n-2]*counting_detail::factorial(n-2,false)[n-2];
}
// Leaves are precisely the labels missing from the Prufer word for n>=2.
// Choose and order its t distinct labels, then partition the n-2 positions.
inline Series trees_by_leaves(usize n) {
    if (!n) throw std::invalid_argument("positive vertex count required");
    if (n==1) return {1,0};
    Series result(counting_detail::length(n));
    auto s=stirling_second_row(n-2);
    mint falling=1;
    for (usize t=0; t<=n-2; ++t) {
        result[n-t]=s[t]*falling;
        falling*=n-t;
    }
    return result;
}
} // namespace eez::daily::fps998
