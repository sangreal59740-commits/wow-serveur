import pefile, struct, sys, bisect, re
from capstone import *
exec(open(__import__('os').path.join(__import__('os').path.dirname(__file__),'res.py')).read().split("for off in sys.argv[2:]")[0])
def callees(b,e):
    out=[]
    for ins in md.disasm(data[b:e],b):
        if ins.mnemonic=='call':
            try: t=int(ins.op_str,16); out.append((ins.address,t))
            except: out.append((ins.address,ins.op_str))
    return out
for a in sys.argv[2:]:
    a=int(a,16); i=bisect.bisect_right(starts,a)-1; b,e=fn[i]
    print(f"== fn {b:#x}")
    for at,t in callees(b,e):
        if isinstance(t,int):
            j=bisect.bisect_right(starts,t)-1
            bb,ee,ss=info(t) if j>=0 else (0,0,[])
            print(f"  {at:#x} -> {t:#x} {ss[:3]}")
        else: print(f"  {at:#x} -> {t}")
