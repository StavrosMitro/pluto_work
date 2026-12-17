static float host_v[32][2048]; static long host_vl;
typedef unsigned char __u_char;
typedef unsigned short int __u_short;
typedef unsigned int __u_int;
typedef unsigned long int __u_long;
typedef signed char __int8_t;
typedef unsigned char __uint8_t;
typedef signed short int __int16_t;
typedef unsigned short int __uint16_t;
typedef signed int __int32_t;
typedef unsigned int __uint32_t;
typedef signed long int __int64_t;
typedef unsigned long int __uint64_t;
typedef __int8_t __int_least8_t;
typedef __uint8_t __uint_least8_t;
typedef __int16_t __int_least16_t;
typedef __uint16_t __uint_least16_t;
typedef __int32_t __int_least32_t;
typedef __uint32_t __uint_least32_t;
typedef __int64_t __int_least64_t;
typedef __uint64_t __uint_least64_t;
typedef long int __quad_t;
typedef unsigned long int __u_quad_t;
typedef long int __intmax_t;
typedef unsigned long int __uintmax_t;
typedef unsigned long int __dev_t;
typedef unsigned int __uid_t;
typedef unsigned int __gid_t;
typedef unsigned long int __ino_t;
typedef unsigned long int __ino64_t;
typedef unsigned int __mode_t;
typedef unsigned long int __nlink_t;
typedef long int __off_t;
typedef long int __off64_t;
typedef int __pid_t;
typedef struct { int __val[2]; } __fsid_t;
typedef long int __clock_t;
typedef unsigned long int __rlim_t;
typedef unsigned long int __rlim64_t;
typedef unsigned int __id_t;
typedef long int __time_t;
typedef unsigned int __useconds_t;
typedef long int __suseconds_t;
typedef long int __suseconds64_t;
typedef int __daddr_t;
typedef int __key_t;
typedef int __clockid_t;
typedef void * __timer_t;
typedef long int __blksize_t;
typedef long int __blkcnt_t;
typedef long int __blkcnt64_t;
typedef unsigned long int __fsblkcnt_t;
typedef unsigned long int __fsblkcnt64_t;
typedef unsigned long int __fsfilcnt_t;
typedef unsigned long int __fsfilcnt64_t;
typedef long int __fsword_t;
typedef long int __ssize_t;
typedef long int __syscall_slong_t;
typedef unsigned long int __syscall_ulong_t;
typedef __off64_t __loff_t;
typedef char *__caddr_t;
typedef long int __intptr_t;
typedef unsigned int __socklen_t;
typedef int __sig_atomic_t;
typedef __int8_t int8_t;
typedef __int16_t int16_t;
typedef __int32_t int32_t;
typedef __int64_t int64_t;
typedef __uint8_t uint8_t;
typedef __uint16_t uint16_t;
typedef __uint32_t uint32_t;
typedef __uint64_t uint64_t;
typedef __int_least8_t int_least8_t;
typedef __int_least16_t int_least16_t;
typedef __int_least32_t int_least32_t;
typedef __int_least64_t int_least64_t;
typedef __uint_least8_t uint_least8_t;
typedef __uint_least16_t uint_least16_t;
typedef __uint_least32_t uint_least32_t;
typedef __uint_least64_t uint_least64_t;
typedef signed char int_fast8_t;
typedef long int int_fast16_t;
typedef long int int_fast32_t;
typedef long int int_fast64_t;
typedef unsigned char uint_fast8_t;
typedef unsigned long int uint_fast16_t;
typedef unsigned long int uint_fast32_t;
typedef unsigned long int uint_fast64_t;
typedef long int intptr_t;
typedef unsigned long int uintptr_t;
typedef __intmax_t intmax_t;
typedef __uintmax_t uintmax_t;
typedef __builtin_va_list __gnuc_va_list;
typedef __gnuc_va_list va_list;
typedef long int ptrdiff_t;
typedef long unsigned int size_t;
typedef int wchar_t;
typedef struct {
  long long __max_align_ll __attribute__((__aligned__(__alignof__(long long))));
  long double __max_align_ld __attribute__((__aligned__(__alignof__(long double))));
} max_align_t;
void _putchar(char character);
int printf(const char *format, ...);
int sprintf_(char *buffer, const char *format, ...);
int snprintf_(char *buffer, size_t count, const char *format, ...);
int vsnprintf_(char *buffer, size_t count, const char *format, va_list va);
int fctprintf(void (*out)(char character, void *arg), void *arg,
              const char *format, ...);
