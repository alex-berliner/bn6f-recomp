import sys, os, glob, re
R=os.path.abspath(os.path.join(os.path.dirname(os.path.abspath(__file__)), '..', '..', '..'))
sys.path.insert(0,R+'/tools'); sys.path.insert(0,R+'/tools/convert')
import funcindex
readable=set(funcindex.readable_functions())
snaps=set(os.listdir(R+'/build-snapshots'))
for d in glob.glob(R+'/build-wf-runs/capture-*/*'): snaps.add(os.path.basename(d))
base=lambda p: os.path.basename(p).split('.')[0]
rej=set(base(p) for p in glob.glob(R+'/tools/convert/rejected/*.c'))
logs=set(base(p) for p in glob.glob(R+'/tools/convert/log/*'))
acc=set(base(p) for p in glob.glob(R+'/tools/convert/accepted/*'))
for f in glob.glob(R+'/cport/src/lifted/*.c'):
    t=open(f).read()
    for m in re.finditer(r'^/\* (\w+): ([0-9A-F]{8})-.*?#undef LOAD', t, re.M|re.S):
        n=m.group(1)
        if n in readable or n not in snaps: continue
        st='rejected' if n in rej else ('logged' if n in logs else ('accepted' if n in acc else 'untried'))
        body=m.group(0).split('\n')
        i=next(k for k,l in enumerate(body) if re.match(r'(static )?Next ',l))
        j=max(k for k,l in enumerate(body) if l.startswith('#define SAVE') or l.startswith('#undef SAVE')) if False else len(body)-3
        print(n, j-i+1, st)
