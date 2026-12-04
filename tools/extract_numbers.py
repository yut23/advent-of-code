#!/usr/bin/env python3
import re
import sys

with open(sys.argv[1]) as f:
    for m in re.finditer(r"[+-]?\d+", f.read()):
        print(m.group(0))
