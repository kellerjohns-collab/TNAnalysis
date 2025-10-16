#!/usr/bin/env python

from os import environ
from pathlib import Path
from sys import argv
from urllib.parse import urlsplit

from TNAnalysis.rucio import RucioDID, RucioReplica

do_symlinks = False

job = argv[1]
rse = argv[2]
dataset_list = argv[3]
out_name = argv[4]
truth_mode = bool(int(argv[5]))

list_split = dataset_list.split(',')
single_dataset = list_split[0]
dataset_split = single_dataset.split('.')
scope = '.'.join(dataset_split[:2])
sample = dataset_split[6] if 'TNAnalysis' in single_dataset else '_'.join(
    dataset_split[5].split('_')[:-1])
sys = dataset_split[7].split(
    '_')[-1] if 'TNAnalysis' in single_dataset else 'All'
if 'Nominal' in dataset_split[4]:
    sys = 'Nominal'
elif 'Theory' in dataset_split[4]:
    sys = 'Theory'

print(f'Scope: {scope} | Sample: {sample} | Systematics: {sys}')

out_path = Path(environ['ANALYSIS_NTUPLES_DIR'])
if truth_mode:
    out_path /= 'truth'

if 'data' in sample or 'data' in out_name:
    out = f'Data_full.{sys}'
else:
    out = f'{out_name}.{sys}'

if (out_path / f'{out}.1.root').exists():
    print('Already processed')
    exit(0)

index = 0
for dataset in list_split:
    files = RucioDID.list_files(scope, dataset)
    files = sorted(files, key=lambda d: d['name'])
    for file in files:
        index += 1
        replicas = RucioReplica.list_replicas(
            [{'scope': scope, 'name': file['name']}], rse_expression=rse, domain='lan')
        has_replica = False
        for replica in replicas:
            for pfns in replica['pfns']:
                split = urlsplit(pfns)
                path_in = Path(split.path.replace('//', '/'))
                path_out = out_path / f'{out}.{index}.root'
                path_rucio = out_path / 'rucio' / f'{out}.{index}.root'

                print(path_in)
                print(path_out)
                print(path_rucio)
                with path_rucio.open('w') as out_file:
                    out_file.write(
                        f'rucio://rucio-lb-prod.cern.ch/replicas/{file["scope"]}/{file["name"]}')

                if do_symlinks:
                    path_out.symlink_to(path_in)
                else:
                    with path_out.open('w') as out_file:
                        out_file.write(pfns)

                has_replica = True

                print()

        if not has_replica:
            print(f'WARNING: {file["name"]}')
