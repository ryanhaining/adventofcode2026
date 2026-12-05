import itertools

ORDER = 'roygbv'
COLOR_TO_INDEX = dict((c, i) for i, c in enumerate(ORDER))

line = 'r' + input().rstrip()

def distance(p: str, n: str) -> int:
    prev_index = COLOR_TO_INDEX[p]
    next_index = COLOR_TO_INDEX[n]
    if next_index == prev_index:
        return len(ORDER)
    elif prev_index < next_index:
        return next_index - prev_index
    else:
        return len(ORDER) - (prev_index - next_index)

print(sum(distance(p, n) for p, n in itertools.pairwise(line)))
