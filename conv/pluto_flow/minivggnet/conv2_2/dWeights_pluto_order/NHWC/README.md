# conv2_2 · dWeights · Pluto order · NHWC

FP32, batch 32, pre-padded `I[32][18][18][64]`, `dO[32][16][16][64]` και έξοδος `dW[3][3][64][64]` σε RSCK. Ο Pluto με `--nofuse` αναπαρήγαγε το δοσμένο `tiled.c` και το CLooG byte προς byte. [scalar.c](scalar.c) · [tiled.c](tiled.c) · [Εντολή Pluto](pluto_command.txt) · [Tiling και fusion](PLUTO_TILING_FUSION.md)

Το `simple.c` ακολουθεί τον άξονα `k` που σήμανε ο Pluto, με `avl = 64` και δυναμικό strip-mining `e32,m4`. Το zero pass γράφει το `dW` με `vmv.v.i` και `vse32.v`. Στον MAC, το `dO` φορτώνεται ως vector, το `I` περνά ως scalar, και το partial `dW` κρατιέται στο `v0` για όλο το reduction tile. [simple.c](simple.c)

Ο έλεγχος συγκρίνει bitwise όλα τα στοιχεία του `dW`. Η scalar αναφορά χτίζεται με `-DdWeights_NHWC=reference`, `-fcommon` και `-ffp-contract=fast`. Τα `scalar.c` και `tiled.c` συμφώνησαν στον host σε τρία datasets. Το `simple.c` συμφώνησε bitwise με τη scalar αναφορά στο πρώτο dataset στο Spike με VLEN 256. Το link με το FPGA harness πέρασε. Το padding του `I` χρονομετριέται χωριστά και το `dO` περνά dense στον kernel. Το `counter` κρατά τον χρόνο του kernel και το `total` καλύπτει και τις δύο φάσεις. [Harness](harness/check.c) · [Κατάσταση FPGA](measurements.csv)
