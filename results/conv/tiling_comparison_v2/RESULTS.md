# Corrected Pluto v2: free vs identity tile selection

36 scalar comparisons; 10 identical tile maps, 26 different. Free scheduler actually used mixed coordinates in 26 cases.

Matched options: only --identity is removed for the free run. Diamond tiling remains disabled and each case retains its intra-tile setting. No convolution/Spike/FPGA execution; these are schedule/tiling comparisons.

| Operation | Layout | Layer | N | Identity tiles | Free-scheduler tiles | Same |
|---|---|---|---:|---|---|---|
| dInput | nchw | conv1_2 | 16 | `n=32, c=18, h=18, w=512, k=36` | `n=32, c=16, h=16, w=512, k=32, 2k+r=32, 6k+2r+s=32` | False |
| dInput | nchw | conv1_2 | 32 | `n=24, c=14, h=14, w=399, k=28` | `n=32, c=16, h=16, w=512, k=32, 2k+r=32, 6k+2r+s=32` | False |
| dInput | nchw | conv1_2 | 64 | `n=24, c=14, h=14, w=399, k=28` | `n=32, c=16, h=16, w=512, k=32, 2k+r=32, 6k+2r+s=32` | False |
| dInput | nchw | conv2_2 | 16 | `n=32, c=18, h=18, w=512, k=36` | `n=32, c=16, h=16, w=512, k=32, 2k+r=32, 6k+2r+s=32` | False |
| dInput | nchw | conv2_2 | 32 | `n=31, c=17, h=17, w=511, k=35` | `n=32, c=16, h=16, w=512, k=32, 2k+r=32, 6k+2r+s=32` | False |
| dInput | nchw | conv2_2 | 64 | `n=31, c=17, h=17, w=511, k=35` | `n=32, c=16, h=16, w=512, k=32, 2k+r=32, 6k+2r+s=32` | False |
| dInput | nhwc | conv1_2 | 16 | `n=12, h=24, w=24, c=203, k=49` | `n=32, h=5, w=5, c=512, k=10, 2k+r=10, 6k+2r+s=10` | False |
| dInput | nhwc | conv1_2 | 32 | `n=12, h=24, w=24, c=203, k=49` | `n=32, h=5, w=5, c=512, k=10, 2k+r=10, 6k+2r+s=10` | False |
| dInput | nhwc | conv1_2 | 64 | `n=12, h=24, w=24, c=203, k=49` | `n=32, h=5, w=5, c=512, k=10, 2k+r=10, 6k+2r+s=10` | False |
| dInput | nhwc | conv2_2 | 16 | `n=14, h=28, w=28, c=235, k=57` | `n=32, h=5, w=5, c=512, k=10, 2k+r=10, 6k+2r+s=10` | False |
| dInput | nhwc | conv2_2 | 32 | `n=14, h=28, w=28, c=235, k=57` | `n=32, h=5, w=5, c=512, k=10, 2k+r=10, 6k+2r+s=10` | False |
| dInput | nhwc | conv2_2 | 64 | `n=14, h=28, w=28, c=235, k=57` | `n=32, h=5, w=5, c=512, k=10, 2k+r=10, 6k+2r+s=10` | False |
| dInput | flat | conv1_2 | 16 | `n=29, c=234, t=468, k=468` | `n=32, c=16, t=512, k=32, 2k+r=32, 6k+2r+s=32` | False |
| dInput | flat | conv1_2 | 32 | `n=21, c=174, t=348, k=348` | `n=32, c=16, t=512, k=32, 2k+r=32, 6k+2r+s=32` | False |
| dInput | flat | conv1_2 | 64 | `n=21, c=174, t=348, k=348` | `n=32, c=16, t=512, k=32, 2k+r=32, 6k+2r+s=32` | False |
| dInput | flat | conv2_2 | 16 | `n=14, c=119, t=239, k=239` | `n=32, c=16, t=512, k=32, 2k+r=32, 6k+2r+s=32` | False |
| dInput | flat | conv2_2 | 32 | `n=14, c=119, t=239, k=239` | `n=32, c=16, t=512, k=32, 2k+r=32, 6k+2r+s=32` | False |
| dInput | flat | conv2_2 | 64 | `n=14, c=119, t=239, k=239` | `n=32, c=16, t=512, k=32, 2k+r=32, 6k+2r+s=32` | False |
| dWeights | nhwc | conv1_2 | 16 | `k=20, r=4, s=4, c=335, n=9` | `k=20, r=4, s=4, c=335, n=9` | True |
| dWeights | nhwc | conv1_2 | 32 | `k=20, r=4, s=4, c=335, n=9` | `k=20, r=4, s=4, c=335, n=9` | True |
| dWeights | nhwc | conv1_2 | 64 | `k=20, r=4, s=4, c=335, n=9` | `k=32, r=5, s=5, c=512, n=10, 31n+h=10` | False |
| dWeights | nhwc | conv2_2 | 16 | `k=32, r=7, s=7, c=512, n=14` | `k=32, r=5, s=5, c=512, n=10, 15n+h=10` | False |
| dWeights | nhwc | conv2_2 | 32 | `k=32, r=7, s=7, c=512, n=14` | `k=32, r=5, s=5, c=512, n=10, 15n+h=10` | False |
| dWeights | nhwc | conv2_2 | 64 | `k=32, r=7, s=7, c=512, n=14` | `k=32, r=5, s=5, c=512, n=10, 15n+h=10` | False |
| dWeights | flat | conv1_2 | 16 | `k=11, c=17, r=17, s=17, n=35` | `k=11, c=17, r=17, s=17, n=35` | True |
| dWeights | flat | conv1_2 | 32 | `k=8, c=11, r=11, s=11, n=23` | `k=8, c=11, r=11, s=11, n=23` | True |
| dWeights | flat | conv1_2 | 64 | `k=8, c=11, r=11, s=11, n=23` | `k=8, c=11, r=11, s=11, n=23` | True |
| dWeights | flat | conv2_2 | 16 | `k=32, c=47, r=47, s=47, n=94` | `k=32, c=47, r=47, s=47, n=94` | True |
| dWeights | flat | conv2_2 | 32 | `k=21, c=31, r=31, s=31, n=63` | `k=21, c=31, r=31, s=31, n=63` | True |
| dWeights | flat | conv2_2 | 64 | `k=15, c=22, r=22, s=22, n=45` | `k=15, c=22, r=22, s=22, n=45` | True |
| dWeights | nchw | conv1_2 | 16 | `k=18, c=12, r=12, s=12, n=25` | `k=18, c=12, r=12, s=12, n=25` | True |
| dWeights | nchw | conv1_2 | 32 | `k=14, c=10, r=10, s=10, n=20` | `k=14, c=10, r=10, s=10, n=20` | True |
| dWeights | nchw | conv1_2 | 64 | `k=14, c=10, r=10, s=10, n=20` | `k=32, c=17, r=17, s=17, n=34, 31n+h=34` | False |
| dWeights | nchw | conv2_2 | 16 | `k=32, c=22, r=22, s=22, n=44` | `k=32, c=17, r=17, s=17, n=34, 15n+h=34` | False |
| dWeights | nchw | conv2_2 | 32 | `k=32, c=22, r=22, s=22, n=44` | `k=32, c=17, r=17, s=17, n=34, 15n+h=34` | False |
| dWeights | nchw | conv2_2 | 64 | `k=28, c=19, r=19, s=19, n=38` | `k=32, c=17, r=17, s=17, n=34, 15n+h=34` | False |

Matching selected coordinate sizes does not prove identical loop order or performance. Skewed coordinates describe different geometric regions than rectangular original-axis tiles. The capacity repair checks each proposal; it does not require scheduling policies to choose the same geometry or tile sizes.
