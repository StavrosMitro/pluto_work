# conv2_2 forward NHWC

[Implementations](implementations)

Shared forward kernels are referenced once rather than copied for each layer. NHWC here uses the full NCHWc channel block: B=C=K.
