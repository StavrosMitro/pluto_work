# Εκτέλεση στο ZCU102 από τον coroni

[docs](INDEX.md) · Γράφτηκε 2026-12-01, την ημέρα που το board συνδέθηκε στον coroni.

Δοκιμάστηκε εκείνη την ημέρα από τον coroni, χωρίς sudo: προγραμματισμός FPGA, φόρτωση binary από την SD,
εκτέλεση και ανάγνωση αποτελέσματος (3/3 PASS, §7). Ό,τι δεν έχει δοκιμαστεί γράφεται στο §10.

## 1. Τι αλλάζει σε σχέση με το laptop

| | Laptop | coroni |
|---|---|---|
| Vivado | `/tools/Xilinx/Vivado_Lab/2021.1/bin/vivado_lab` | `/opt/Xilinx/Vivado/2021.1/bin/vivado` |
| `hw_server` | `/tools/Xilinx/Vivado_Lab/2021.1/bin/` | `/opt/Xilinx/Vivado/2021.1/bin/` |
| `xsdb` | `/tools/Xilinx/Vivado_Lab/2021.1/bin/` | `/opt/Xilinx/Vitis/2021.1/bin/` |
| **`cs_server`** | τρέχει κανονικά | **δεν δουλεύει, μένει κλειστός (§2)** |
| Bitstreams | `artifacts/conv/fpga/bitstreams/` | `~/cheshire_soc/bitstream_archive/` |
| Θύρα κονσόλας | αλλάζει αριθμό | `/dev/serial/by-id/*CP2108*if00-port0` |
| SD | έβγαινε με το χέρι | μένει πάντα μέσα στο board |
| Προσωρινά αρχεία | `/tmp` | `~/fpga_test` (το `/tmp` είναι κοινό) |
| Python | 3.9+ | 3.6 και 3.8: δεν αρκούν για τα scripts του workspace |
| sudo | υπάρχει | δεν υπάρχει και δεν χρειάζεται |

## 2. Η βασική διαφορά: `cs_server`

Το Vivado του coroni έχει το patch `AR76780`, ο `cs_server` όχι. Το `connect_hw_server` αποτυγχάνει με ένα από τα δύο:

```
ERROR: Cannot start server on port 3042: already in use.
ERROR: [Labtools 27-3733] ... Vivado<->cs_server version mismatch, cs_server: [2021.1], Vivado: [2021.1_AR76780].
```

Το πρώτο βγαίνει αν έχεις ανοίξει εσύ `cs_server`, το δεύτερο αν τον ανοίξει το Vivado. Λύση, χωρίς sudo:

1. Δεν ανοίγουμε `cs_server`.
2. Το `prog.tcl` αρχίζει με `set_param labtools.enable_cs_server 0`.

Για τον προγραμματισμό αρκεί ο `hw_server`. Γι' αυτό **δεν** χρησιμοποιούμε εδώ το `tools/fpga/ensure_xilinx_servers.py`,
που ανοίγει και τους δύο.

## 3. Δικαιώματα (έχουν γίνει)

| Συσκευή | Πώς ανοίγει χωρίς sudo |
|---|---|
| JTAG, Digilent `0403:6014`, serial `210308AAFB14` | Xilinx udev rules, mode `crw-rw-rw-` |
| UART, CP2108 `10c4:ea71` | ο `smitropoulos` είναι στο group `dialout` |

Έλεγχος:

```bash
ssh -A coroni
id -nG | grep -w dialout
lsusb | grep -E '10c4:ea71|0403:6014'      # 2 γραμμές
ls -l /dev/serial/by-id/
```

Το JTAG εμφανίζεται κι αυτό ως `ttyUSB` (την 1/12 ήταν το `ttyUSB4`). Δεν είναι κονσόλα, δεν το ανοίγουμε με `screen`.

## 4. Κονσόλα

```bash
mkdir -p ~/fpga_test && cd ~/fpga_test
screen -ls                                  # υπάρχει ήδη session;
screen -r board                             # ναι: μπες σε αυτή
screen -S board /dev/serial/by-id/*CP2108*if00-port0 115200    # όχι: άνοιξε νέα
```

Enter: πρέπει να βγει `/ #`. Τη session της 1/12 (`36487.pts-2.coroni`) τη μετονομάζεις μία φορά:

```bash
screen -S 36487.pts-2.coroni -X sessionname board
```

| Πλήκτρα | Τι κάνουν |
|---|---|
| `Ctrl-A d` | βγαίνεις, η session μένει ανοιχτή |
| `Ctrl-A k`, `y` | κλείνει η session και ελευθερώνεται η θύρα |
| `Ctrl-A q` | στέλνει XON, αν η οθόνη έχει παγώσει |

