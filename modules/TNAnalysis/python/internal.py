def config_to_object(c):
    obj = {}
    for a in dir(c):
        if not a.startswith('_'):
            obj[a] = getattr(c, a)
    return obj


def config_to_screen(c):
    for a in dir(c):
        if not a.startswith('_'):
            print('{} = {}'.format(a, getattr(c, a)))


def enum_to_object(base, e, n, suffix=False):
    obj = {}
    enum = getattr(e, n)

    for a in dir(enum):
        if a.startswith('_'):
            continue

        value = getattr(enum, a)
        if type(value) is not int and type(value) is not enum:
            continue

        obj[a] = int(value)

    if suffix:
        base[e.__name__ + n] = obj
    else:
        base[e.__name__] = obj


def function_to_map(base, name, enum, function):
    if 'functions' not in base:
        base['functions'] = {}

    obj = {}
    for e, v in base[enum].items():
        if e != 'Unknown':
            obj[v] = function(v)
    base['functions'][name] = obj


def function_to_double_map(base, name, enum1, enum2, function):
    if 'functions' not in base:
        base['functions'] = {}

    obj = {}
    for e1, v1 in base[enum1].items():
        if e1 == 'Unknown':
            continue
        obj[v1] = {}
        for e2, v2 in base[enum2].items():
            if e2 == 'Unknown':
                continue
            obj[v1][v2] = function(v1, v2)
    base['functions'][name] = obj
