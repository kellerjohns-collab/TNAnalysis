#! /usr/bin/env python

from importlib import import_module
from os import environ

from TNAnalysis.internal import config_to_screen
from TNAnalysis.script import argparser

# Parse the options
parameters = [
    ('job', {'type': str, 'help': 'job path'}),
    ('-o', '--output', {'dest': 'output', 'type': str, 'help': 'output to file'}),
]
parser = argparser('generate_config', parameters)
args = parser.parse_args()
opt = vars(args)

truthMode = 0
try:
    truthMode = int(environ['ANALYSIS_TRUTH_MODE'])
except KeyError:
    pass

analysis = environ['ANALYSIS_NAME']
analysis_global = import_module(analysis + '.analysis')
analysis_job = import_module(analysis + '.' + opt['job'])

config_to_screen(analysis_job.JobConfig)