- **Ποτέ `exit` στο `/ #`**: χάνεται η κονσόλα και θέλει reboot το board.
- **Πριν από reboot ή power-cycle**: `umount /mnt/sd`, αλλιώς μπορεί να χαλάσει το FAT της SD.

## 5. Προγραμματισμός FPGA

**Στο board**, πρώτα ο CVA6 σε reset:

```sh
[ -d /sys/class/gpio/gpio412 ] || echo 412 > /sys/class/gpio/export
echo high > /sys/class/gpio/gpio412/direction
cat /sys/class/gpio/gpio412/direction /sys/class/gpio/gpio412/value     # out, 1
```

**Στον coroni**, ο `hw_server` (μία φορά, και ξανά μετά από reboot του coroni):

```bash
cd ~/fpga_test
setsid nohup /opt/Xilinx/Vivado/2021.1/bin/hw_server -s tcp:127.0.0.1:3121 > hw_server.log 2>&1 < /dev/null &
sleep 5; ss -ltn | grep 3121
```

Το `127.0.0.1` κρατά τη θύρα κλειστή προς το δίκτυο.

Το `~/fpga_test/prog.tcl` υπάρχει ήδη. Αν χαθεί:

```bash
cat > ~/fpga_test/prog.tcl <<'EOF'
set_param labtools.enable_cs_server 0
open_hw_manager
connect_hw_server -url 127.0.0.1:3121
set t [lindex [get_hw_targets] 0]
puts "TARGET $t"
open_hw_target $t
set_property PARAM.FREQUENCY 15000000 $t
set d [get_hw_devices xczu9_0]
current_hw_device $d
set_property PROGRAM.FILE {/home/smitropoulos/cheshire_soc/bitstream_archive/cheshire_top_xilinx_L4_V2048_LLC2M_FPUS_DMA1_AXI128_noAtomics_noDbg_allfixes_20261015.bit} $d
program_hw_devices $d
puts "PROGRAM_DONE"
close_hw_target
disconnect_hw_server
exit
EOF
```

Προγραμματισμός (περίπου 40 s):

```bash
cd ~/fpga_test
/opt/Xilinx/Vivado/2021.1/bin/vivado -mode batch -source prog.tcl -nojournal -log program.log > program.out 2>&1
grep -E 'TARGET|End of startup|PROGRAM_DONE|ERROR' program.out
```

Σωστό αποτέλεσμα:

```
TARGET 127.0.0.1:3121/xilinx_tcf/Digilent/210308AAFB14
INFO: [Labtools 27-3164] End of startup status: HIGH
PROGRAM_DONE
```

Για άλλο bitstream αλλάζει μόνο η γραμμή `PROGRAM.FILE`. Διαθέσιμα (LLC 2 MiB, FPUS, χωρίς probes):

```bash
ls ~/cheshire_soc/bitstream_archive/*LLC2M_FPUS*.bit | grep -v probes
```

Το binary πρέπει να είναι χτισμένο για το ίδιο VLEN και FPU με το bitstream.

## 6. Εκτέλεση

**Στο board:**

```sh
mkdir -p /mnt/sd; mountpoint -q /mnt/sd || mount -t vfat /dev/mmcblk0p1 /mnt/sd
B=/mnt/sd/conv/fc_single_current/study.bin
md5sum $B
sh /mnt/sd/conv/k4_app_prep_aligned.sh $B      # LOAD_EXIT=0, K4_APP_PREP_DONE
devmem 0x50000050 32 0                         # καθαρίζει το trap flag
sh /mnt/sd/k4_app_poll.sh 8                    # ξεκινά τον CVA6, timeout 8 s
echo 1 > /sys/class/gpio/gpio412/value         # πάλι σε reset
/mnt/sd/conv/condump                           # αποτέλεσμα
```

- Για άλλο binary αλλάζει το `B` και, αν αργεί, το timeout του `k4_app_poll.sh`.
- Νέα εκτέλεση του ίδιου binary: ξανά από το `k4_app_prep_aligned.sh`, χωρίς νέο προγραμματισμό.
- Το `condump` μετά το reset, όχι όσο τρέχει ο CVA6.

**Για να κρατήσεις τα νούμερα σε αρχείο**, στον coroni πριν από την εκτέλεση:

```bash
screen -S board -X logfile ~/fpga_test/console.log
screen -S board -X logfile flush 1
screen -S board -X log on
# ... εκτέλεση ...
screen -S board -X log off
grep -aE 'RESULT|CHECK' ~/fpga_test/console.log
```

