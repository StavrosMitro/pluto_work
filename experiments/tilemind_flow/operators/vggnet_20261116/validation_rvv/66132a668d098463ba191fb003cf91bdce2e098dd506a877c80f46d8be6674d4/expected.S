.section .rodata.expected,"a",@progbits
.balign 8
.global expected_data
expected_data:
.incbin "expected.bin"
.balign 8
.global input_data
input_data:
.incbin "inputs.bin"
