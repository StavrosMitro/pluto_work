//
// File:        weights.c
// Description: MiniVGGNet parameter storage, sized by the build's variant.
//
// pluto_work/conv/vggnet_fwd: the embedded alpha checkpoint (C1=12 C2=24 FC1=192)
// does not fit the full variant these networks need (C1=32 C2=64 FC1=512, so that
// conv2 = conv1_2 and conv4 = conv2_2). Training mode starts from He init
// (alexnet_init_weights), so the arrays need only the right sizes, not values.
//
#include "alexnet.h"
#include "weights.h"

float conv1_weights[C1_CHANNELS * IN_CHANNELS * CONV_KK];
float conv1_bias   [C1_CHANNELS];
float conv2_weights[C1_CHANNELS * C1_CHANNELS * CONV_KK];
float conv2_bias   [C1_CHANNELS];
float conv3_weights[C2_CHANNELS * C1_CHANNELS * CONV_KK];
float conv3_bias   [C2_CHANNELS];
float conv4_weights[C2_CHANNELS * C2_CHANNELS * CONV_KK];
float conv4_bias   [C2_CHANNELS];

float fc1_weights[FC1_IN_UNITS * FC1_LAYER];
float fc1_bias   [FC1_LAYER];
float fc2_weights[FC1_LAYER * OUT_LAYER];
float fc2_bias   [OUT_LAYER];

float bn1_gamma[C1_CHANNELS]; float bn1_beta[C1_CHANNELS];
float bn2_gamma[C1_CHANNELS]; float bn2_beta[C1_CHANNELS];
float bn3_gamma[C2_CHANNELS]; float bn3_beta[C2_CHANNELS];
float bn4_gamma[C2_CHANNELS]; float bn4_beta[C2_CHANNELS];
float bn5_gamma[FC1_LAYER];   float bn5_beta[FC1_LAYER];
