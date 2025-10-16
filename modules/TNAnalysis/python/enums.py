from json import load as _load
from os import environ
from os.path import join


class Enum(object):
    pass


def _EnumFactory(name, values, BaseClass=Enum):
    newclass = type(name, (BaseClass,), {})
    for key, value in values.items():
        setattr(newclass, key, value)
    return newclass


with open(join(environ['TNANALYSIS'], 'data', 'enums.json')) as f:
    _enums = _load(f)

for name, values in _enums.items():
    globals()[name] = _EnumFactory(str(name), values)

del _EnumFactory
del _load
del Enum
del environ
del f
del join
del name
del values


def channel_id(channel):
    return _enums['functions']['channel_id'][str(channel)]


def channel_latex(channel):
    return _enums['functions']['channel_latex'][str(channel)]


def channel_sign(channel, sign):
    return _enums['functions']['channel_sign'][str(channel)][str(sign)]


def quantity_name(quantity):
    return _enums['functions']['quantity_name'][str(quantity)]


def quantity_label(quantity):
    return _enums['functions']['quantity_label'][str(quantity)]


def sign_label(sign):
    return _enums['functions']['sign_label'][str(sign)]
