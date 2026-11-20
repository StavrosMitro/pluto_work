// data of the end-to-end step: first CIFAR-100 images/labels (vggnet subset) and the host reference
.section .rodata
.balign 64
.global cifar10_data
cifar10_data:   .incbin "cifar100_data.bin"
.balign 64
.global cifar10_labels
cifar10_labels: .incbin "cifar100_labels.bin"
.balign 64
.global ref_bin
ref_bin:        .incbin "ref.bin"
.balign 64
.global ref_stats
ref_stats:      .incbin "ref_stats.bin"
