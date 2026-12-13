void mp_pool2_nhwc_to_nchw_backward_batch32(const float d_output[restrict 131072], const int indices[restrict 131072], float d_input[restrict 524288]) {
    /* Full 2x2 coverage: the separate zero pass is redundant. */
#pragma scop
    for (int n=0; n<32; n++) {
        for (int q = 0; q < 64; ++q) {
            for (int c=0; c<64; c++) {
                d_input[n*16384+c*256+(2*(q / 8)+0)*16+2*(q % 8)+0] = (indices[n*4096+((q / 8)*8+(q % 8))*64+c] == 0) ? d_output[n*4096+((q / 8)*8+(q % 8))*64+c] : 0.0f;
                d_input[n*16384+c*256+(2*(q / 8)+0)*16+2*(q % 8)+1] = (indices[n*4096+((q / 8)*8+(q % 8))*64+c] == 1) ? d_output[n*4096+((q / 8)*8+(q % 8))*64+c] : 0.0f;
                d_input[n*16384+c*256+(2*(q / 8)+1)*16+2*(q % 8)+0] = (indices[n*4096+((q / 8)*8+(q % 8))*64+c] == 2) ? d_output[n*4096+((q / 8)*8+(q % 8))*64+c] : 0.0f;
                d_input[n*16384+c*256+(2*(q / 8)+1)*16+2*(q % 8)+1] = (indices[n*4096+((q / 8)*8+(q % 8))*64+c] == 3) ? d_output[n*4096+((q / 8)*8+(q % 8))*64+c] : 0.0f;
            }
        }
    }
#pragma endscop
}