static float src[2 * 64] __attribute__((aligned(64)));
static float dst[2 * 64] __attribute__((aligned(64)));
static float acc[2 * 64] __attribute__((aligned(64)));
static float W[288][64] __attribute__((aligned(64)));
static float X[288][2];
static float want[2 * 64];
static float packed_weights[288 * 64 + 16] __attribute__((aligned(64)));
static float packed_out[2 * 64 + 16] __attribute__((aligned(64)));
static int total_bad;
static float val(int i, int s) { return (float)((i * 7 + s * 3) % 11 - 5); }
static void fill(void)
{
    for (int i = 0; i < 2 * 64; ++i) {
        src[i] = val(i, 1);
        acc[i] = val(i, 2);
    }
    for (int r = 0; r < 288; ++r) {
        for (int i = 0; i < 64; ++i)
            W[r][i] = (float)((r * 7 + i * 3) % 5 - 2);
        X[r][0] = (float)(r % 7 - 3);
        X[r][1] = (float)(r % 5 - 2);
    }
}
static void check(const char *t, int lmul, long vl, int n)
{
    int bad = 0, first = -1;
    for (int i = 0; i < n; ++i)
        if (dst[i] != want[i]) {
            if (first < 0)
                first = i;
            bad++;
        }
    total_bad += bad;
    if (bad)
        printf("%s m%d vl=%d: %d wrong, first at %d: got %d want %d\n", t, lmul, (int)vl, bad, first,
               (int)dst[first], (int)want[first]);
    else
        printf("%s m%d vl=%d: ok\n", t, lmul, (int)vl);
}
static void tests_m1(long n) { long vl; { vl = (n < 64 * 1 ? n : 64 * 1); host_vl = vl; } if (vl != n) { printf("m%d vl=%d: VLMAX too small (vl=%d), skipped\n", 1, (int)n, (int)vl); return; } for (int i = 0; i < 2 * 64; ++i) dst[i] = 1234; { float *ptr=src; for(long j=0;j<host_vl;++j) host_v[8][j]=ptr[j]; } { float *ptr=dst; for(long j=0;j<host_vl;++j) ptr[j]=host_v[8][j]; } for (int i = 0; i < n; ++i) want[i] = src[i]; check("T1 copy", 1, vl, n); for (int i = 0; i < 2 * 64; ++i) dst[i] = 1234; { float *ptr=src; for(long j=0;j<host_vl;++j) host_v[0][j]=ptr[j]; } { float *ptr=src + n; for(long j=0;j<host_vl;++j) host_v[8][j]=ptr[j]; } { float *ptr=dst; for(long j=0;j<host_vl;++j) ptr[j]=host_v[0][j]; } { float *ptr=dst + n; for(long j=0;j<host_vl;++j) ptr[j]=host_v[8][j]; } for (int i = 0; i < 2 * n; ++i) want[i] = src[i]; check("T2 two groups", 1, vl, 2 * n); for (int i = 0; i < 2 * 64; ++i) dst[i] = 1234; { float *ptr=acc; for(long j=0;j<host_vl;++j) host_v[0][j]=ptr[j]; } { float *ptr=W[0]; for(long j=0;j<host_vl;++j) host_v[16][j]=ptr[j]; } { float scalar=X[0][0]; for(long j=0;j<host_vl;++j) host_v[0][j]+=scalar*host_v[16][j]; } { float *ptr=dst; for(long j=0;j<host_vl;++j) ptr[j]=host_v[0][j]; } for (int i = 0; i < n; ++i) want[i] = acc[i] + X[0][0] * W[0][i]; check("T3 fmacc", 1, vl, n); for (int i = 0; i < 2 * 64; ++i) dst[i] = 1234; { float *ptr=acc; for(long j=0;j<host_vl;++j) host_v[0][j]=ptr[j]; } { float *ptr=acc + n; for(long j=0;j<host_vl;++j) host_v[8][j]=ptr[j]; } { float *ptr=W[1]; for(long j=0;j<host_vl;++j) host_v[16][j]=ptr[j]; } { float scalar=X[1][0]; for(long j=0;j<host_vl;++j) host_v[0][j]+=scalar*host_v[16][j]; } { float *ptr=W[2]; for(long j=0;j<host_vl;++j) host_v[24][j]=ptr[j]; } { float scalar=X[1][1]; for(long j=0;j<host_vl;++j) host_v[8][j]+=scalar*host_v[16][j]; } { float scalar=X[2][0]; for(long j=0;j<host_vl;++j) host_v[0][j]+=scalar*host_v[24][j]; } { float scalar=X[2][1]; for(long j=0;j<host_vl;++j) host_v[8][j]+=scalar*host_v[24][j]; } { float *ptr=dst; for(long j=0;j<host_vl;++j) ptr[j]=host_v[0][j]; } { float *ptr=dst + n; for(long j=0;j<host_vl;++j) ptr[j]=host_v[8][j]; } for (int i = 0; i < n; ++i) { want[i] = acc[i] + X[1][0] * W[1][i] + X[2][0] * W[2][i]; want[n + i] = acc[n + i] + X[1][1] * W[1][i] + X[2][1] * W[2][i]; } check("T4 db pattern", 1, vl, 2 * n); for (int i = 0; i < 2 * 64; ++i) dst[i] = 1234; { float *ptr=acc; for(long j=0;j<host_vl;++j) host_v[0][j]=ptr[j]; } for (int r = 0; r < 288; ++r) { { float *ptr=W[r]; for(long j=0;j<host_vl;++j) host_v[16][j]=ptr[j]; } { float scalar=X[r][0]; for(long j=0;j<host_vl;++j) host_v[0][j]+=scalar*host_v[16][j]; } } { float *ptr=dst; for(long j=0;j<host_vl;++j) ptr[j]=host_v[0][j]; } for (int i = 0; i < n; ++i) { float s = acc[i]; for (int r = 0; r < 288; ++r) s += X[r][0] * W[r][i]; want[i] = s; } check("T5 sum", 1, vl, n); }
static void tests_m2(long n) { long vl; { vl = (n < 64 * 2 ? n : 64 * 2); host_vl = vl; } if (vl != n) { printf("m%d vl=%d: VLMAX too small (vl=%d), skipped\n", 2, (int)n, (int)vl); return; } for (int i = 0; i < 2 * 64; ++i) dst[i] = 1234; { float *ptr=src; for(long j=0;j<host_vl;++j) host_v[8][j]=ptr[j]; } { float *ptr=dst; for(long j=0;j<host_vl;++j) ptr[j]=host_v[8][j]; } for (int i = 0; i < n; ++i) want[i] = src[i]; check("T1 copy", 2, vl, n); for (int i = 0; i < 2 * 64; ++i) dst[i] = 1234; { float *ptr=src; for(long j=0;j<host_vl;++j) host_v[0][j]=ptr[j]; } { float *ptr=src + n; for(long j=0;j<host_vl;++j) host_v[8][j]=ptr[j]; } { float *ptr=dst; for(long j=0;j<host_vl;++j) ptr[j]=host_v[0][j]; } { float *ptr=dst + n; for(long j=0;j<host_vl;++j) ptr[j]=host_v[8][j]; } for (int i = 0; i < 2 * n; ++i) want[i] = src[i]; check("T2 two groups", 2, vl, 2 * n); for (int i = 0; i < 2 * 64; ++i) dst[i] = 1234; { float *ptr=acc; for(long j=0;j<host_vl;++j) host_v[0][j]=ptr[j]; } { float *ptr=W[0]; for(long j=0;j<host_vl;++j) host_v[16][j]=ptr[j]; } { float scalar=X[0][0]; for(long j=0;j<host_vl;++j) host_v[0][j]+=scalar*host_v[16][j]; } { float *ptr=dst; for(long j=0;j<host_vl;++j) ptr[j]=host_v[0][j]; } for (int i = 0; i < n; ++i) want[i] = acc[i] + X[0][0] * W[0][i]; check("T3 fmacc", 2, vl, n); for (int i = 0; i < 2 * 64; ++i) dst[i] = 1234; { float *ptr=acc; for(long j=0;j<host_vl;++j) host_v[0][j]=ptr[j]; } { float *ptr=acc + n; for(long j=0;j<host_vl;++j) host_v[8][j]=ptr[j]; } { float *ptr=W[1]; for(long j=0;j<host_vl;++j) host_v[16][j]=ptr[j]; } { float scalar=X[1][0]; for(long j=0;j<host_vl;++j) host_v[0][j]+=scalar*host_v[16][j]; } { float *ptr=W[2]; for(long j=0;j<host_vl;++j) host_v[24][j]=ptr[j]; } { float scalar=X[1][1]; for(long j=0;j<host_vl;++j) host_v[8][j]+=scalar*host_v[16][j]; } { float scalar=X[2][0]; for(long j=0;j<host_vl;++j) host_v[0][j]+=scalar*host_v[24][j]; } { float scalar=X[2][1]; for(long j=0;j<host_vl;++j) host_v[8][j]+=scalar*host_v[24][j]; } { float *ptr=dst; for(long j=0;j<host_vl;++j) ptr[j]=host_v[0][j]; } { float *ptr=dst + n; for(long j=0;j<host_vl;++j) ptr[j]=host_v[8][j]; } for (int i = 0; i < n; ++i) { want[i] = acc[i] + X[1][0] * W[1][i] + X[2][0] * W[2][i]; want[n + i] = acc[n + i] + X[1][1] * W[1][i] + X[2][1] * W[2][i]; } check("T4 db pattern", 2, vl, 2 * n); for (int i = 0; i < 2 * 64; ++i) dst[i] = 1234; { float *ptr=acc; for(long j=0;j<host_vl;++j) host_v[0][j]=ptr[j]; } for (int r = 0; r < 288; ++r) { { float *ptr=W[r]; for(long j=0;j<host_vl;++j) host_v[16][j]=ptr[j]; } { float scalar=X[r][0]; for(long j=0;j<host_vl;++j) host_v[0][j]+=scalar*host_v[16][j]; } } { float *ptr=dst; for(long j=0;j<host_vl;++j) ptr[j]=host_v[0][j]; } for (int i = 0; i < n; ++i) { float s = acc[i]; for (int r = 0; r < 288; ++r) s += X[r][0] * W[r][i]; want[i] = s; } check("T5 sum", 2, vl, n); }
static void tests_m4(long n) { long vl; { vl = (n < 64 * 4 ? n : 64 * 4); host_vl = vl; } if (vl != n) { printf("m%d vl=%d: VLMAX too small (vl=%d), skipped\n", 4, (int)n, (int)vl); return; } for (int i = 0; i < 2 * 64; ++i) dst[i] = 1234; { float *ptr=src; for(long j=0;j<host_vl;++j) host_v[8][j]=ptr[j]; } { float *ptr=dst; for(long j=0;j<host_vl;++j) ptr[j]=host_v[8][j]; } for (int i = 0; i < n; ++i) want[i] = src[i]; check("T1 copy", 4, vl, n); for (int i = 0; i < 2 * 64; ++i) dst[i] = 1234; { float *ptr=src; for(long j=0;j<host_vl;++j) host_v[0][j]=ptr[j]; } { float *ptr=src + n; for(long j=0;j<host_vl;++j) host_v[8][j]=ptr[j]; } { float *ptr=dst; for(long j=0;j<host_vl;++j) ptr[j]=host_v[0][j]; } { float *ptr=dst + n; for(long j=0;j<host_vl;++j) ptr[j]=host_v[8][j]; } for (int i = 0; i < 2 * n; ++i) want[i] = src[i]; check("T2 two groups", 4, vl, 2 * n); for (int i = 0; i < 2 * 64; ++i) dst[i] = 1234; { float *ptr=acc; for(long j=0;j<host_vl;++j) host_v[0][j]=ptr[j]; } { float *ptr=W[0]; for(long j=0;j<host_vl;++j) host_v[16][j]=ptr[j]; } { float scalar=X[0][0]; for(long j=0;j<host_vl;++j) host_v[0][j]+=scalar*host_v[16][j]; } { float *ptr=dst; for(long j=0;j<host_vl;++j) ptr[j]=host_v[0][j]; } for (int i = 0; i < n; ++i) want[i] = acc[i] + X[0][0] * W[0][i]; check("T3 fmacc", 4, vl, n); for (int i = 0; i < 2 * 64; ++i) dst[i] = 1234; { float *ptr=acc; for(long j=0;j<host_vl;++j) host_v[0][j]=ptr[j]; } { float *ptr=acc + n; for(long j=0;j<host_vl;++j) host_v[8][j]=ptr[j]; } { float *ptr=W[1]; for(long j=0;j<host_vl;++j) host_v[16][j]=ptr[j]; } { float scalar=X[1][0]; for(long j=0;j<host_vl;++j) host_v[0][j]+=scalar*host_v[16][j]; } { float *ptr=W[2]; for(long j=0;j<host_vl;++j) host_v[24][j]=ptr[j]; } { float scalar=X[1][1]; for(long j=0;j<host_vl;++j) host_v[8][j]+=scalar*host_v[16][j]; } { float scalar=X[2][0]; for(long j=0;j<host_vl;++j) host_v[0][j]+=scalar*host_v[24][j]; } { float scalar=X[2][1]; for(long j=0;j<host_vl;++j) host_v[8][j]+=scalar*host_v[24][j]; } { float *ptr=dst; for(long j=0;j<host_vl;++j) ptr[j]=host_v[0][j]; } { float *ptr=dst + n; for(long j=0;j<host_vl;++j) ptr[j]=host_v[8][j]; } for (int i = 0; i < n; ++i) { want[i] = acc[i] + X[1][0] * W[1][i] + X[2][0] * W[2][i]; want[n + i] = acc[n + i] + X[1][1] * W[1][i] + X[2][1] * W[2][i]; } check("T4 db pattern", 4, vl, 2 * n); for (int i = 0; i < 2 * 64; ++i) dst[i] = 1234; { float *ptr=acc; for(long j=0;j<host_vl;++j) host_v[0][j]=ptr[j]; } for (int r = 0; r < 288; ++r) { { float *ptr=W[r]; for(long j=0;j<host_vl;++j) host_v[16][j]=ptr[j]; } { float scalar=X[r][0]; for(long j=0;j<host_vl;++j) host_v[0][j]+=scalar*host_v[16][j]; } } { float *ptr=dst; for(long j=0;j<host_vl;++j) ptr[j]=host_v[0][j]; } for (int i = 0; i < n; ++i) { float s = acc[i]; for (int r = 0; r < 288; ++r) s += X[r][0] * W[r][i]; want[i] = s; } check("T5 sum", 4, vl, n); }
static void tests_m8(long n) { long vl; { vl = (n < 64 * 8 ? n : 64 * 8); host_vl = vl; } if (vl != n) { printf("m%d vl=%d: VLMAX too small (vl=%d), skipped\n", 8, (int)n, (int)vl); return; } for (int i = 0; i < 2 * 64; ++i) dst[i] = 1234; { float *ptr=src; for(long j=0;j<host_vl;++j) host_v[8][j]=ptr[j]; } { float *ptr=dst; for(long j=0;j<host_vl;++j) ptr[j]=host_v[8][j]; } for (int i = 0; i < n; ++i) want[i] = src[i]; check("T1 copy", 8, vl, n); for (int i = 0; i < 2 * 64; ++i) dst[i] = 1234; { float *ptr=src; for(long j=0;j<host_vl;++j) host_v[0][j]=ptr[j]; } { float *ptr=src + n; for(long j=0;j<host_vl;++j) host_v[8][j]=ptr[j]; } { float *ptr=dst; for(long j=0;j<host_vl;++j) ptr[j]=host_v[0][j]; } { float *ptr=dst + n; for(long j=0;j<host_vl;++j) ptr[j]=host_v[8][j]; } for (int i = 0; i < 2 * n; ++i) want[i] = src[i]; check("T2 two groups", 8, vl, 2 * n); for (int i = 0; i < 2 * 64; ++i) dst[i] = 1234; { float *ptr=acc; for(long j=0;j<host_vl;++j) host_v[0][j]=ptr[j]; } { float *ptr=W[0]; for(long j=0;j<host_vl;++j) host_v[16][j]=ptr[j]; } { float scalar=X[0][0]; for(long j=0;j<host_vl;++j) host_v[0][j]+=scalar*host_v[16][j]; } { float *ptr=dst; for(long j=0;j<host_vl;++j) ptr[j]=host_v[0][j]; } for (int i = 0; i < n; ++i) want[i] = acc[i] + X[0][0] * W[0][i]; check("T3 fmacc", 8, vl, n); for (int i = 0; i < 2 * 64; ++i) dst[i] = 1234; { float *ptr=acc; for(long j=0;j<host_vl;++j) host_v[0][j]=ptr[j]; } { float *ptr=acc + n; for(long j=0;j<host_vl;++j) host_v[8][j]=ptr[j]; } { float *ptr=W[1]; for(long j=0;j<host_vl;++j) host_v[16][j]=ptr[j]; } { float scalar=X[1][0]; for(long j=0;j<host_vl;++j) host_v[0][j]+=scalar*host_v[16][j]; } { float *ptr=W[2]; for(long j=0;j<host_vl;++j) host_v[24][j]=ptr[j]; } { float scalar=X[1][1]; for(long j=0;j<host_vl;++j) host_v[8][j]+=scalar*host_v[16][j]; } { float scalar=X[2][0]; for(long j=0;j<host_vl;++j) host_v[0][j]+=scalar*host_v[24][j]; } { float scalar=X[2][1]; for(long j=0;j<host_vl;++j) host_v[8][j]+=scalar*host_v[24][j]; } { float *ptr=dst; for(long j=0;j<host_vl;++j) ptr[j]=host_v[0][j]; } { float *ptr=dst + n; for(long j=0;j<host_vl;++j) ptr[j]=host_v[8][j]; } for (int i = 0; i < n; ++i) { want[i] = acc[i] + X[1][0] * W[1][i] + X[2][0] * W[2][i]; want[n + i] = acc[n + i] + X[1][1] * W[1][i] + X[2][1] * W[2][i]; } check("T4 db pattern", 8, vl, 2 * n); for (int i = 0; i < 2 * 64; ++i) dst[i] = 1234; { float *ptr=acc; for(long j=0;j<host_vl;++j) host_v[0][j]=ptr[j]; } for (int r = 0; r < 288; ++r) { { float *ptr=W[r]; for(long j=0;j<host_vl;++j) host_v[16][j]=ptr[j]; } { float scalar=X[r][0]; for(long j=0;j<host_vl;++j) host_v[0][j]+=scalar*host_v[16][j]; } } { float *ptr=dst; for(long j=0;j<host_vl;++j) ptr[j]=host_v[0][j]; } for (int i = 0; i < n; ++i) { float s = acc[i]; for (int r = 0; r < 288; ++r) s += X[r][0] * W[r][i]; want[i] = s; } check("T5 sum", 8, vl, n); }
static uint32_t random_state;
static float random_value(int range)
{
    random_state = random_state * 1664525u + 1013904223u;
    return (float)((int)((random_state >> 8) % (uint32_t)(2 * range + 1)) - range);
}
static void packed_m1(long n, int offset) { long vl; { vl = (n < 64 * 1 ? n : 64 * 1); host_vl = vl; } if (vl != n) return; random_state = 12345; for (int r = 0; r < 288; ++r) { for (int i = 0; i < n; ++i) packed_weights[offset + r * n + i] = random_value(2); X[r][0] = random_value(3); X[r][1] = random_value(3); } for (int i = 0; i < 2 * n; ++i) packed_out[offset + i] = 1234; { float *ptr=acc; for(long j=0;j<host_vl;++j) host_v[0][j]=ptr[j]; } { float *ptr=acc + n; for(long j=0;j<host_vl;++j) host_v[8][j]=ptr[j]; } for (int r = 0; r < 288; r += 2) { { float *ptr=packed_weights + offset + r * n; for(long j=0;j<host_vl;++j) host_v[16][j]=ptr[j]; } { float scalar=X[r][0]; for(long j=0;j<host_vl;++j) host_v[0][j]+=scalar*host_v[16][j]; } { float *ptr=packed_weights + offset + (r+1) * n; for(long j=0;j<host_vl;++j) host_v[24][j]=ptr[j]; } { float scalar=X[r][1]; for(long j=0;j<host_vl;++j) host_v[8][j]+=scalar*host_v[16][j]; } { float scalar=X[r+1][0]; for(long j=0;j<host_vl;++j) host_v[0][j]+=scalar*host_v[24][j]; } { float scalar=X[r+1][1]; for(long j=0;j<host_vl;++j) host_v[8][j]+=scalar*host_v[24][j]; } if (r + 2 == 288 / 2) { { float *ptr=packed_out + offset; for(long j=0;j<host_vl;++j) ptr[j]=host_v[0][j]; } { float *ptr=packed_out + offset + n; for(long j=0;j<host_vl;++j) ptr[j]=host_v[8][j]; } { float *ptr=packed_out + offset; for(long j=0;j<host_vl;++j) host_v[0][j]=ptr[j]; } { float *ptr=packed_out + offset + n; for(long j=0;j<host_vl;++j) host_v[8][j]=ptr[j]; } } } { float *ptr=packed_out + offset; for(long j=0;j<host_vl;++j) ptr[j]=host_v[0][j]; } { float *ptr=packed_out + offset + n; for(long j=0;j<host_vl;++j) ptr[j]=host_v[8][j]; } for (int i = 0; i < n; ++i) { float s0 = acc[i], s1 = acc[n + i]; for (int r = 0; r < 288; ++r) { s0 += X[r][0] * packed_weights[offset + r * n + i]; s1 += X[r][1] * packed_weights[offset + r * n + i]; } want[i] = s0; want[n + i] = s1; dst[i] = packed_out[offset + i]; dst[n + i] = packed_out[offset + n + i]; } printf("T6 setup m%d vl=%d offset_bytes=%d split=%d\n", 1, (int)vl, offset * 4, 288 / 2); check("T6 packed", 1, vl, 2 * n); }
static void packed_m2(long n, int offset) { long vl; { vl = (n < 64 * 2 ? n : 64 * 2); host_vl = vl; } if (vl != n) return; random_state = 12345; for (int r = 0; r < 288; ++r) { for (int i = 0; i < n; ++i) packed_weights[offset + r * n + i] = random_value(2); X[r][0] = random_value(3); X[r][1] = random_value(3); } for (int i = 0; i < 2 * n; ++i) packed_out[offset + i] = 1234; { float *ptr=acc; for(long j=0;j<host_vl;++j) host_v[0][j]=ptr[j]; } { float *ptr=acc + n; for(long j=0;j<host_vl;++j) host_v[8][j]=ptr[j]; } for (int r = 0; r < 288; r += 2) { { float *ptr=packed_weights + offset + r * n; for(long j=0;j<host_vl;++j) host_v[16][j]=ptr[j]; } { float scalar=X[r][0]; for(long j=0;j<host_vl;++j) host_v[0][j]+=scalar*host_v[16][j]; } { float *ptr=packed_weights + offset + (r+1) * n; for(long j=0;j<host_vl;++j) host_v[24][j]=ptr[j]; } { float scalar=X[r][1]; for(long j=0;j<host_vl;++j) host_v[8][j]+=scalar*host_v[16][j]; } { float scalar=X[r+1][0]; for(long j=0;j<host_vl;++j) host_v[0][j]+=scalar*host_v[24][j]; } { float scalar=X[r+1][1]; for(long j=0;j<host_vl;++j) host_v[8][j]+=scalar*host_v[24][j]; } if (r + 2 == 288 / 2) { { float *ptr=packed_out + offset; for(long j=0;j<host_vl;++j) ptr[j]=host_v[0][j]; } { float *ptr=packed_out + offset + n; for(long j=0;j<host_vl;++j) ptr[j]=host_v[8][j]; } { float *ptr=packed_out + offset; for(long j=0;j<host_vl;++j) host_v[0][j]=ptr[j]; } { float *ptr=packed_out + offset + n; for(long j=0;j<host_vl;++j) host_v[8][j]=ptr[j]; } } } { float *ptr=packed_out + offset; for(long j=0;j<host_vl;++j) ptr[j]=host_v[0][j]; } { float *ptr=packed_out + offset + n; for(long j=0;j<host_vl;++j) ptr[j]=host_v[8][j]; } for (int i = 0; i < n; ++i) { float s0 = acc[i], s1 = acc[n + i]; for (int r = 0; r < 288; ++r) { s0 += X[r][0] * packed_weights[offset + r * n + i]; s1 += X[r][1] * packed_weights[offset + r * n + i]; } want[i] = s0; want[n + i] = s1; dst[i] = packed_out[offset + i]; dst[n + i] = packed_out[offset + n + i]; } printf("T6 setup m%d vl=%d offset_bytes=%d split=%d\n", 2, (int)vl, offset * 4, 288 / 2); check("T6 packed", 2, vl, 2 * n); }
static void packed_m4(long n, int offset) { long vl; { vl = (n < 64 * 4 ? n : 64 * 4); host_vl = vl; } if (vl != n) return; random_state = 12345; for (int r = 0; r < 288; ++r) { for (int i = 0; i < n; ++i) packed_weights[offset + r * n + i] = random_value(2); X[r][0] = random_value(3); X[r][1] = random_value(3); } for (int i = 0; i < 2 * n; ++i) packed_out[offset + i] = 1234; { float *ptr=acc; for(long j=0;j<host_vl;++j) host_v[0][j]=ptr[j]; } { float *ptr=acc + n; for(long j=0;j<host_vl;++j) host_v[8][j]=ptr[j]; } for (int r = 0; r < 288; r += 2) { { float *ptr=packed_weights + offset + r * n; for(long j=0;j<host_vl;++j) host_v[16][j]=ptr[j]; } { float scalar=X[r][0]; for(long j=0;j<host_vl;++j) host_v[0][j]+=scalar*host_v[16][j]; } { float *ptr=packed_weights + offset + (r+1) * n; for(long j=0;j<host_vl;++j) host_v[24][j]=ptr[j]; } { float scalar=X[r][1]; for(long j=0;j<host_vl;++j) host_v[8][j]+=scalar*host_v[16][j]; } { float scalar=X[r+1][0]; for(long j=0;j<host_vl;++j) host_v[0][j]+=scalar*host_v[24][j]; } { float scalar=X[r+1][1]; for(long j=0;j<host_vl;++j) host_v[8][j]+=scalar*host_v[24][j]; } if (r + 2 == 288 / 2) { { float *ptr=packed_out + offset; for(long j=0;j<host_vl;++j) ptr[j]=host_v[0][j]; } { float *ptr=packed_out + offset + n; for(long j=0;j<host_vl;++j) ptr[j]=host_v[8][j]; } { float *ptr=packed_out + offset; for(long j=0;j<host_vl;++j) host_v[0][j]=ptr[j]; } { float *ptr=packed_out + offset + n; for(long j=0;j<host_vl;++j) host_v[8][j]=ptr[j]; } } } { float *ptr=packed_out + offset; for(long j=0;j<host_vl;++j) ptr[j]=host_v[0][j]; } { float *ptr=packed_out + offset + n; for(long j=0;j<host_vl;++j) ptr[j]=host_v[8][j]; } for (int i = 0; i < n; ++i) { float s0 = acc[i], s1 = acc[n + i]; for (int r = 0; r < 288; ++r) { s0 += X[r][0] * packed_weights[offset + r * n + i]; s1 += X[r][1] * packed_weights[offset + r * n + i]; } want[i] = s0; want[n + i] = s1; dst[i] = packed_out[offset + i]; dst[n + i] = packed_out[offset + n + i]; } printf("T6 setup m%d vl=%d offset_bytes=%d split=%d\n", 4, (int)vl, offset * 4, 288 / 2); check("T6 packed", 4, vl, 2 * n); }
static void packed_m8(long n, int offset) { long vl; { vl = (n < 64 * 8 ? n : 64 * 8); host_vl = vl; } if (vl != n) return; random_state = 12345; for (int r = 0; r < 288; ++r) { for (int i = 0; i < n; ++i) packed_weights[offset + r * n + i] = random_value(2); X[r][0] = random_value(3); X[r][1] = random_value(3); } for (int i = 0; i < 2 * n; ++i) packed_out[offset + i] = 1234; { float *ptr=acc; for(long j=0;j<host_vl;++j) host_v[0][j]=ptr[j]; } { float *ptr=acc + n; for(long j=0;j<host_vl;++j) host_v[8][j]=ptr[j]; } for (int r = 0; r < 288; r += 2) { { float *ptr=packed_weights + offset + r * n; for(long j=0;j<host_vl;++j) host_v[16][j]=ptr[j]; } { float scalar=X[r][0]; for(long j=0;j<host_vl;++j) host_v[0][j]+=scalar*host_v[16][j]; } { float *ptr=packed_weights + offset + (r+1) * n; for(long j=0;j<host_vl;++j) host_v[24][j]=ptr[j]; } { float scalar=X[r][1]; for(long j=0;j<host_vl;++j) host_v[8][j]+=scalar*host_v[16][j]; } { float scalar=X[r+1][0]; for(long j=0;j<host_vl;++j) host_v[0][j]+=scalar*host_v[24][j]; } { float scalar=X[r+1][1]; for(long j=0;j<host_vl;++j) host_v[8][j]+=scalar*host_v[24][j]; } if (r + 2 == 288 / 2) { { float *ptr=packed_out + offset; for(long j=0;j<host_vl;++j) ptr[j]=host_v[0][j]; } { float *ptr=packed_out + offset + n; for(long j=0;j<host_vl;++j) ptr[j]=host_v[8][j]; } { float *ptr=packed_out + offset; for(long j=0;j<host_vl;++j) host_v[0][j]=ptr[j]; } { float *ptr=packed_out + offset + n; for(long j=0;j<host_vl;++j) host_v[8][j]=ptr[j]; } } } { float *ptr=packed_out + offset; for(long j=0;j<host_vl;++j) ptr[j]=host_v[0][j]; } { float *ptr=packed_out + offset + n; for(long j=0;j<host_vl;++j) ptr[j]=host_v[8][j]; } for (int i = 0; i < n; ++i) { float s0 = acc[i], s1 = acc[n + i]; for (int r = 0; r < 288; ++r) { s0 += X[r][0] * packed_weights[offset + r * n + i]; s1 += X[r][1] * packed_weights[offset + r * n + i]; } want[i] = s0; want[n + i] = s1; dst[i] = packed_out[offset + i]; dst[n + i] = packed_out[offset + n + i]; } printf("T6 setup m%d vl=%d offset_bytes=%d split=%d\n", 8, (int)vl, offset * 4, 288 / 2); check("T6 packed", 8, vl, 2 * n); }
int main(void)
{
    long vlmax;
    { vlmax = 64 * 1; host_vl = vlmax; }
    printf("\n== NCHWc diagnosis, VLEN=%d ==\n", (int)(vlmax * 32));
    fill();
    for (long n = 8; n <= 64; n *= 2) {
        tests_m1(n);
        tests_m2(n);
        tests_m4(n);
        tests_m8(n);
        for (int offset = 0; offset <= 12; offset += 4) {
            packed_m1(n, offset);
            packed_m2(n, offset);
            packed_m4(n, offset);
            packed_m8(n, offset);
        }
    }
    printf("== diagnosis done, %d wrong elements in total ==\n", total_bad);
    return total_bad ? 1 : 0;
}
