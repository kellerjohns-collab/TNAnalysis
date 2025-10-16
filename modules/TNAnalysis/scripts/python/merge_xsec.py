#! /usr/bin/env python

import json
from sys import exit

from TNAnalysis.script import argparser

# Parse the options
parameters = [
    ('xsec', {'type': str, 'help': 'path to the base MC xsec.json file'}),
    ('signal', {'type': str, 'help': 'path to the signal cross section json file'}),
    ('-o', '--output', {'dest': 'output', 'type': str, 'help': 'output path'}),
]

parser = argparser('merge_xsec', parameters)
args = parser.parse_args()
opt = vars(args)

# Read the signal xsecs
with open(opt['signal'], 'r') as f:
    signal = json.load(f)

# Read the base MC xsecs
with open(opt['xsec'], 'r') as f:
    base = json.load(f)

# For each signal mass append its xsec to base
for key, value in signal.items():
    if isinstance(value, dict):
        try:
            base[value['dsid']] = value['xsec']
        except KeyError:
            exit(1)
    else:
        base[key] = value

# Output merged xsecs file to the job destination
with open(opt['output'], 'w') as f:
    json.dump(base, f, indent=4)
