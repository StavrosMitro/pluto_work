void mp_pool1_nchw_backward_batch32(const float d_output[restrict 262144], const int indices[restrict 262144], float d_input[restrict 1048576]) {
    /* Full 2x2 coverage: the separate zero pass is redundant. */
#pragma scop
    for (int p = 0; p < 1024; ++p) {
    for (int out_y = 0; out_y < 16; ++out_y) {
    for (int out_x = 0; out_x < 16; ++out_x) {
                    d_input[(p / 32)*32768+(p % 32)*1024+(2*out_y+0)*32+2*out_x+0] = (indices[(p / 32)*8192+(p % 32)*256+out_y*16+out_x] == 0) ? d_output[(p / 32)*8192+(p % 32)*256+out_y*16+out_x] : 0.0f;
                    d_input[(p / 32)*32768+(p % 32)*1024+(2*out_y+0)*32+2*out_x+1] = (indices[(p / 32)*8192+(p % 32)*256+out_y*16+out_x] == 1) ? d_output[(p / 32)*8192+(p % 32)*256+out_y*16+out_x] : 0.0f;
                    d_input[(p / 32)*32768+(p % 32)*1024+(2*out_y+1)*32+2*out_x+0] = (indices[(p / 32)*8192+(p % 32)*256+out_y*16+out_x] == 2) ? d_output[(p / 32)*8192+(p % 32)*256+out_y*16+out_x] : 0.0f;
                    d_input[(p / 32)*32768+(p % 32)*1024+(2*out_y+1)*32+2*out_x+1] = (indices[(p / 32)*8192+(p % 32)*256+out_y*16+out_x] == 3) ? d_output[(p / 32)*8192+(p % 32)*256+out_y*16+out_x] : 0.0f;
    }
    }
    }
#pragma endscop
}
