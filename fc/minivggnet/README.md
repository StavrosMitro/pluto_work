# MiniVGGNet fully connected

- [FC1: 4096 → 512, batch 32](fc1/INDEX.md)
- [FC2: 512 → 100, batch 32](fc2/INDEX.md)
- [Κοινή γεννήτρια και offline checks](_shared/README.md)
- [191 έτοιμα FPGA run slots και worker](fpga_single_sweep/README.md)

Οι ενεργοί scalar και RVV κώδικες βρίσκονται απευθείας στους δύο layer φακέλους, ανά pass. Οι παλιές implementations αφαιρέθηκαν. Τα αρχικά experiment paths είναι μόνο compatibility symlinks.
