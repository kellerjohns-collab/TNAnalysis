#! /usr/bin/env python

from importlib import import_module
from os import environ

from TNAnalysis.enums import Truth
from TNAnalysis.script import argparser

# Parse the options
parameters = [
    ('job', {'type': str, 'help': 'job path'}),
    ('truth', {'type': int, 'help': 'truth tree',
               'nargs': '?', 'default': 0})
]
parser = argparser('generate_config', parameters)
args = parser.parse_args()
opt = vars(args)

truthMode = 0
try:
    truthMode = int(environ['ANALYSIS_TRUTH_MODE'])
except KeyError:
    pass
truthTree = True if opt['truth'] == 1 else False

analysis = environ['ANALYSIS_NAME']
analysis_global = import_module(analysis + '.analysis')
analysis_job = import_module(analysis + '.' + opt['job'])

eventsPerJob = analysis_global.GlobalConfig.eventsPerJob
if analysis_job.JobConfig.eventsPerJob > 0:
    eventsPerJob = analysis_job.JobConfig.eventsPerJob

samples_mc = [s for s in analysis_job.JobConfig.samples
              if s.id != 'fakes'
              and not (truthMode == Truth.Nominal and s.fake_composition_only)
              and not (truthMode != Truth.Nominal and s.nominal_composition_only)
              and not s.theory_only
              ]
samples_mc_theory_only = [
    s for s in analysis_job.JobConfig.samples if s.theory_only]
samples_without_theory_sys = [
    s.id for s in analysis_job.JobConfig.samplesWithoutTheorySys]
samples_cross_section_sys = analysis_job.JobConfig.samplesCrossSectionSys
samples_mc_theory = [s for s in samples_mc
                     if s.id not in samples_without_theory_sys and (truthTree or not s.is_alternative_to)]
samples_mc_cross_section = [s for s in samples_mc + samples_mc_theory_only
                            if s.id in samples_cross_section_sys and (truthTree or not s.is_alternative_to)]
samples_mc_unfolding = [
    s for s in samples_mc if s in analysis_job.JobConfig.unfoldingSamples]
samples_mc_id_override = [s for s in samples_mc if s.id_override]

print('')
print('SAMPLES_MC="' + ' '.join([s.id for s in samples_mc]) + '"')
print('SAMPLES_MC_THEORY="' +
      ' '.join([s.id for s in samples_mc_theory]) + '"')
print('SAMPLES_MC_CROSSSECTION="' +
      ' '.join([s.id for s in samples_mc_cross_section]) + '"')
print('SAMPLES_MC_ID_OVERRIDE="' +
      ' '.join([s.id for s in samples_mc_id_override]) + '"')
print('SAMPLES_THEORY="' +
      ' '.join([s.id for s in samples_mc_theory_only]) + '"')
if truthMode != Truth.FakeOnly:
    print('SAMPLES_SIGNAL="' +
          ' '.join([s.id for s in analysis_job.JobConfig.signals]) + '"')
if analysis_job.JobConfig.unfoldingSamples:
    print('SAMPLES_UNFOLDING="' +
          ' '.join([s.id for s in analysis_job.JobConfig.unfoldingSamples]) + '"')
    print('SAMPLES_UNFOLDING_MC="' +
          ' '.join([s.id for s in samples_mc_unfolding]) + '"')
print('JOB_no_data=' +
      str(int(analysis_job.JobConfig.disableFakes and analysis_job.JobConfig.blinded)))
print('JOB_events_per_job=' + str(eventsPerJob))
print('JOB_fakes=' + str(int(not (analysis_job.JobConfig.disableFakes or truthMode == Truth.AllMC))))
print('JOB_signal_systematics=' + str(1 if analysis_job.JobConfig.signalMC else 0))
print('JOB_PDF4LHC=' + str(1 if analysis_global.GlobalConfig.usePDF4LHC else 0))

if getattr(analysis_job.JobConfig, "electronFakesModel", None):
    print('JOB_fakes_model=1')
else:
    print('JOB_fakes_model=0')

try:
    print('INPUT_FAKEINFO=' + analysis_job.JobConfig.customFakes)
except AttributeError:
    pass

try:
    print('INPUT_STRESS=' + analysis_job.JobConfig.stressTestInput)
except AttributeError:
    pass

try:
    print('INPUT_TTBAR_HF=' + analysis_job.JobConfig.ttbarHFInput)
except AttributeError:
    pass

try:
    print('INPUT_TTBAR_HF_FORCE=' +
          str(1 if analysis_job.JobConfig.ttbarHFForce else 0))
except AttributeError:
    pass
