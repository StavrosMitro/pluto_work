#!/usr/bin/env python3
"""Relocate only scratch vector register fields in an existing FPGA binary.

No compiler, linker, RTL change, deployment, or board execution. All instruction
addresses, scalar operands, vsetvli, data sections and symbols stay identical.
"""
import hashlib
import json
import shutil
import struct
import subprocess
from pathlib import Path

HERE=Path(__file__).resolve().parent
ROOT=HERE.parent
LLVM=Path('/home/stavros/ara/install/riscv-llvm/bin')
MAP={24:16,28:20}
LMUL=4


def sha(data):return hashlib.sha256(data).hexdigest()


def sections(data):
    assert data[:6]==b'\x7fELF\x02\x01','Expected ELF64 little endian'
    offset=struct.unpack_from('<Q',data,40)[0]
    entry,count,strings=struct.unpack_from('<HHH',data,58)
    assert entry==64
    entries=[struct.unpack_from('<IIQQQQIIQQ',data,offset+i*entry) for i in range(count)]
    names=data[entries[strings][4]:entries[strings][4]+entries[strings][5]]
    return {names[e[0]:].split(b'\x00')[0].decode():e for e in entries}


def symbols(elf):
    out=subprocess.check_output([str(LLVM/'llvm-nm'),'-S',str(elf)],text=True)
    table={}
    for line in out.splitlines():
        fields=line.split()
        if len(fields)==4:table[fields[3]]=(int(fields[0],16),int(fields[1],16))
        elif len(fields)==3:table[fields[2]]=(int(fields[0],16),0)
    return table


def field(word,shift):return (word>>shift)&31


def main():
    records=json.loads((ROOT/'split_p2_measurements/FINAL_STATUS.json').read_text())['rows']
    row=next(r for r in records if r['operation']=='dinput' and r['layer']=='conv2_2'
             and r['bitstream']=='L4_V512' and r['mode']=='store_only')
    assert row['result']=='TIMEOUT' and row['kernel']=='c_n1c4k1_m4_sl'
    binary=ROOT/row['binary'];elf=binary.with_name('check.elf')
    raw=binary.read_bytes();original=elf.read_bytes();assert sha(raw)==row['binary_sha256']
    baseline=HERE/'baseline';baseline.mkdir(exist_ok=True)
    relocated=HERE/'relocated';relocated.mkdir(exist_ok=True)
    shutil.copy2(binary,baseline/'check.fpga.bin');shutil.copy2(elf,baseline/'check.elf')
    table=symbols(elf);start,size=table['compute'];end=start+size
    sec=sections(original);text=sec['.text'];assert text[3]<=start<end<=text[3]+text[5]
    alloc=[s for s in sec.values() if s[2]&2 and s[1]!=8 and s[5]]
    image_base=min(s[3] for s in alloc)
    scratch_old={n for b in MAP for n in range(b,b+LMUL)}
    scratch_new={n for b in MAP.values() for n in range(b,b+LMUL)}
    assert not scratch_old & scratch_new and all(b%LMUL==0 for b in [*MAP,*MAP.values()])
    pc=start;patches=[];used=set();patched=bytearray(original)
    while pc<end:
        pos=text[4]+pc-text[3]
        half=struct.unpack_from('<H',original,pos)[0]
        if half&3!=3:pc+=2;continue
        assert half&31!=31,'Unexpected instruction longer than 32 bits'
        word=struct.unpack_from('<I',original,pos)[0];opcode=word&127
        new=word;allowed=0;kind=None
        if opcode==0x57 and (word>>12)&7!=7:
            assert word>>26==0b001111 and (word>>12)&7==4,'Unexpected vector arithmetic'
            kind='vslidedown.vx'
            for shift in (7,20):
                reg=field(word,shift);used.update(range(reg,reg+LMUL))
                if reg in MAP:
                    new=(new&~(31<<shift))|(MAP[reg]<<shift);allowed|=31<<shift
        elif opcode in (0x07,0x27) and (word>>12)&7==6:
            assert (word>>26)&63==0,'Unexpected non-unit-stride vector memory operation'
            kind='vle32.v' if opcode==0x07 else 'vse32.v'
            reg=field(word,7);used.update(range(reg,reg+LMUL))
            if reg in MAP:
                assert opcode==0x27,'Scratch group unexpectedly used for accumulator initialization'
                new=(new&~(31<<7))|(MAP[reg]<<7);allowed|=31<<7
        if new!=word:
            assert (word^new)&~allowed==0
            assert original[pos:pos+4]==raw[pc-image_base:pc-image_base+4]
            struct.pack_into('<I',patched,pos,new)
            patches.append(dict(pc=hex(pc),elf_offset=pos,binary_offset=pc-image_base,
                                before=hex(word),after=hex(new),allowed_mask=hex(allowed),instruction=kind))
        pc+=4
    assert pc==end and patches
    assert not (used-scratch_old)&scratch_new,'Replacement groups overlap another live vector group'
    target=relocated/'check.elf';target.write_bytes(patched)
    rebuilt=HERE/'original_roundtrip.bin'
    subprocess.run([str(LLVM/'llvm-objcopy'),'-O','binary',str(elf),str(rebuilt)],check=True)
    assert rebuilt.read_bytes()==raw;rebuilt.unlink()
    outbin=relocated/'check.fpga.bin'
    subprocess.run([str(LLVM/'llvm-objcopy'),'-O','binary',str(target),str(outbin)],check=True)
    expected=bytearray(raw)
    for p in patches:struct.pack_into('<I',expected,p['binary_offset'],int(p['after'],16))
    assert outbin.read_bytes()==expected and len(expected)==len(raw)
    assert symbols(target)==table
    assert sections(patched)==sec
    # Reverse the register-field substitutions: recover every original byte.
    reverse=bytearray(patched)
    for p in patches:struct.pack_into('<I',reverse,p['elf_offset'],int(p['before'],16))
    assert reverse==original
    for folder in (baseline,relocated):
        dis=subprocess.check_output([str(LLVM/'llvm-objdump'),'--mattr=+v','-d',str(folder/'check.elf')],text=True)
        (folder/'disassembly.txt').write_text(dis)
    evidence=ROOT/'split_p2_measurements'/row['evidence']
    assert sha(evidence.read_bytes())==row['result_sha256']
    manifest=dict(case=row,original_elf_sha256=sha(original),baseline_binary_sha256=sha(raw),
        relocated_elf_sha256=sha(patched),relocated_binary_sha256=sha(expected),
        vector_group_mapping={'v24-v27':'v16-v19','v28-v31':'v20-v23'},
        used_physical_vector_registers_before=sorted(used),replacement_groups_previously_unused=True,
        compute_start=hex(start),compute_size=size,image_base=hex(image_base),
        identical_symbol_table=True,identical_section_layout=True,identical_nonpatched_bytes=True,
        no_recompile_or_relink=True,patched_instruction_count=len(patches),patches=patches,
        data_symbols={n:dict(address=hex(table[n][0]),bytes=table[n][1]) for n in ('D','FC_STREAM')},
        new_spike_run=False,new_verilator_run=False,new_board_run=False)
    (HERE/'manifest.json').write_text(json.dumps(manifest,indent=2)+'\n')
    print('Verified pair:',len(patches),'instructions patched; addresses/layout and all other bytes identical')


if __name__=='__main__':main()
