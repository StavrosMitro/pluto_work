void mp_pool1_nchw_to_nhwc_batch32(const float input[restrict 1048576], float output[restrict 262144], int indices[restrict 262144])
{
  int n;
  int c;
  int out_y;
  int out_x;
  #pragma scop
  for (n = 0; n < 32; n++)
  {
    for (out_y = 0; out_y < 16; out_y++)
    {
      for (out_x = 0; out_x < 16; out_x++)
      {
        for (c = 0; c < 32; c++)
        {
          output[((n * 8192) + (((out_y * 16) + out_x) * 32)) + c] = input[(((n * 32768) + (c * 1024)) + (((2 * out_y) + 0) * 32)) + ((2 * out_x) + 0)];
          indices[((n * 8192) + (((out_y * 16) + out_x) * 32)) + c] = 0;
          indices[((n * 8192) + (((out_y * 16) + out_x) * 32)) + c] = (input[(((n * 32768) + (c * 1024)) + (((2 * out_y) + 0) * 32)) + ((2 * out_x) + 1)] > output[((n * 8192) + (((out_y * 16) + out_x) * 32)) + c]) ? (1) : (indices[((n * 8192) + (((out_y * 16) + out_x) * 32)) + c]);
          output[((n * 8192) + (((out_y * 16) + out_x) * 32)) + c] = (input[(((n * 32768) + (c * 1024)) + (((2 * out_y) + 0) * 32)) + ((2 * out_x) + 1)] > output[((n * 8192) + (((out_y * 16) + out_x) * 32)) + c]) ? (input[(((n * 32768) + (c * 1024)) + (((2 * out_y) + 0) * 32)) + ((2 * out_x) + 1)]) : (output[((n * 8192) + (((out_y * 16) + out_x) * 32)) + c]);
          indices[((n * 8192) + (((out_y * 16) + out_x) * 32)) + c] = (input[(((n * 32768) + (c * 1024)) + (((2 * out_y) + 1) * 32)) + ((2 * out_x) + 0)] > output[((n * 8192) + (((out_y * 16) + out_x) * 32)) + c]) ? (2) : (indices[((n * 8192) + (((out_y * 16) + out_x) * 32)) + c]);
          output[((n * 8192) + (((out_y * 16) + out_x) * 32)) + c] = (input[(((n * 32768) + (c * 1024)) + (((2 * out_y) + 1) * 32)) + ((2 * out_x) + 0)] > output[((n * 8192) + (((out_y * 16) + out_x) * 32)) + c]) ? (input[(((n * 32768) + (c * 1024)) + (((2 * out_y) + 1) * 32)) + ((2 * out_x) + 0)]) : (output[((n * 8192) + (((out_y * 16) + out_x) * 32)) + c]);
          indices[((n * 8192) + (((out_y * 16) + out_x) * 32)) + c] = (input[(((n * 32768) + (c * 1024)) + (((2 * out_y) + 1) * 32)) + ((2 * out_x) + 1)] > output[((n * 8192) + (((out_y * 16) + out_x) * 32)) + c]) ? (3) : (indices[((n * 8192) + (((out_y * 16) + out_x) * 32)) + c]);
          output[((n * 8192) + (((out_y * 16) + out_x) * 32)) + c] = (input[(((n * 32768) + (c * 1024)) + (((2 * out_y) + 1) * 32)) + ((2 * out_x) + 1)] > output[((n * 8192) + (((out_y * 16) + out_x) * 32)) + c]) ? (input[(((n * 32768) + (c * 1024)) + (((2 * out_y) + 1) * 32)) + ((2 * out_x) + 1)]) : (output[((n * 8192) + (((out_y * 16) + out_x) * 32)) + c]);
        }

      }

    }

  }

  #pragma endscop
}


