#!/usr/bin/env python3
"""Document measured buffer sizes, independently of cache working-set models."""
import hashlib,json
from pathlib import Path
HERE=Path(__file__).resolve().parent;ROOT=HERE.parents[5]
def sha(p):return hashlib.sha256(p.read_bytes()).hexdigest()
def main():
 packed_ready=HERE/'fpga_single_sweep/READY.json';gather_ready=HERE.parent/'direct_gather/fpga_single_sweep/READY.json'
 packed=json.loads(packed_ready.read_text());gather=json.loads(gather_ready.read_text());rows=[]
 for layer in ['conv1_1','conv1_2','conv2_1','conv2_2']:
  base=ROOT/f'conv/patched_pluto_flow/minivggnet/{layer}/dWeights/NCHW/history'
  flow=json.loads((base/'packed_tiled/n32_fp32/flow/result.json').read_text())
  gflow=json.loads((base/'direct_gather/n32_fp32/lut_flow/result.json').read_text())
  meta=json.loads((base/'packed_tiled/n32_fp32/kernels/v1024/metadata.json').read_text())
  c,k,h,w=(flow[x] for x in ['C','K','H','W']);tk,tl,td=(flow['tiles_original'][x] for x in ['k','l','d'])
  mp=16*((tk+15)//16);lp=2*((tl+1)//2)
  a=4*mp*lp;b=4*(lp+1)*td;partial=4*mp*td;scratch=a+b+partial;lut=4*h*w*c*9
  assert scratch==meta['actual_scratch_bytes']
  for name,value in [('packed_A',a),('packed_B_and_guard',b),('partial_output',partial)]:assert flow['footprint_by_array'][name]==value
  sizes={}
  for name,ready in [('packed',packed),('gather',gather)]:
   tasks=[t for t in ready['tasks'] if t['row']['layer']==layer]
   spans={t['elf_audit']['bss_end']-t['elf_audit']['bss_start'] for t in tasks};assert len(spans)==1
   sizes[name]=spans.pop()
   if name=='packed':
    for t in tasks:assert sum(t['elf_audit']['packed_scratch_buffers'].values())==scratch
  delta=sizes['packed']-sizes['gather'];alignment=delta-scratch-32;assert 0<=alignment<1024
  row=dict(layer=layer,C=c,K=k,H=h,W=w,tiles=flow['tiles_original'],packed_A=a,packed_B_with_guard=b,packed_partial=partial,packed_scratch=scratch,gather_offsets=lut,
   algorithm_buffer_delta_without_unused_packed_LUT=scratch-lut,packed_profile_bytes=32,benchmark_alignment_delta=alignment,
   audited_bss_spans=sizes,actual_benchmark_span_delta=delta,packed_cache_model=flow['footprint_bytes'],gather_cache_model=gflow['footprint_bytes'])
  old=base/'im2col_gemm/n32_fp32/e32/rvv.c'
  if old.exists():
   import re
   tn=int(re.search(r'#define DW_TN (\d+)',old.read_text())[1]);ll=tn*h*w;dd=c*9
   old_scratch=4*(k*ll+(ll+1)*dd+k*dd)
   row.update(historical_packed_TN=tn,historical_packed_scratch=old_scratch,new_minus_historical_packed_scratch=scratch-old_scratch)
  rows.append(row)
 data={'units':'bytes; KiB=1024 bytes; MiB=1048576 bytes','packed_ready_sha256':sha(packed_ready),'gather_ready_sha256':sha(gather_ready),'rows':rows}
 (HERE/'memory_accounting.json').write_text(json.dumps(data,indent=2)+'\n')
 lines=['# Packed και direct gather: μνήμη, επαναχρησιμοποίηση και χρόνος','',
 'Υπολογισμός από τα πραγματικά FP32 N32 buffers των τεσσάρων layers και τα επιλεγμένα Pluto/TileMind tiles. Τα bytes επαληθεύτηκαν με τα final ELF audits. Τα ποσά αφορούν data buffers: δεν περιλαμβάνουν executable/code, stack ή γενική χρήση RAM του PS Linux.','',
 '## Η σύντομη απάντηση','',
 'Το packed προσθέτει υλικά panels για dY και im2col(X), μαζί με προσωρινό αποτέλεσμα. Το direct gather αποφεύγει αυτά τα panels αλλά κρατά LUT από uint32 byte offsets. Για τα συγκεκριμένα tiles, τα packed panels είναι μεγαλύτερα από το LUT και στα τέσσερα layers.','',
 '**Χρειάζονται δύο διαφορετικές συγκρίσεις:** στην καθαρή υλοποίηση το packed δεν χρειάζεται LUT, ενώ το σημερινό κοινό benchmark driver το κρατά και στις δύο μεθόδους για ίδιο setup. Δεν αφαιρούμε σιωπηρά αυτό το buffer από τα πραγματικά executables.','',
 '## 1. Απαραίτητα προσωρινά buffers κάθε αλγορίθμου','',
 'Οι dense X/dY, padded X και τελικό dWeights είναι κοινά και δεν διπλομετρώνται ως διαφορά. Το padded X είναι εικόνα με μηδενικό περίγραμμα, όχι πίνακας im2col.','',
 '| Layer | Gather LUT | Packed A (dY) | Packed B + guard | Partial output | Packed σύνολο | Packed − gather |',
 '|---|---:|---:|---:|---:|---:|---:|']
 for r in rows:lines.append('| '+r['layer']+' | '+' | '.join(f"{r[k]:,}" for k in ['gather_offsets','packed_A','packed_B_with_guard','packed_partial','packed_scratch','algorithm_buffer_delta_without_unused_packed_LUT'])+' |')
 lines+=['','Όλα τα ποσά του παραπάνω πίνακα είναι bytes. Το τελευταίο πεδίο είναι το επιπλέον buffer payload του packed **εάν αφαιρεθεί από αυτό το αχρησιμοποίητο LUT**· αυτό δεν έχει γίνει στο σημερινό benchmark. Δεν περιλαμβάνει τα 32 bytes των packed profiling counters ή alignment padding.','',
 '| Layer | Καθαρή διαφορά buffers χωρίς LUT στο packed | Πραγματική διαφορά του σημερινού benchmark |',
 '|---|---:|---:|']
 for r in rows:lines.append(f"| {r['layer']} | +{r['algorithm_buffer_delta_without_unused_packed_LUT']/1048576:.3f} MiB | +{r['actual_benchmark_span_delta']/1048576:.3f} MiB |")
 lines+=['','**Παράδειγμα conv1_2:** gather LUT 1,179,648 bytes (1.125 MiB), packed scratch 1,460,800 bytes (1.393 MiB). Η καθαρή διαφορά είναι 281,152 bytes (0.268 MiB), όχι 1.393 MiB. Στο σημερινό benchmark όμως το packed κρατά επιπλέον και το ίδιο LUT: η ελεγμένη πραγματική διαφορά είναι 1,460,992 bytes (1.393 MiB), μαζί με counters/alignment.','',
 'Οι scratch διαστάσεις είναι: `MP=16*ceil(Tk/16)`, `LP=2*ceil(TL/2)`, `A=4*MP*LP`, `B=4*(LP+1)*TD`, `partial=4*MP*TD`. Το B περιλαμβάνει τον guard row του copied microkernel. Το gather LUT είναι `4*H*W*C*9`. Δεν υπάρχει batch factor N στο LUT: μοιράζεται μεταξύ εικόνων και output channels.','',
 '## 2. Τι δεσμεύουν τα executables που μετρήθηκαν','',
 'Και οι δύο drivers δεσμεύουν dense X, dense dY, padded X, gather_offsets και τελικό dweights. Το packed προσθέτει τα τρία scratch arrays και τέσσερις 64-bit counters. Το expected gradient είναι κοινό read-only oracle.','',
 'Ο παρακάτω πίνακας χρησιμοποιεί ακριβώς το ελεγμένο διάστημα `__bss_start → timer` των ELF audits. Καλύπτει τα παραπάνω global buffers και το alignment τους· δεν ισχυρίζεται ότι είναι όλη η RAM ή κάθε runtime σύμβολο μετά το timer. Το μήκος του διαστήματος είναι ίδιο σε όλα τα υπάρχοντα VLEN/candidates κάθε layer.','',
 '| Layer | Gather BSS span | Packed BSS span | Επιπλέον bytes |',
 '|---|---:|---:|---:|']
 for r in rows:lines.append(f"| {r['layer']} | {r['audited_bss_spans']['gather']:,} | {r['audited_bss_spans']['packed']:,} | +{r['actual_benchmark_span_delta']:,} |")
 lines+=['','Δεν έγινε αλλαγή στους drivers ή στα προηγούμενα αποτελέσματα για αυτή την καταγραφή.','',
 '## 3. Cache working set και δεσμευμένη RAM είναι διαφορετικά μεγέθη','',
 'Το TileMind μοντελοποιεί τα δεδομένα που αναφέρονται μέσα σε ένα tile, όχι όλη τη στατικά δεσμευμένη μνήμη. Το packed μοντέλο περιλαμβάνει source X/dY slabs, A/B panels, partial/final output και guard/padding. Το gather μοντέλο περιλαμβάνει X/dY/output και το σχετικό LUT footprint. Δεν πρόκειται για hardware μέτρηση cache residency ή misses.','',
 '| Layer | Gather μοντέλο bytes/tile | Packed μοντέλο bytes/tile | Budget |',
 '|---|---:|---:|---:|']
 for r in rows:lines.append(f"| {r['layer']} | {r['gather_cache_model']:,} | {r['packed_cache_model']:,} | 2,097,152 |")
 lines+=['','Άρα το packed μπορεί να δεσμεύει περισσότερη συνολική RAM αλλά να έχει παρόμοιο ή μικρότερο μοντελοποιημένο working set, επειδή χρησιμοποιεί διαφορετικά tiles. Το full unused LUT που κρατά ο κοινός packed driver δεν προσπελαύνεται από το packed kernel και δεν προστίθεται ως ενεργό kernel footprint. Το setup του μπορεί παρ’ όλα αυτά να επηρεάσει την αρχική cache κατάσταση· δεν υποθέτουμε cold caches.','',
 '## 4. Γιατί περισσότερη μνήμη μπορεί να δίνει μικρότερο χρόνο','',
 'Το packed δεν εκτελεί το ίδιο indexed gather πριν το GEMM. Στο NCHW packing χρησιμοποιεί συνεχόμενα X loads και strided stores προς B. Το dY πακετάρεται με unit-stride loads/stores. Έπειτα το GEMM χρησιμοποιεί unit-stride loads από τα panels. **Και τα δύο value packings χρεώνονται μέσα στο total**, μαζί με padding, GEMM και combine. Οι offsets-only υπολογισμοί είναι εκτός total, χωρίς packing τιμών πριν το timer.','',
 'Το direct gather φορτώνει offsets και X μέσα στο GEMM, ξανά για κάθε output-row block. Στο συγκεκριμένο conv1_2/V1024 candidate, τα K32 χωρίζονται σε δύο cache tiles K16 και το καθένα σε register blocks 13+3. Έτσι τα ίδια λογικά X features γίνονται gather σε τέσσερα row groups. Το ιστορικό packed materializes B μία φορά ανά panel και το διαβάζει σε δύο microkernel row groups των16. Πρόκειται για λογικές επαναλήψεις προσπελάσεων, όχι για μετρημένα DDR bytes.','',
 'Το νέο tiled packed conv1_2 επιλέγει TD144 αντί για full D288. Με m1/VLEN1024 χρειάζεται 2*ceil(144/32)=10 vector segments αντί για ceil(288/32)=9. Με m1/VLEN4096 χρειάζεται 2*ceil(144/128)=4 αντί για ceil(288/128)=3. Αυτό τεκμηριώνει επιπλέον vector iterations/tails, αλλά δεν απομονώνει όλο το κόστος και δεν εξηγεί από μόνο του τα timeouts των60s.','',
 'Το TileMind ελαχιστοποιεί tile count υπό capacity constraints, όχι μετρημένο execution time. Τα scalar cache tiles μοιράζονται από όλες τις VLEN αρχιτεκτονικές. Για βελτιστοποίηση χρόνου χρειάζεται συνδυασμός cache tiles, SIMD width, LMUL, register-row reuse και tails. Δεν έχει αποδειχθεί ότι η vluxei είναι η αιτία κάθε timeout.','',
 '## 5. Παλιό packed και νέο tiled packed','',
 '| Layer | Παλιό packed scratch | Νέο tiled packed scratch | Διαφορά |','|---|---:|---:|---:|']
 for r in rows:
  if 'historical_packed_scratch' in r:lines.append(f"| {r['layer']} | {r['historical_packed_scratch']:,} | {r['packed_scratch']:,} | {r['new_minus_historical_packed_scratch']:+,} |")
 lines+=['','Τα παλιά TN1/TN2 ήταν ήδη batch blocking. Ο παραπάνω πίνακας συγκρίνει μόνο A/B/partial scratch, χωρίς driver globals/profiling/alignment.','',
 'Πηγές: [machine-readable accounting](memory_accounting.json), [panel kernel](panel_kernel.h), [flow μοντέλο](flow.py), [timing contract](README.md), [actual timing comparison](fpga_single_sweep/board_runs/COMPARISON.md). Οι πλήρεις διαδρομές/hashes των READY και τα ακριβή επιμέρους bytes διατηρούνται στο accounting JSON.']
 (HERE/'MEMORY_AND_PERFORMANCE.md').write_text('\n'.join(lines)+'\n')
 print(json.dumps([{'layer':r['layer'],'algorithm_extra_bytes':r['algorithm_buffer_delta_without_unused_packed_LUT'],'benchmark_extra_bytes':r['actual_benchmark_span_delta']} for r in rows]))
if __name__=='__main__':main()
