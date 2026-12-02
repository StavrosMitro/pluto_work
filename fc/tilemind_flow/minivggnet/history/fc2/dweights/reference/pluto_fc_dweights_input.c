/* MiniVGGNet full / CIFAR-100 FC2: batch32, 512 inputs,100 outputs.
 * Same plain dense dWeights reference as FC1, specialized to FC2.
 * No threshold, dBias, softmax, SGD or momentum update.
 */
#define B 32
#define IN 512
#define OUT 100
#define fc_dweights_kernel fc2_dweights_kernel
#include "../../../fc1/dweights/reference/pluto_fc_dweights_input.c"
