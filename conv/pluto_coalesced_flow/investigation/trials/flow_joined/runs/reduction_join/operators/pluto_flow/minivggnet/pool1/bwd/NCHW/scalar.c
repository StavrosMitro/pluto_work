void mp_pool1_nchw_backward_batch32(const float d_output[restrict 262144], const int indices[restrict 262144], float d_input[restrict 1048576]) {
    /* Full 2x2 coverage: the separate zero pass is redundant. */
#pragma scop
    for (int n=0; n<32; n++) {
        for (int c=0; c<32; c++) {
            for (int q = 0; q < 256; ++q) {
                d_input[n*32768+c*1024+(2*(q / 16)+0)*32+2*(q % 16)+0] = (indices[n*8192+c*256+(q / 16)*16+(q % 16)] == 0) ? d_output[n*8192+c*256+(q / 16)*16+(q % 16)] : 0.0f;
                d_input[n*32768+c*1024+(2*(q / 16)+0)*32+2*(q % 16)+1] = (indices[n*8192+c*256+(q / 16)*16+(q % 16)] == 1) ? d_output[n*8192+c*256+(q / 16)*16+(q % 16)] : 0.0f;
                d_input[n*32768+c*1024+(2*(q / 16)+1)*32+2*(q % 16)+0] = (indices[n*8192+c*256+(q / 16)*16+(q % 16)] == 2) ? d_output[n*8192+c*256+(q / 16)*16+(q % 16)] : 0.0f;
                d_input[n*32768+c*1024+(2*(q / 16)+1)*32+2*(q % 16)+1] = (indices[n*8192+c*256+(q / 16)*16+(q % 16)] == 3) ? d_output[n*8192+c*256+(q / 16)*16+(q % 16)] : 0.0f;
            }
        }
    }
#pragma endscop
}
