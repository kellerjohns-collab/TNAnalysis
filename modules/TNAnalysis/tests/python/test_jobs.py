#! /usr/bin/env python

# Test job options import
from importlib import import_module
from os import environ, listdir
from os.path import isfile, join
from sys import argv


def main():
    path = environ['TNANALYSIS']
    analysis = argv[1]

    files = [f[:-3] for f in listdir(join(path, 'python', analysis))
             if isfile(join(path, 'python', analysis, f)) and f[-3:] == '.py']

    for f in files:
        print(analysis + '.' + f)
        module = import_module(analysis + '.' + f)  # noqa: F841


if __name__ == "__main__":
    main()
