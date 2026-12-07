import sys, os
R=os.path.abspath(os.path.join(os.path.dirname(os.path.abspath(__file__)), '..', '..', '..'))
sys.path.insert(0,R+'/tools'); sys.path.insert(0,R+'/tools/convert')
import farm
P=os.path.dirname(os.path.abspath(__file__))
name=sys.argv[1]
lifted,addr=farm.find_lifted(name); asm=farm.find_asm(name)
c=farm.contract_of(lifted)
ct="\n".join(f"  {k}: {' '.join(v) or '-'}" for k,v in c.items())
text=farm.TEMPLATE.format(conventions=farm.CONVENTIONS,name=name,addr=addr,contract=ct,asm=asm,lifted=lifted,callees=farm.callees_section(name,lifted))
os.makedirs(f"{P}/{name}",exist_ok=True)
open(f"{P}/{name}/prompt.txt","w").write(text)
open(f"{P}/{name}/system.txt","w").write(farm.SYSTEM)
print(len(text)+len(farm.SYSTEM))
