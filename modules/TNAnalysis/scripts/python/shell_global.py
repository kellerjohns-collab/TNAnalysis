#! /usr/bin/env python

from importlib import import_module
from os import environ

from TNAnalysis.script import argparser

# Parse the options
parser = argparser('generate_config')
args = parser.parse_args()
opt = vars(args)

analysis = environ['ANALYSIS_NAME']
analysis_global = import_module(analysis + '.analysis')

print('')
print('GLOB_all_jobs="' + ' '.join(analysis_global.GlobalConfig.allJobs) + '"')
print('GLOB_wildcard_jobs="' +
      ' '.join(analysis_global.GlobalConfig.wildcardJobs) + '"')
