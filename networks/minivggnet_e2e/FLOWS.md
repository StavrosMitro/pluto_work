# Ροή κάθε slot του E2E

Το E2E χρησιμοποιεί kernels από διαφορετικές ροές. Η ροή βγαίνει από τη διαδρομή του `source`
στο `selection.json`· για τις untiled εκδοχές, από τη ροή του αρχικού (tiled) kernel.

| Slot | Ροή | Πού είναι ο κώδικας | Δίκτυα |
|---|---|---|---:|
| bn1,bn2.bwd | tilemind_flow | κελί | 6 |
| bn1,bn2.fwd | tilemind_flow | κελί | 6 |
| bn3,bn4.bwd | tilemind_flow | κελί | 6 |
| bn3,bn4.fwd | tilemind_flow | untiled εκδοχή (experiments/untiled_comparison_20261118) | 2 |
| bn3,bn4.fwd | tilemind_flow | κελί | 4 |
| bn5.bwd | tilemind_flow | κελί | 6 |
| bn5.fwd | tilemind_flow | κελί | 6 |
| conv1_1.dW | tilemind_flow | κελί | 6 |
| conv1_1.fwd | tilemind_flow | untiled εκδοχή (experiments/untiled_comparison_20261118) | 6 |
| conv1_2.dIn | patched_pluto_flow | κελί | 6 |
| conv1_2.dW | patched_pluto_flow | κελί | 6 |
| conv1_2.fwd | pluto_unroll_flow | untiled εκδοχή (experiments/untiled_comparison_20261118) | 6 |
| conv2_1.dIn | tilemind_flow | κελί | 6 |
| conv2_1.dW | tilemind_flow | untiled εκδοχή (experiments/untiled_comparison_20261118) | 2 |
| conv2_1.dW | tilemind_flow | κελί | 4 |
| conv2_1.fwd | tilemind_flow | untiled εκδοχή (experiments/untiled_comparison_20261118) | 1 |
| conv2_1.fwd | tilemind_flow | κελί | 5 |
| conv2_2.dIn | patched_pluto_flow | κελί | 6 |
| conv2_2.dW | patched_pluto_flow | κελί | 5 |
| conv2_2.dW | tilemind_flow | κελί | 1 |
| conv2_2.fwd | pluto_unroll_flow | untiled εκδοχή (experiments/untiled_comparison_20261118) | 6 |
| fc1.dIn | tilemind_flow | κελί | 6 |
| fc1.dW | tilemind_flow | untiled εκδοχή (experiments/untiled_comparison_20261118) | 6 |
| fc1.fwd | tilemind_flow | κελί | 6 |
| fc2.dIn | handwritten | stand-in στο networks/minivggnet_e2e/common | 6 |
| fc2.dW | tilemind_flow | κελί | 6 |
| fc2.fwd | tilemind_flow | κελί | 6 |
| pool1.bwd | tilemind_flow | κελί | 6 |
| pool1.fwd | tilemind_flow | κελί | 6 |
| pool2.bwd | tilemind_flow | κελί | 6 |
| pool2.fwd | tilemind_flow | κελί | 6 |
| softmax_ce | handwritten | κελί | 6 |
