/* MiniVGGNet full / CIFAR-100 FC2: batch32, 512 input features,100 logits.
 * Shape verified in networks/minivggnet/build.sh and src/main.c.
 * Reuse the existing FC mathematical reference; no softmax/loss is included.
 * Bias seeding has the same semantics as the FC1 flow.
 */
#define M 32
#define N 512
#define K 100
#define fc_forward_kernel fc2_forward_kernel
#include "../../../fc1/fwd/reference/pluto_fc_forward_input.c"
