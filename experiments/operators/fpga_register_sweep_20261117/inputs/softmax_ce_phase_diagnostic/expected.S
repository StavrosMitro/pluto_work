.section .rodata.expected,"a",@progbits
.balign 128
.global expected_data
.type expected_data,@object
expected_data:
.incbin "expected.bin"
.size expected_data, .-expected_data
