#!/usr/bin/env python

from os import environ
from pathlib import Path
from sys import argv
from urllib.parse import urlsplit

from TNAnalysis.rucio import RucioDID, RucioReplica

do_symlinks = False

rse = argv[1]
dataset = argv[2]
truth = len(argv) >= 4 and int(argv[3])

dataset_split = dataset.split('.')
scope = '.'.join(dataset_split[:2])

out_path_base = Path(environ['ANALYSIS_NTUPLES_DIR'])
if truth:
    out_path_base /= 'truth'
out_path = out_path_base / 'metadata'

files = RucioDID.list_files(scope, dataset)
files = sorted(files, key=lambda d: d['name'])
for file in files:
    replicas = RucioReplica.list_replicas(
        [{'scope': scope, 'name': file['name']}], rse_expression=rse, domain='lan')
    for replica in replicas:
        for pfns in replica['pfns']:
            split = split_url = urlsplit(pfns)
            path_in = Path(split.path.replace('//', '/'))
            path_file = f'{path_in.name.split(".")[-3]}.root'
            path_out = out_path / path_file
            path_rucio = out_path_base / 'rucio' / 'metadata' / path_file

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

            print()
