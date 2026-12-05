import collections
import math
import sys

counter = collections.Counter(int(line) for line in sys.stdin)
for k, v in counter.items():
    counter[k] = -v
print(math.prod(n for n, _ in counter.most_common(3)))
