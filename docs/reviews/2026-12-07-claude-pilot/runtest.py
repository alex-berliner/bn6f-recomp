import sys, os, tempfile, tempfile
R=os.path.abspath(os.path.join(os.path.dirname(os.path.abspath(__file__)), '..', '..', '..'))
sys.path.insert(0,R+'/tools'); sys.path.insert(0,R+'/tools/convert')
import farm
if os.environ.get("DIFFTEST"): farm.DIFFTEST=os.path.abspath(os.environ["DIFFTEST"])
name, path = sys.argv[1], sys.argv[2]
lifted,_=farm.find_lifted(name)
contract=farm.contract_of(lifted)
code=farm.extract_code(open(path).read()) if "```" in open(path).read() else open(path).read()
with tempfile.TemporaryDirectory() as wd:
    ok,rep=farm.test(name, code, R+'/build-snapshots', contract, wd, leftovers=True)
print("PASS" if ok else "FAIL"); print(rep)
