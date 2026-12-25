# Usage : python3 res.py mangosd.exe <offset> [...]   (offsets = « boost_stacktrace_impl_return_nullptr+XXXX » du rapport de plantage)
# Donne pour chaque adresse la fonction qui la contient et les textes qu elle référence (fichiers des MANGOS_ASSERT, messages de journal).
# Dépendances : pip install pefile capstone
import pefile, struct, sys, bisect, re
from capstone import *
pe=pefile.PE(sys.argv[1],fast_load=True)
data=pe.get_memory_mapped_image()
pe.parse_data_directories(directories=[pefile.DIRECTORY_ENTRY["IMAGE_DIRECTORY_ENTRY_EXPORT"]]); base=pe.DIRECTORY_ENTRY_EXPORT.symbols[0].address
pd=[s for s in pe.sections if s.Name.startswith(b'.pdata')][0]
fn=[]
raw=data[pd.VirtualAddress:pd.VirtualAddress+pd.Misc_VirtualSize]
for i in range(0,len(raw)-11,12):
    b,e,u=struct.unpack_from('<III',raw,i)
    if b: fn.append((b,e))
fn.sort(); starts=[f[0] for f in fn]
md=Cs(CS_ARCH_X86,CS_MODE_64); md.detail=False
def s_at(rva):
    if rva>=len(data): return None
    m=re.match(rb'[\x20-\x7e]{4,200}',data[rva:rva+200])
    return m.group(0).decode() if m else None
def info(rva):
    i=bisect.bisect_right(starts,rva)-1
    b,e=fn[i]
    # walk back chained (unwind info chained) : approximate
    strs=[]; calls=[]
    for ins in md.disasm(data[b:e],b):
        m=re.search(r'\[rip ([+-]) 0x([0-9a-f]+)\]',ins.op_str)
        if m:
            t=ins.address+ins.size+(int(m.group(2),16)*(1 if m.group(1)=='+' else -1))
            s=s_at(t)
            if s and s not in strs: strs.append(s)
    return b,e,strs
for off in sys.argv[2:]:
    rva=base+int(off,16)
    b,e,strs=info(rva)
    print(f"+{off} rva={rva:#x} fn={b:#x}-{e:#x} size={e-b}")
    for s in strs[:12]: print("    ",s[:120])
