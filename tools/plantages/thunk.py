exec(open(__import__('os').path.join(__import__('os').path.dirname(__file__),'res.py')).read().split("for off in sys.argv[2:]")[0])
def follow(t):
    for _ in range(3):
        ins=next(md.disasm(data[t:t+16],t))
        if ins.mnemonic=='jmp':
            try: t=int(ins.op_str,16); continue
            except: break
        break
    return t
for a in sys.argv[2:]:
    t=follow(int(a,16)); b,e,s=info(t)
    print(a,'->',hex(t),f'fn {b:#x} size {e-b}',s[:15])
