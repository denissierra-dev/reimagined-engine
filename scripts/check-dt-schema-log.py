#!/usr/bin/env python3
import re
import sys
from pathlib import Path

# dtbs_check on this kernel may return zero despite dt-validate diagnostics.
patterns = [re.compile(r'\.dtb:'), re.compile(r'(?i)\b(?:error|warning):'),
            re.compile(r'missing type definition'), re.compile(r'not valid under any')]
found = []
for path in map(Path, sys.argv[1:]):
    for number, line in enumerate(path.read_text().splitlines(), 1):
        if any(pattern.search(line) for pattern in patterns):
            found.append((path.name, number, line))
for name, number, line in found[:100]:
    print(f'{name}:{number}: {line}')
print(f'schema diagnostic count={len(found)}')
if found:
    sys.exit(1)
