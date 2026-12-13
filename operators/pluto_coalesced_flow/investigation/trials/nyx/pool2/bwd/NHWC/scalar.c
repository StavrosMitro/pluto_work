void mp_pool2_nhwc_backward_batch32(const float d_output[restrict 131072], const int indices[restrict 131072], float d_input[restrict 524288]) {
    /* Full 2x2 coverage: the separate zero pass is redundant. */
#pragma scop
    for (int p = 0; p < 2048; ++p) {
    for (int c = 0; c < 64; ++c) {
                    d_input[(p / 64)*16384+((2*(p / 8 % 8)+0)*16+2*(p % 8)+0)*64+c] = (indices[(p / 64)*4096+((p / 8 % 8)*8+(p % 8))*64+c] == 0) ? d_output[(p / 64)*4096+((p / 8 % 8)*8+(p % 8))*64+c] : 0.0f;
                    d_input[(p / 64)*16384+((2*(p / 8 % 8)+0)*16+2*(p % 8)+1)*64+c] = (indices[(p / 64)*4096+((p / 8 % 8)*8+(p % 8))*64+c] == 1) ? d_output[(p / 64)*4096+((p / 8 % 8)*8+(p % 8))*64+c] : 0.0f;
                    d_input[(p / 64)*16384+((2*(p / 8 % 8)+1)*16+2*(p % 8)+0)*64+c] = (indices[(p / 64)*4096+((p / 8 % 8)*8+(p % 8))*64+c] == 2) ? d_output[(p / 64)*4096+((p / 8 % 8)*8+(p % 8))*64+c] : 0.0f;
                    d_input[(p / 64)*16384+((2*(p / 8 % 8)+1)*16+2*(p % 8)+1)*64+c] = (indices[(p / 64)*4096+((p / 8 % 8)*8+(p % 8))*64+c] == 3) ? d_output[(p / 64)*4096+((p / 8 % 8)*8+(p % 8))*64+c] : 0.0f;
    }
    }
#pragma endscop
}
