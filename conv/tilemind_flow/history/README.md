# conv/history

Ιστορικό: δεν χρησιμοποιείται από τη ροή, κρατιέται για την προέλευση των μετρήσεων.

- `tilemind_prepared_20261113/`: η προετοιμασία των 3.808 εκτελέσεων TileMind (conv1_1/conv2_1).
  Το `runs.csv` συνδέει κάθε ID, case, bitstream και παραλλαγή με το sha256 της πηγής. Από εκεί
  επαληθεύτηκαν τα `rvv/SOURCES.csv` των κελιών. Τα `driver.c` μεταφέρθηκαν στο
  `conv/minivggnet/<layer>/<pass>/<layout>/harness/` και το runtime στο `tools/fpga/runtime/`.
