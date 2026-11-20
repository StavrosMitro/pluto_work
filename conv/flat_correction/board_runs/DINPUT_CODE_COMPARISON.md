# Παλιό Flat dInput έναντι νέου separate

Ελέγχθηκαν και οι 5 διαφορετικοί dInput kernels της επιλογής (8 ζεύγη layer/bitstream).
Τα original.c είναι byte-identical με τα production sources που δείχνουν τα metadata.

Ολόκληρο το σώμα compute είναι ακριβώς ίδιο μετά από δύο κανονικοποιήσεις:
- Μετονομασία output buffer O → B και συνάρτησης dp_* → compute.
- Προσθήκη memory clobber στις inline asm vsetvli.

Η σύγκριση σώματος διατηρεί loops, bounds, unrolls, εκφράσεις προσπελάσεων,
εντολές RVV, vector registers, MAC order και stores. Δεν αφαιρεί αριθμητικές
εντολές ή αλλάζει τη σειρά τους. Τα κανονικοποιημένα source diffs είναι κενά
και στις πέντε περιπτώσεις.

Στα υπάρχοντα old kernel objects και νέα linked disassemblies η στατική ακολουθία
των σχετικών vector opcodes ταιριάζει και στις πέντε περιπτώσεις:
186 / 54 / 54 / 214 / 390 εντολές αντίστοιχα. Αυτή η σύγκριση opcodes δεν είναι
απόδειξη byte-identical machine code ή ίδιων scalar register allocations/addresses.

## Τι διαφέρει εκτός του υπολογισμού

Το νέο source προσθέτει common.h, αλλάζει τις δηλώσεις arrays σε κοινό συμβόλαιο
και εισάγει run_case() που καλεί compute(); compact_output(). Το παλιό harness
καλούσε τον ίδιο υπολογισμό και μετά ξεχωριστό vectorized compaction.

Το παλιό compact_output χρησιμοποιεί memcpy_vectorized_f32 ανά γραμμή: while
strip loop και vsetvli σε κάθε γραμμή. Το νέο compact_output θέτει μία φορά
vsetvli e32,m8 για όλη τη φάση και κάνει vle32/vse32 ανά γραμμή, χρησιμοποιώντας
v24 αντί v16. Οι 16/32 χρήσιμες τιμές χωρούν στο m8 σε όλα τα επιλεγμένα bitstreams.
Επομένως είναι η ίδια εργασία και η ίδια τεχνική, αλλά διαφορετικός helper κώδικας.

Έχουν επίσης αλλάξει driver, buffer layout/alignment, reference/initialization
και αριθμός datasets. Οι δύο περιπτώσεις μετρούν whole layer (padding + compute +
compaction), αλλά δεν πρόκειται για το ίδιο executable. Η διαφορά έως ~0,3% είναι
παρατήρηση συνολικών κύκλων και όχι απόδειξη ότι όλα τα εκτελούμενα instructions
είναι ίδια ή ότι η διαφορά είναι στατιστικά σημαντική.

Συμπέρασμα: ίδιος υπολογιστικός kernel με μικρές αλλαγές του C/asm συμβολαίου·
διαφορετικό harness και ελαφρώς διαφορετικό vectorized compaction. Δεν μετρήσαμε
scalar compaction έναντι vectorized compaction.

[Machine-readable audit](DINPUT_CODE_COMPARISON.json) · [Audit script](audit_dinput_code.py)
