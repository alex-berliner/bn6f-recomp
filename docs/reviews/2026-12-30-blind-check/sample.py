import sys,random
sys.dont_write_bytecode=True
R=str(__import__("pathlib").Path(__file__).resolve().parents[3]); sys.path[:0]=[R+"/tools",R+"/tools/verify",R+"/tools/abi"]
import north_star as ns, scheduler, funcindex, project_stats, cast_pass
B=R and "/tmp/claude-1000/s/180945448036/scratchpad/blind/"
gone=ns.out_of_scope(); dead=ns.dead_code()
units=[n for n in funcindex.unit_ranges(funcindex.LIFTED_DIR) if n not in gone]
readable=set(funcindex.readable_functions(funcindex.GAME_DIR)); kinds=project_stats.lint_kinds()
parts=cast_pass.file_parts(); unk=[]
def ok(n):
    if n not in readable or kinds.get(n)!="adapter" or not ns.idiomatic_without_casts(n): return False
    if n not in parts: return True
    r=cast_pass.lookup(parts[n][1]) if False else cast_pass.lookup(parts[n][2])
    if r is None: unk.append(n); return True
    return sum(r["removed"].values())==0
pool=sorted(n for n in units if n not in dead and ok(n))
ex=scheduler.executed()
run=[n for n in pool if n in ex]; un=[n for n in pool if n not in ex]
print(len(units),"dead",len(dead),"pool",len(pool),"run",len(run),"unrun",len(un),"no cast record",len(unk))
rng=random.Random(20261230)
a=rng.sample(run,50); b=rng.sample(un,50)
open(B+"list.tsv","w").writelines(f"{k}\t{i+1}\t{n}\n" for k,l in(("run",a),("unrun",b)) for i,n in enumerate(l))
