#! /usr/bin/env python

import json
from importlib import import_module
from os import environ

from TNAnalysis.internal import config_to_object
from TNAnalysis.script import argparser

# Parse the options
parameters = [
    ('job', {'type': str, 'help': 'job path'}),
    ('-o', '--output', {'dest': 'output',
                        'type': str, 'help': 'output to file'}),
    ('--scale', {'dest': 'scale', 'type': int,
                 'help': 'scale events per job'}),
]
parser = argparser('generate_config', parameters)
args = parser.parse_args()
opt = vars(args)

truthMode = int(environ.get('ANALYSIS_TRUTH_MODE', 0))

analysis_name = environ['ANALYSIS_NAME']
analysis_global = import_module(analysis_name + '.analysis')
analysis_job = import_module(analysis_name + '.' + opt['job'])

config = {
    'id': opt['job'],
    'global': config_to_object(analysis_global.GlobalConfig),
    'job': config_to_object(analysis_job.JobConfig)
}

config['global']['truthMode'] = truthMode
config['job']['truthMode'] = truthMode

eventsPerJob = int(analysis_global.GlobalConfig.eventsPerJob / opt['scale'])
config['global']['eventsPerJob'] = eventsPerJob

electronFakesModel = config['job'].get('electronFakesModel')
if electronFakesModel is not None and not isinstance(electronFakesModel, list):
    config['job']['electronFakesModel'] = [electronFakesModel]

if analysis_job.JobConfig.eventsPerJob > 0:
    eventsPerJob = int(analysis_job.JobConfig.eventsPerJob / opt['scale'])
    config['job']['eventsPerJob'] = eventsPerJob

with open(opt['output'], 'w') as output:
    json.dump(config, output, default=lambda obj: obj.__dict__,
              sort_keys=True, indent=4)
