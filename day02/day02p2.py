import itertools

ORDER = 'roygbv'
COLOR_TO_INDEX = dict((c, i) for i, c in enumerate(ORDER))
PREFER = ORDER[0] + ORDER[:0:-1]

line = 'r' + ''.join(sorted(input().rstrip(), key=lambda c:PREFER.index(c)))

def distance(p: str, n: str) -> int:
    prev_index = COLOR_TO_INDEX[p]
    next_index = COLOR_TO_INDEX[n]
    if next_index == prev_index:
        return len(ORDER)
    elif prev_index < next_index:
        return next_index - prev_index
    else:
        return len(ORDER) - (prev_index - next_index)

# TODO groupby and multiply by LEN(ORDER) for the common pairs + the distance between subsequent keys
print(sum(distance(p, n) for p, n in itertools.pairwise(line)))
