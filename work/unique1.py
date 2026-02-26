import os
import sys
import re

if len(sys.argv) < 2:
    exit(1)

dir = sys.argv[1]
rgx = re.compile(r"([0-9]+)_([0-9]+)")

for entry in os.listdir(sys.argv[1]):
    filename = dir+"/"+entry
    if not os.path.isfile(filename):
        continue
    
    i = entry.rfind('.')
    if i < 0: 
        continue
    name = entry[:i]

    result = rgx.findall(name)
    if len(result) < 1 or len(result[0]) != 2:
        continue
    id = result[0][1]

    if os.path.isfile(dir+"/../done/"+id+".wav") or os.path.isfile(dir+"/../exclude/"+id+".wav"): # 已完成或已排除的直接删掉
        print(filename)
        os.remove(filename)