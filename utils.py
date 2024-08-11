def tup_div(a: tuple, b: float):
    '''
    Divide or in some cases multiply tuple by float b
    '''
    return tuple(int(i/b) for i in a)


def tup_norm(a: tuple, z=10):
    '''
    now sum of values of tuple will be ~= z
    '''
    return tup_div(a, sum(a,1)/z)


