# Stride=2: τα slides παραμένουν δυνατά, αλλά αλλάζει το pattern

Καταγραφή συζήτησης: **27/10/2026**. Θεωρητική παρατήρηση για μελλοντικά kernels και παρουσίαση. Δεν υλοποιήθηκε ούτε μετρήθηκε εδώ stride=2 kernel. Τα σημερινά dInput kernels αφορούν3×3, stride1, padding1.

## Forward: παράδειγμα τριών horizontal taps

Για μία input row, dilation1 και output positions που απέχουν stride2, τα vectors των taps είναι:

```text
A0, s=0: [x0, x2, x4, x6, ...]
A1, s=1: [x1, x3, x5, x7, ...]
A2, s=2: [x2, x4, x6, x8, ...]
```

Για ενεργό μήκος vl:

```text
A2 = slide1down(A0, x[2*vl])
```

Το A0 περιέχει τα even στοιχεία και το A1 τα odd. Το s=2 απέχει δύο input θέσεις από το s=0, αλλά **μία θέση μέσα στο even vector**. Γι' αυτό αρκεί slide κατά ένα lane. Το παράδειγμα αναφέρεται σε σχετικό input origin· στο πραγματικό kernel προστίθενται row, channel και strip offsets και εφαρμόζονται τα σωστά padding/tail bounds.

Η σύγκριση είναι:

| Spatial stride | Αρχικά tap vectors / φάσεις | Πρόσθετα slides για3 taps |
|---|---:|---:|
| 1 | 1 contiguous base vector | 2 |
| 2 | 2 base vectors: even και odd | 1 |

Στο stride2 η διατύπωση «δύο βάσεις + ένα slide» **δεν σημαίνει δύο απλά contiguous `vle32` loads**. Κάθε phase vector έχει βήμα2 στην input μνήμη. Χρειάζεται κατάλληλη στρατηγική loads, π.χ. strided προσπέλαση ή φόρτωση/διαχωρισμός των interleaved στοιχείων. Το ακριβές scheduling, register budget και κόστος πρέπει να εξεταστούν στην υλοποίηση.

Γενικότερα, για stride S και dilation1:

```text
T_s[i]     = x[S*i+s]
T_(s+S)[i] = T_s[i+1]
```

Άρα taps με offsets που διαφέρουν κατά S μπορούν να συνδεθούν με slide κατά ένα lane. Τα taps χωρίζονται σε ομάδες με ίδιο υπόλοιπο modulo S. **Το stride=2 δεν απαγορεύει τα slides· το παλιό stride1 pattern «ένα contiguous load + δύο slides» δεν μεταφέρεται αυτούσιο.**

## dInput: διαφορετικό πρόβλημα indexing

Για forward stride2, padding p και original weights F, μια συνεισφορά στο dX[n,c,h,w] είναι:

```text
F[k,c,r,s] * dY[n,k,(h+p-r)/2,(w+p-s)/2]
```

μόνο όταν και τα h+p-r, w+p-s διαιρούνται ακριβώς με2 και οι δείκτες dY είναι εντός ορίων.

Επομένως το dInput έχει even/odd συνθήκες στις spatial θέσεις. Δεν είναι απλώς εφαρμογή του προηγούμενου forward παραδείγματος, ούτε απαιτείται να υλοποιήσουμε πραγματικό zero-inserted dY. Χρειάζεται δικό του lowering που εκμεταλλεύεται τις έγκυρες φάσεις ή αντιμετωπίζει κατάλληλα τις συνθήκες.

Με spatial SIMD, η εγκυρότητα ενός fixed tap μπορεί να εναλλάσσεται μεταξύ lanes. Με channel SIMD σε ένα pixel, η spatial συνθήκη είναι κοινή σε όλα τα channels και μπορεί να αντιμετωπιστεί έξω από το channel-vector σώμα.

## Γιατί αυτό ενισχύει την υπόθεση υπέρ του NHWC

Με channel-contiguous activations και vectorization στα output channels, όλα τα lanes αφορούν το ίδιο pixel:

- Στο forward, vector output axis k, scalar input και vector weights κατά k.
- Στο dInput που χρησιμοποιούμε, vector output axis c, scalar dY και vector weights κατά c.
- Το spatial stride αλλάζει τις spatial διευθύνσεις/έγκυρα taps, χωρίς να αλλάζει τη μεταξύ channels απόσταση μέσα στο pixel.
- Δεν χρειάζονται spatial slides για αυτό το channel vectorization.

Για unit-stride vector weight loads απαιτείται και συμβατό weight layout: π.χ. [r][s][c][k] στο forward και [r][s][k][c] στο dInput. Το NHWC activation layout μόνο του δεν επιβάλλει αυτήν τη διάταξη των weights. Επομένως η σύγκριση με direct scalar-weight broadcast πρέπει να περιλαμβάνει και τυχόν packing κόστος.

Αυτό είναι **αναλυτικό επιχείρημα για να εξετάσουμε channel SIMD στα stride2 layers**, όχι απόδειξη ότι NHWC κερδίζει σε κάθε layer/architecture. Το NCHW έχει επίσης πιθανές υλοποιήσεις με phase splitting και διαφορετικά loads. Αποφασίζουμε από τον συνολικό παραγόμενο κώδικα και τις μετρήσεις, συμπεριλαμβανομένου του απαιτούμενου preparation.

## Διατύπωση για παρουσίαση

> Το stride2 δεν καταργεί το sliding reuse. Για3 horizontal taps, τα s=0 και s=2 ανήκουν στην ίδια even φάση και συνδέονται με ένα slide, ενώ το s=1 απαιτεί την odd φάση. Έτσι το stride1 pattern ενός contiguous load και δύο slides αντικαθίσταται από διαφορετικό load/phase pattern. Το channel SIMD σε NHWC αποφεύγει αυτήν τη spatial δυσκολία, με την προϋπόθεση κατάλληλου weight layout. Η υπεροχή του παραμένει υπόθεση προς μέτρηση.
