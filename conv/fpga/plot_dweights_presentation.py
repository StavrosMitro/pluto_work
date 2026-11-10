#!/usr/bin/env python3
"""Generate the current whole-layer convolution dWeights presentation report."""
from plot_backward_presentation import Report

if __name__=='__main__':
    Report('dweights').generate()
