import collections
import math
import sys

print(
    math.prod(
        n
        for n, _ in collections.Counter(int(line) for line in sys.stdin).most_common(3)
    )
)
