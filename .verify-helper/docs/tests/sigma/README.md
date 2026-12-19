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
