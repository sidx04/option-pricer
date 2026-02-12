# Option Pricer

## How to Build

```sh
mkdir build
cd build
cmake ..
make -j
```

## Math

Probability Distribution Function (PDF):

```math
\phi(x)=\frac{1}{\sqrt{2\pi}}e^{-x^2/2}
```

Cumulative Distribution Function (CDF):

```math
\Phi(x)=\frac{1}{2}(1+erf(\frac{x}{\sqrt{2}}))
```
