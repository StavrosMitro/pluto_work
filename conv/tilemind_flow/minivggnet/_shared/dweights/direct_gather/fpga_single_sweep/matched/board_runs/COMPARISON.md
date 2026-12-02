# Matched packed im2col versus direct gather

Completed: 60/60; {'TIMEOUT': 6, 'PASS': 54}. Common executable timeout: 60 seconds.

Three independent reset/load runs per implementation, alternating order. No warmup. Cycles include padding plus complete dWeights, including packing for the packed method. Offsets setup and validation are outside timing.

| Bitstream | Layer | Packed PASS / TO | Gather PASS / TO | Packed median cycles | Gather median cycles | Gather / packed |
|---|---|---:|---:|---:|---:|---:|
| L4_V512 | conv1_2 | 0 / 3 | 3 / 0 | — | 373,690,582 | — |
| L4_V512 | conv2_2 | 0 / 3 | 3 / 0 | — | 275,292,933 | — |
| L2_V1024 | conv1_2 | 3 / 0 | 3 / 0 | 266,106,903 | 307,614,376 | 1.156× |
| L2_V1024 | conv2_2 | 3 / 0 | 3 / 0 | 236,469,759 | 200,448,595 | 0.848× |
| L4_V2048 | conv1_2 | 3 / 0 | 3 / 0 | 159,718,149 | 225,447,709 | 1.412× |
| L4_V2048 | conv2_2 | 3 / 0 | 3 / 0 | 121,283,107 | 144,710,323 | 1.193× |
| L2_V4096 | conv1_2 | 3 / 0 | 3 / 0 | 157,954,381 | 199,946,827 | 1.266× |
| L2_V4096 | conv2_2 | 3 / 0 | 3 / 0 | 117,636,547 | 144,720,426 | 1.230× |
| L4_V4096 | conv1_2 | 3 / 0 | 3 / 0 | 122,097,364 | 174,276,468 | 1.427× |
| L4_V4096 | conv2_2 | 3 / 0 | 3 / 0 | 83,643,938 | 123,349,329 | 1.475× |

Ratio above 1 means gather took more cycles. Only PASS records contribute; a cell with fewer than three PASS runs is incomplete or censored and is not a complete three-run comparison.

## Individual groups

| Bitstream | Layer | Method | Min / median / max cycles |
|---|---|---|---:|
| L4_V512 | conv1_2 | packed | — |
| L4_V512 | conv1_2 | gather | 373,690,315 / 373,690,582 / 373,702,537 |
| L4_V512 | conv2_2 | packed | — |
| L4_V512 | conv2_2 | gather | 275,267,248 / 275,292,933 / 275,293,933 |
| L2_V1024 | conv1_2 | packed | 266,104,156 / 266,106,903 / 266,119,157 |
| L2_V1024 | conv1_2 | gather | 307,589,916 / 307,614,376 / 307,641,365 |
| L2_V1024 | conv2_2 | packed | 236,453,865 / 236,469,759 / 236,489,870 |
| L2_V1024 | conv2_2 | gather | 200,421,313 / 200,448,595 / 200,456,973 |
| L4_V2048 | conv1_2 | packed | 159,706,498 / 159,718,149 / 159,726,588 |
| L4_V2048 | conv1_2 | gather | 225,438,592 / 225,447,709 / 225,461,842 |
| L4_V2048 | conv2_2 | packed | 121,264,368 / 121,283,107 / 121,294,913 |
| L4_V2048 | conv2_2 | gather | 144,702,833 / 144,710,323 / 144,712,340 |
| L2_V4096 | conv1_2 | packed | 157,770,383 / 157,954,381 / 158,114,111 |
| L2_V4096 | conv1_2 | gather | 199,940,808 / 199,946,827 / 199,956,203 |
| L2_V4096 | conv2_2 | packed | 117,635,280 / 117,636,547 / 117,821,231 |
| L2_V4096 | conv2_2 | gather | 144,698,052 / 144,720,426 / 144,720,723 |
| L4_V4096 | conv1_2 | packed | 122,094,327 / 122,097,364 / 122,114,769 |
| L4_V4096 | conv1_2 | gather | 174,270,838 / 174,276,468 / 174,283,965 |
| L4_V4096 | conv2_2 | packed | 83,637,246 / 83,643,938 / 83,648,254 |
| L4_V4096 | conv2_2 | gather | 123,334,820 / 123,349,329 / 123,349,517 |

See [protocol and implementation limits](../README.md) and [raw CSV](measurements.csv).
The gather choice is the prior fastest PASS; conv1_2 V512/V1024 use a prespecified R13/S1/m2 candidate because all prior runs timed out. This comparison does not isolate the gather instruction from differences in cache/register blocking.
