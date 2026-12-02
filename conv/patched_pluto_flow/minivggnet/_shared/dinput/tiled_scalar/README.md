# Tiled scalar

18 τρέχοντα Pluto kernels: <layout>_<layer>_n<batch>/out.c.
Μόνο το batch χωρίζεται σε cache tiles· οι vector άξονες μένουν ολόκληροι.
Τα tile.sizes και metadata.json καταγράφουν τις επιλογές. Το pluto.log
καταγράφει το schedule του εργαλείου. Τα αρχικά inputs είναι στο ../scalar/.
