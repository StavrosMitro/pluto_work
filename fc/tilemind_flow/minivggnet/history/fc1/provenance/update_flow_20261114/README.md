# Update-flow provenance

Τα flow.py, probe.py, frontend.py, input_parser.py και kernel.py αντιστοιχούν στα hashes της παραγωγής. Μετά την παραγωγή, ο input_parser απέκτησε υποστήριξη για τον ίδιο ιδιωτικό marker και ως sibling του εξωτερικότερου loop. Η τελική έκδοση διατηρείται στο input_parser_after_outer_marker_fix.py. Η αλλαγή καλύπτεται από τα τελικά 28 tests και δεν αλλάζει τα normalized inputs των δύο cases. Τα generated C επαληθεύτηκαν ως προς τα native-check hashes.
