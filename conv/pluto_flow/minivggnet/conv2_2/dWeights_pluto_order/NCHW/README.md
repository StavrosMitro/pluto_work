# conv2_2 · dWeights · Pluto order · NCHW

FP32, batch 32, pre-padded `I[32][64][18][18]`, `dO[32][64][16][16]` και έξοδος `dW[64][64][3][3]` σε KCRS. Ο Pluto με `--nofuse` αναπαρήγαγε το δοσμένο `tiled.c` και το CLooG byte προς byte. [scalar.c](scalar.c) · [tiled.c](tiled.c) · [Εντολή Pluto](pluto_command.txt) · [Tiling και fusion](PLUTO_TILING_FUSION.md)

Το `simple.c` ακολουθεί τον άξονα `s` που σήμανε ο Pluto, με `avl = 3` και δυναμικό strip-mining `e32,m4`. Το zero pass γράφει το `dW` με `vmv.v.i` και `vse32.v`. Στον MAC, κάθε lane αντιστοιχεί σε βάρος διαφορετικού `s`. Το `I` φορτώνεται ως vector, το `dO` περνά ως scalar, και το partial `dW` κρατιέται στο `v0` για όλο το reduction tile. [simple.c](simple.c)

Ο έλεγχος συγκρίνει bitwise όλα τα στοιχεία του `dW`. Η scalar αναφορά χτίζεται με `-DdWeights_NCHW=reference`, `-fcommon` και `-ffp-contract=fast`. Τα `scalar.c` και `tiled.c` συμφώνησαν στον host σε τρία datasets. Το `simple.c` συμφώνησε bitwise με τη scalar αναφορά στο πρώτο dataset στο Spike με VLEN 256. Το link με το FPGA harness πέρασε. Το padding του `I` χρονομετριέται χωριστά και το `dO` περνά dense στον kernel. Το `counter` κρατά τον χρόνο του kernel και το `total` καλύπτει και τις δύο φάσεις. [Harness](harness/check.c) · [Κατάσταση FPGA](measurements.csv)
