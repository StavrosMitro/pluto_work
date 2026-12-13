void mp_pool2_nchw_backward_batch32(const float d_output[restrict 131072], const int indices[restrict 131072], float d_input[restrict 524288]) {
    /* Full 2x2 coverage: the separate zero pass is redundant. */
#pragma scop
    for (int p = 0; p < 16384; ++p) {
    for (int out_x = 0; out_x < 8; ++out_x) {
                    d_input[(p / 512)*16384+(p / 8 % 64)*256+(2*(p % 8)+0)*16+2*out_x+0] = (indices[(p / 512)*4096+(p / 8 % 64)*64+(p % 8)*8+out_x] == 0) ? d_output[(p / 512)*4096+(p / 8 % 64)*64+(p % 8)*8+out_x] : 0.0f;
                    d_input[(p / 512)*16384+(p / 8 % 64)*256+(2*(p % 8)+0)*16+2*out_x+1] = (indices[(p / 512)*4096+(p / 8 % 64)*64+(p % 8)*8+out_x] == 1) ? d_output[(p / 512)*4096+(p / 8 % 64)*64+(p % 8)*8+out_x] : 0.0f;
                    d_input[(p / 512)*16384+(p / 8 % 64)*256+(2*(p % 8)+1)*16+2*out_x+0] = (indices[(p / 512)*4096+(p / 8 % 64)*64+(p % 8)*8+out_x] == 2) ? d_output[(p / 512)*4096+(p / 8 % 64)*64+(p % 8)*8+out_x] : 0.0f;
                    d_input[(p / 512)*16384+(p / 8 % 64)*256+(2*(p % 8)+1)*16+2*out_x+1] = (indices[(p / 512)*4096+(p / 8 % 64)*64+(p % 8)*8+out_x] == 3) ? d_output[(p / 512)*4096+(p / 8 % 64)*64+(p % 8)*8+out_x] : 0.0f;
    }
    }
#pragma endscop
}
