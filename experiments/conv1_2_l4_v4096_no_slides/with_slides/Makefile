ARA_ROOT ?= $(HOME)/ara
LLVM ?= $(ARA_ROOT)/install/riscv-llvm
SYSROOT ?= $(LLVM)/riscv64-unknown-elf
BUILTINS ?= $(ARA_ROOT)/install/riscv-llvm-fp16only-rt/lib/linux/libclang_rt.builtins-riscv64.a
RUNTIME := ../../tools/fpga/runtime
BUILD ?= build
CASES := dweights_flat fwd_flat dinput_nchw dinput_flat

CLANG := $(LLVM)/bin/clang
FLAGS := --sysroot=$(SYSROOT) -march=rv64imafc_zve64f -mabi=lp64 -mcmodel=medany \
         -mno-relax -mno-implicit-float -O3 -fno-unroll-loops -fno-fast-math \
         -ffp-contract=off -fno-vectorize -fno-slp-vectorize -fno-common \
         -mllvm -scalable-vectorization=off -mllvm -riscv-v-vector-bits-min=0 \
         -ffunction-sections -fdata-sections -std=gnu99 -DFPGA=1 -I$(RUNTIME)/include
RUNTIME_OBJECTS := $(addprefix $(RUNTIME)/,crt0.S.o.fpga16 printf.c.o.fpga16 \
                   string.c.o.fpga16 serial.c.o.fpga16 util.c.o.fpga16)
LINKER_SCRIPT := $(RUNTIME)/link.fpga.ld

.PHONY: all $(CASES)
all: $(CASES)
$(CASES): %: $(BUILD)/%.bin

$(BUILD):
	mkdir -p $@

$(BUILD)/%.elf: %/source.c %/source.h %/kernel.c measurement.c Makefile $(RUNTIME_OBJECTS) $(LINKER_SCRIPT) $(BUILTINS) | $(BUILD)
	$(CLANG) $(FLAGS) -I$* -fuse-ld=lld -nostdlib -static -Wl,--gc-sections \
		-T$(LINKER_SCRIPT) $(RUNTIME_OBJECTS) $*/source.c measurement.c $(BUILTINS) -o $@

$(BUILD)/fwd_flat.elf: fwd_flat/legacy.h

$(BUILD)/%.bin: $(BUILD)/%.elf
	$(LLVM)/bin/llvm-objcopy -O binary $< $@

.PRECIOUS: $(BUILD)/%.elf
