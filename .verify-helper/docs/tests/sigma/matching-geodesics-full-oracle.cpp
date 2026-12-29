// Independent full-domain verifier for yukicoder No.3866; not an inference rule.
// From repository root:
// EEZ_SIGMA_FULL_ORACLE=1 node .verify-helper/docs/tests/sigma/test-sample-mod-matching-geodesics.cjs
//
// After removing 2^j (N-1)_j labelings, a shortest history with j newly
// opened pairs is a nonnegative walk starting at height 0, with steps +1
// (weight z) and -k, k>=2 (weight 1). See the fixture for the graph argument.
// Let E count walks ending at 0 and U=zE. A walk ending at b has generating
// series E U^b: split at the last up-step from each level below b. Excursions
// are empty or end in a step from height k>=2, hence
// E = 1 + sum_{k>=2} E U^k, or E(1-U-U^2)=1-U.
// Summing over terminal heights gives F(z)=E/(1-U)=1/(1-U-U^2).
// With m=N-1 the answer is sum_j 2^j (m)_j [z^j]F(z);
// equivalently m! [x^m] exp(x) F(2x). All m! here are invertible mod p.
// Computing coefficients via a cubic implicit FPS does not fit a relation
// from data and does not use the recurrence emitted by Sigma.
#include "matching-prediction.hpp"
#include "daily/fps/ImplicitAlgebraicSeries.hpp"
#include "daily/convolution/ntt998.hpp"
#include <iostream>
using namespace eez::daily;
int main() {
  using F=ntt998::mint; using Poly=std::vector<F>;
  const int limit=200000;
  auto conv=ntt998::convolution;
  FormalPowerSeries<F,decltype(conv)> ops(conv);
  // U(1-U-U^2)=2x(1-U); cf. meander factorization.
  const auto u=implicit_algebraic_series(ops,{{0,-2},{1,2},{-1},{-1}}, F{0},limit);
  auto den=ops.multiply(u,u,limit);
  for(int i=0;i<limit;++i) den[i]=F{i==0}-u[i]-den[i];
  auto shapes=ops.inverse(den,limit);
  Poly fact(limit,1), expx(limit);
  for(int i=1;i<limit;++i) fact[i]=fact[i-1]*i;
  expx.back()=fact.back().inv();
  for(int i=limit-1;i>0;--i) expx[i-1]=expx[i]*i;
  auto egf=ops.multiply(expx,shapes,limit);
  auto predicted=matching_prediction(limit);
  for(int n=2;n<=limit;++n) {
    const int want=(fact[n-1]*egf[n-1]).val();
    if(want!=predicted[n-2]) { std::cerr<<"mismatch "<<n<<":"<<want<<" vs "<<predicted[n-2]<<"\n";return 1; }
    if(n==2||n==7||n==169231||n==limit)std::cout<<n<<" "<<want<<"\n";
  }
  std::cout<<"All "<<limit-1<<" admissible inputs agree with the independent marked-meander EGF.\n";
}
