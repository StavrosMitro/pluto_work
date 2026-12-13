void mp_pool1_nhwc_to_nchw_backward_batch32(const float d_output[restrict 262144], const int indices[restrict 262144], float d_input[restrict 1048576]) {
    /* Full 2x2 coverage: the separate zero pass is redundant. */
#pragma scop
    for (int n=0; n<32; n++) {
        for (int q = 0; q < 256; ++q) {
            for (int c=0; c<32; c++) {
                d_input[n*32768+c*1024+(2*(q / 16)+0)*32+2*(q % 16)+0] = (indices[n*8192+((q / 16)*16+(q % 16))*32+c] == 0) ? d_output[n*8192+((q / 16)*16+(q % 16))*32+c] : 0.0f;
                d_input[n*32768+c*1024+(2*(q / 16)+0)*32+2*(q % 16)+1] = (indices[n*8192+((q / 16)*16+(q % 16))*32+c] == 1) ? d_output[n*8192+((q / 16)*16+(q % 16))*32+c] : 0.0f;
                d_input[n*32768+c*1024+(2*(q / 16)+1)*32+2*(q % 16)+0] = (indices[n*8192+((q / 16)*16+(q % 16))*32+c] == 2) ? d_output[n*8192+((q / 16)*16+(q % 16))*32+c] : 0.0f;
                d_input[n*32768+c*1024+(2*(q / 16)+1)*32+2*(q % 16)+1] = (indices[n*8192+((q / 16)*16+(q % 16))*32+c] == 3) ? d_output[n*8192+((q / 16)*16+(q % 16))*32+c] : 0.0f;
            }
        }
    }
#pragma endscop
}
