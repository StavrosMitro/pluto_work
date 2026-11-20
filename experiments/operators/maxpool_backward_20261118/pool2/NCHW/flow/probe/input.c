void mp_pool2_nchw_backward_batch32(const float d_output[restrict 131072], const int indices[restrict 131072], float d_input[restrict 524288])
{
  #pragma scop
  for (int n = 0; n < 32; n++)
  {
    for (int c = 0; c < 64; c++)
    {
      for (int out_y = 0; out_y < 8; out_y++)
      {
        for (int out_x = 0; out_x < 8; out_x++)
        {
          d_input[((((n * 16384) + (c * 256)) + (((2 * out_y) + 0) * 16)) + (2 * out_x)) + 0] = (indices[(((n * 4096) + (c * 64)) + (out_y * 8)) + out_x] == 0) ? (d_output[(((n * 4096) + (c * 64)) + (out_y * 8)) + out_x]) : (0.0f);
          d_input[((((n * 16384) + (c * 256)) + (((2 * out_y) + 0) * 16)) + (2 * out_x)) + 1] = (indices[(((n * 4096) + (c * 64)) + (out_y * 8)) + out_x] == 1) ? (d_output[(((n * 4096) + (c * 64)) + (out_y * 8)) + out_x]) : (0.0f);
          d_input[((((n * 16384) + (c * 256)) + (((2 * out_y) + 1) * 16)) + (2 * out_x)) + 0] = (indices[(((n * 4096) + (c * 64)) + (out_y * 8)) + out_x] == 2) ? (d_output[(((n * 4096) + (c * 64)) + (out_y * 8)) + out_x]) : (0.0f);
          d_input[((((n * 16384) + (c * 256)) + (((2 * out_y) + 1) * 16)) + (2 * out_x)) + 1] = (indices[(((n * 4096) + (c * 64)) + (out_y * 8)) + out_x] == 3) ? (d_output[(((n * 4096) + (c * 64)) + (out_y * 8)) + out_x]) : (0.0f);
        }

      }

    }

  }

  #pragma endscop
}