**Χωρίς να μπεις στη session**, με το `~/fpga_test/b.py` (session, timeout σε s, εντολή του board):

```bash
cd ~/fpga_test
python3 b.py board 15 'uname -r'
python3 b.py board 60 'sh /mnt/sd/k4_app_poll.sh 8; echo 1 > /sys/class/gpio/gpio412/value; /mnt/sd/conv/condump'
```

Στέλνει την εντολή, περιμένει να τελειώσει και τυπώνει την έξοδο. Κρατά και log στο `console.log`.
Όσο τρέχει, δεν πληκτρολογούμε στη session.

## 7. Γνωστό σωστό τεστ

Bitstream `L4_V2048_LLC2M_FPUS_..._20261015`, `study.bin` με md5 `ad9d4c3ff236f3a15e51b585ff725881`
(FC1 dInput, `m1_uk3_uvi1_uj2_db`):

| Run | Κύκλοι | `bad` | Αποτέλεσμα |
|---|---:|---:|---|
| Laptop, 2026-11-18 | 23.708.961 | 0 / 131.072 | PASS |
| coroni 1, 2026-12-01 | 23.739.970 | 0 / 131.072 | PASS |
| coroni 2 | 23.699.252 | 0 / 131.072 | PASS |
| coroni 3 | 23.708.424 | 0 / 131.072 | PASS |

```
DONE after 3s, exit code = 0x00000000
RESULT kernel=0 data=0 total=23708424 outputs=131072 bad=0
CHECK PASS
```

Κρίσιμα είναι τα `bad=0` και `CHECK PASS`. Οι κύκλοι διαφέρουν λίγο: 0,17% ανάμεσα στα τρία runs.
Αν το md5 διαφέρει, το αρχείο στην SD έχει αντικατασταθεί και τα νούμερα δεν συγκρίνονται.

## 8. Τέλος

**Στο board:**

```sh
echo 1 > /sys/class/gpio/gpio412/value; sync; umount /mnt/sd
```

**Στον coroni** (`Ctrl-A d` πρώτα):

```bash
pkill -u $USER -x hw_server
```

## 9. Προβλήματα

| Σύμπτωμα | Αιτία και λύση |
|---|---|
| `[screen is terminating]` | Άλλη, detached session κρατά τη θύρα: `screen -ls`, μετά `screen -r` |
| `Permission denied` στη θύρα | Παλιό login χωρίς `dialout`: logout/login, κλείσε παλιά `screen`/`tmux` |
| `port 3042: already in use` ή `version mismatch` | `cs_server`: §2. Κλείσιμο δικού σου: `pkill -u $USER -x cs_server` |
| Κενό `TARGET` | JTAG εκτός USB (`lsusb`), ή `hw_server` άλλου χρήστη στη 3121 |
| Κενή κονσόλα | `Ctrl-A q`, μετά έλεγχος ότι είναι το `if00` |
| `still running/hung` | `gpio412` δεν είναι `out`, ή το FPGA δεν προγραμματίστηκε |
| Όλα μηδέν μετά από reboot του board | Το FPGA και το `gpio412` μηδενίζονται: ξανά από §5 |
| `Volume was not properly unmounted` | Το board έσβησε με την SD mounted. Εμφανίστηκε την 1/12: εκκρεμεί `fsck.vfat` και backup |
| `pkill -f ...` μέσα από `ssh coroni '...'` κόβει τη σύνδεση | Ταιριάζει με το ίδιο το shell: `pkill -x` με το όνομα της διεργασίας |

## 10. Δεν έχει δοκιμαστεί ακόμη

- Ανέβασμα **νέου** binary από τον coroni (`board.py deploy`, `deploy_uart_jtag.py`): τα scripts έχουν τα paths του
  laptop και θέλουν Python 3.9+. Μέχρι τότε τρέχουν μόνο όσα υπάρχουν ήδη στην SD.
- ILA (bitstreams `probes-llc`) με κλειστό `cs_server`.
- Άλλα bitstreams εκτός από το L4_V2048 του §7.
- Η μετονομασία και το άνοιγμα νέας session με όνομα `board` (§4): το τεστ έγινε στη `36487.pts-2.coroni`.

Διευθύνσεις μνήμης, trap flag και λεπτομέρειες του board: [conv/run_in_Fpga.md](conv/run_in_Fpga.md)
(στον coroni: `~/cheshire_soc/FPGA_TERMINAL_CHEATSHEET.md`). Εκεί το «reprogram πριν από κάθε run» και η μεταφορά
της SD είναι παλιά.
