import sys,re,subprocess,pathlib
sys.dont_write_bytecode=True
R=str(__import__("pathlib").Path(__file__).resolve().parents[3]); sys.path[:0]=[R+"/tools"]
import cformat
B=pathlib.Path("/tmp/claude-1000/s/180945448036/scratchpad/blind"); (B/"asm").mkdir(exist_ok=True); (B/"c").mkdir(exist_ok=True)
rows=[l.split() for l in (B/"list.tsv").read_text().splitlines()]
asm={}
for f in sorted(p for p in pathlib.Path(R,"bn6f").rglob("*.s") if p.stat().st_size<9e6):
    asm[str(f.relative_to(R+"/bn6f"))]=f.read_text(errors="replace").splitlines()
lab={}
for f,ls in asm.items():
    for i,l in enumerate(ls):
        m=re.match(r"(\w+)::?",l)
        if m: lab.setdefault(m[1],(f,i))
parts={}
for f in pathlib.Path(R,"cport/src/game").glob("*.c"):
    t=cformat.read(f); hs=list(re.finditer(r"^/\* ── (\w+) ── \*/",t,re.M))
    for i,m in enumerate(hs): parts[m[1]]=(f.name,t[m.start():hs[i+1].start() if i+1<len(hs) else len(t)])
if __name__=="__main__":
  for k,i,n in rows:
    f,s=lab[n]; ls=asm[f]; out=[]
    for j in range(s,min(s+2000,len(ls))):
        l=ls[j]
        if re.search(r"func_start",l): break
        l=re.sub(r"\s*(//|@).*","",l) ; l=re.sub(r"/\*.*?\*/","",l).rstrip()
        if l.strip() and not l.strip().startswith(".pool") : out.append(l.strip().replace("\t"," ") if not re.match(r"\w+:",l) else l)
        if re.search(r"func_end",l): break
    body="\n".join(out)
    for w in dict.fromkeys(re.findall(r"^\s*ldr r\d+, =?(\w+)$",body,re.M)):
        if not re.search(rf"^{w}:",body,re.M) and w in lab:
            g,x=lab[w]; ex=[]
            for l in asm[g][x:x+4]:
                l=re.sub(r"\s*(//|@).*","",l).strip()
                if ex and re.match(r"\w+:",l): break
                ex.append(l)
            out.append("  POOL "+" ".join(ex))
    (B/"asm"/f"{k}{i}.s").write_text(f"### {k}{i} {n} ({f}:{s+1})\n"+"\n".join(out)+"\n")
    cf,t=parts[n]; (B/"c"/f"{k}{i}.c").write_text(f"### {k}{i} {n} ({cf})\n"+"\n".join(l for l in t.splitlines() if l.strip())+"\n")
