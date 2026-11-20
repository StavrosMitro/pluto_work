void mp_pool1_nchw_backward_batch32(const float d_output[restrict 262144], const int indices[restrict 262144], float d_input[restrict 1048576])
{
  #pragma scop
  for (int n = 0; n < 32; n++)
  {
    for (int c = 0; c < 32; c++)
    {
      for (int out_y = 0; out_y < 16; out_y++)
      {
        for (int out_x = 0; out_x < 16; out_x++)
        {
          d_input[((((n * 32768) + (c * 1024)) + (((2 * out_y) + 0) * 32)) + (2 * out_x)) + 0] = (indices[(((n * 8192) + (c * 256)) + (out_y * 16)) + out_x] == 0) ? (d_output[(((n * 8192) + (c * 256)) + (out_y * 16)) + out_x]) : (0.0f);
          d_input[((((n * 32768) + (c * 1024)) + (((2 * out_y) + 0) * 32)) + (2 * out_x)) + 1] = (indices[(((n * 8192) + (c * 256)) + (out_y * 16)) + out_x] == 1) ? (d_output[(((n * 8192) + (c * 256)) + (out_y * 16)) + out_x]) : (0.0f);
          d_input[((((n * 32768) + (c * 1024)) + (((2 * out_y) + 1) * 32)) + (2 * out_x)) + 0] = (indices[(((n * 8192) + (c * 256)) + (out_y * 16)) + out_x] == 2) ? (d_output[(((n * 8192) + (c * 256)) + (out_y * 16)) + out_x]) : (0.0f);
          d_input[((((n * 32768) + (c * 1024)) + (((2 * out_y) + 1) * 32)) + (2 * out_x)) + 1] = (indices[(((n * 8192) + (c * 256)) + (out_y * 16)) + out_x] == 3) ? (d_output[(((n * 8192) + (c * 256)) + (out_y * 16)) + out_x]) : (0.0f);
        }

      }

    }

  }

  #pragma endscop
}


