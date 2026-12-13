void mp_pool1_nchw_backward_batch32(const float d_output[restrict 262144], const int indices[restrict 262144], float d_input[restrict 1048576]) {
    /* Full 2x2 coverage: the separate zero pass is redundant. */
#pragma scop
    for (int p = 0; p < 16384; ++p) {
    for (int out_x = 0; out_x < 16; ++out_x) {
                    d_input[(p / 512)*32768+(p / 16 % 32)*1024+(2*(p % 16)+0)*32+2*out_x+0] = (indices[(p / 512)*8192+(p / 16 % 32)*256+(p % 16)*16+out_x] == 0) ? d_output[(p / 512)*8192+(p / 16 % 32)*256+(p % 16)*16+out_x] : 0.0f;
                    d_input[(p / 512)*32768+(p / 16 % 32)*1024+(2*(p % 16)+0)*32+2*out_x+1] = (indices[(p / 512)*8192+(p / 16 % 32)*256+(p % 16)*16+out_x] == 1) ? d_output[(p / 512)*8192+(p / 16 % 32)*256+(p % 16)*16+out_x] : 0.0f;
                    d_input[(p / 512)*32768+(p / 16 % 32)*1024+(2*(p % 16)+1)*32+2*out_x+0] = (indices[(p / 512)*8192+(p / 16 % 32)*256+(p % 16)*16+out_x] == 2) ? d_output[(p / 512)*8192+(p / 16 % 32)*256+(p % 16)*16+out_x] : 0.0f;
                    d_input[(p / 512)*32768+(p / 16 % 32)*1024+(2*(p % 16)+1)*32+2*out_x+1] = (indices[(p / 512)*8192+(p / 16 % 32)*256+(p % 16)*16+out_x] == 3) ? d_output[(p / 512)*8192+(p / 16 % 32)*256+(p % 16)*16+out_x] : 0.0f;
    }
    }
#pragma endscop
}
