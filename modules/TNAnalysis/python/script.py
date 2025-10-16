import sys

from argparse import ArgumentParser
from os import environ

# Validate TNAnalysis setup
if not environ['TNANALYSIS']:
    print('Error: run TNAnalysis setup scripts before running', file=sys.stderr)
    exit(0)


def argparser(name, parameters=[]):
    # Init arguments parser
    parser = ArgumentParser(prog=name)

    for param in parameters:
        if len(param) == 3:
            parser.add_argument(param[0], param[1], **param[2])
        else:
            parser.add_argument(param[0], **param[1])

    return parser
