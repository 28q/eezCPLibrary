# Sigma Calc verification

The library documentation bundles Sigma Calc as a static local app. The
original code is from [28q/playground/sigma](https://github.com/28q/playground/tree/c0740743df99d2b949270294fcab0408def61da2/sigma).
The entry point is `/eezCPLibrary/sigma/`. The worker evaluates the expression
locally, with no generative AI or remote expression service.

To reproduce the engine checks locally with Node.js 20+ and GCC/Boost headers:

```sh
tmp=$(mktemp -d)
cp .verify-helper/docs/static/sigma/*.js .verify-helper/docs/tests/sigma/*.cjs "$tmp/"
(cd "$tmp" && for test in test*.cjs; do node "$test" || exit; done)
```

The emitted URL identifies the library source. Check the current contest rules
before relying on any external tool or submitting generated code.

## Data inference

1D accepts a column of ordered values or `n,value` rows. 2D and 3D
accept a header such as `x,y,z,value`, then one point per row. Inferred
multivariate polynomials are candidates only. At least two points are
held out from fitting, and the tool does not fill in missing grid points.
Generated C++ evaluates the candidate modulo 998244353; exact rational
values remain available in the browser.

For 1D data, the inferred quasipolynomial is a separate candidate per residue.
Each residue is checked against data not used to fit or select the model. A
match on the provided finite set never proves the extrapolation.

On complete grids with at least `max(4, maxDegree + 2)` coordinates per
axis, the maximum coordinate slices on every axis are untouched until
validation. Sigma attempts a compact product of univariate polynomials
before a dense total-degree fit, using the same training/holdout split.
Each factor degree is capped by `maxDegree` and leaves at least one
additional training coordinate. A factorized result can have total degree
larger than `maxDegree`; generated C++ evaluates it in
`O(dimension + sum of factor degrees)` field operations per point, without
expanding the product. A failed holdout never triggers a second model fit.

For complete 2D grids with the same split, Sigma can also infer a sum
of two or three products. Exact elimination certifies the training matrix
rank; each univariate factor is interpolated on its axis with spare training
coordinates. The degree setting applies to individual factors, and their
sum is evaluated in `O(rank + sum of all factor degrees)` field operations.
The unseen-coordinate formula is still only a conjecture.

## Proved fast-path regression matrix

| Input family | Example | Strategy |
|---|---|---|
| Signed affine floors/ceilings | `sum(ceil((-3*k+a)/(2*m-1)),k,-n,n+2)` | Normalize the sign and starting index, then apply Euclidean floor-sum; throws for a nonempty zero-divisor interval. |
| Polynomially weighted geometric intervals | `sum((k+1)^3*a^k,k,l,r)` | Direct Horner evaluation on short intervals, otherwise division-free block doubling; works even when the base is 0 or 1 modulo the output modulus. |
| Strided Fibonacci/Lucas, with weights | `sum(k^2*fibonacci(3*k+2),k,5,n)` | Proved rational generating function, then the existing exact modular recurrence/Bostan–Mori dispatcher. Exact browser preview retains its original limits. |
| Partial Catalan convolution | `sum(catalan(k)*catalan(n-k),k,0,m)` | Telescoping numerator with shared preprocessing to the largest n; O(1) per query, for 0 ≤ m ≤ n < 2²¹. |
| Quotient moments and summatory divisor functions | `sum(k^2*floor(n/k)^2,k,1,m)` | Group equal quotients; use the hyperbola identity on the supported summatory aliases. |
| Polynomial array range queries | `sum((k-l+1)^2*array(k),k,l,r)` | Short-query direct loop or static prefix moments, with one recycled buffer. |
| Affine double sums with empty inner intervals | `sum(sum(1,j,2*i,m+i),i,0,n)` | Clip by a linear inequality, then evaluate the polynomial antidifference. |
| Periodic polynomial intervals | `sum((k+1)^2*mod(k,7),k,l,r)` | Short direct Horner evaluation or split into residue classes and sum forward differences. |
| Weighted binomial intervals | `sum((k^2+1)*binomial(n,k)*2^k,k,l,r)` | Falling factorial weights and Lucas digit decomposition, with direct/short-complement selection and a documented work cap. |
| Piecewise-affine polynomial intervals | `sum(abs(2*k-a)*max(0,k-b),k,l,r)` | Split only where affine branch choices change, then use exact polynomial differences. |
| Weighted Vandermonde sums | `sum(k^2*C(n,k)*C(m,r-k),k,0,n)` | Convert polynomial weights to falling factorials and evaluate a bounded number of binomials. |

Only the covered AST shapes use these proofs. Generated query code applies
the displayed parameter and bounds contracts; choosing a different formula
does not imply a fast path. A verified browser value is not a proof for an
inferred recurrence.

### Short modular samples: two active lags

For consecutive integer residues modulo a prime, automatic search also tries
$B(n)a_{n+r}=A(n)a_n$ when the ordinary dense degree-$d$ template would
require more coefficients or observations than available. For example, 17
terms can suffice for $r=3$ and degrees $(3,1)$: the two polynomials have six
unknown coefficients, instead of sixteen in the dense order-three system.
The $r$ initial values are independent; no other lags are fitted. The limit
is degree six on each side, and the selected order cannot exceed the number
of held-out terms. Exact order/degree mode does not try this fallback.

With $T$ fitting terms and $u=\deg A+\deg B+2$, one shape uses
$O(Tu^2+u\log p)$ field operations and $O(Tu)$ space. At least $u+2$
training transitions and a one-dimensional kernel are required. The starts
use the supplied absolute index, not the position in the input column.
The candidate is frozen before a separate suffix, covering every residue
class modulo $r$, is predicted. A genuine singular equation in the
training prefix may require observed initial values through the singular
index; at least $\max(r,2)$ additional training values must establish the
new branch. An all-zero equation is rejected. A mismatch or a noninvertible
leading coefficient in the holdout stops the prediction without trying
another fit. Finite agreement is not a proof of the law or of an identity over integers.
The ordinary modular P-recursive nth/prefix C++ generator remains applicable.
