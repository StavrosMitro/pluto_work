void mp_pool2_nchw_batch32(const float input[restrict 524288], float output[restrict 131072], int indices[restrict 131072])
{
  int n;
  int c;
  int out_y;
  int out_x;
  #pragma scop
  for (n = 0; n < 32; n++)
  {
    for (c = 0; c < 64; c++)
    {
      for (out_y = 0; out_y < 8; out_y++)
      {
        for (out_x = 0; out_x < 8; out_x++)
        {
          output[(((n * 4096) + (c * 64)) + (out_y * 8)) + out_x] = input[(((n * 16384) + (c * 256)) + (((2 * out_y) + 0) * 16)) + ((2 * out_x) + 0)];
          indices[(((n * 4096) + (c * 64)) + (out_y * 8)) + out_x] = 0;
          indices[(((n * 4096) + (c * 64)) + (out_y * 8)) + out_x] = (input[(((n * 16384) + (c * 256)) + (((2 * out_y) + 0) * 16)) + ((2 * out_x) + 1)] > output[(((n * 4096) + (c * 64)) + (out_y * 8)) + out_x]) ? (1) : (indices[(((n * 4096) + (c * 64)) + (out_y * 8)) + out_x]);
          output[(((n * 4096) + (c * 64)) + (out_y * 8)) + out_x] = (input[(((n * 16384) + (c * 256)) + (((2 * out_y) + 0) * 16)) + ((2 * out_x) + 1)] > output[(((n * 4096) + (c * 64)) + (out_y * 8)) + out_x]) ? (input[(((n * 16384) + (c * 256)) + (((2 * out_y) + 0) * 16)) + ((2 * out_x) + 1)]) : (output[(((n * 4096) + (c * 64)) + (out_y * 8)) + out_x]);
          indices[(((n * 4096) + (c * 64)) + (out_y * 8)) + out_x] = (input[(((n * 16384) + (c * 256)) + (((2 * out_y) + 1) * 16)) + ((2 * out_x) + 0)] > output[(((n * 4096) + (c * 64)) + (out_y * 8)) + out_x]) ? (2) : (indices[(((n * 4096) + (c * 64)) + (out_y * 8)) + out_x]);
          output[(((n * 4096) + (c * 64)) + (out_y * 8)) + out_x] = (input[(((n * 16384) + (c * 256)) + (((2 * out_y) + 1) * 16)) + ((2 * out_x) + 0)] > output[(((n * 4096) + (c * 64)) + (out_y * 8)) + out_x]) ? (input[(((n * 16384) + (c * 256)) + (((2 * out_y) + 1) * 16)) + ((2 * out_x) + 0)]) : (output[(((n * 4096) + (c * 64)) + (out_y * 8)) + out_x]);
          indices[(((n * 4096) + (c * 64)) + (out_y * 8)) + out_x] = (input[(((n * 16384) + (c * 256)) + (((2 * out_y) + 1) * 16)) + ((2 * out_x) + 1)] > output[(((n * 4096) + (c * 64)) + (out_y * 8)) + out_x]) ? (3) : (indices[(((n * 4096) + (c * 64)) + (out_y * 8)) + out_x]);
          output[(((n * 4096) + (c * 64)) + (out_y * 8)) + out_x] = (input[(((n * 16384) + (c * 256)) + (((2 * out_y) + 1) * 16)) + ((2 * out_x) + 1)] > output[(((n * 4096) + (c * 64)) + (out_y * 8)) + out_x]) ? (input[(((n * 16384) + (c * 256)) + (((2 * out_y) + 1) * 16)) + ((2 * out_x) + 1)]) : (output[(((n * 4096) + (c * 64)) + (out_y * 8)) + out_x]);
        }

      }

    }

  }

  #pragma endscop
}


