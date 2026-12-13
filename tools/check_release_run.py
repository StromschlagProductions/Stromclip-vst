"""Publication gate: all native/sanitizer jobs completed for exact source commit."""
import json,subprocess,sys
run=str(int(sys.argv[1]))
def gh(path):return json.loads(subprocess.check_output(['gh','api',path],text=True))
repo=subprocess.check_output(['gh','repo','view','--json','nameWithOwner','--jq','.nameWithOwner'],text=True).strip()
head=subprocess.check_output(['git','rev-parse','HEAD'],text=True).strip()
info=gh(f'repos/{repo}/actions/runs/{run}')
assert info['head_sha']==head,(info['head_sha'],head)
assert info['status']=='completed' and info['conclusion']=='success',info['conclusion']
jobs=gh(f'repos/{repo}/actions/runs/{run}/jobs?per_page=100')['jobs']
for name in ['windows','linux-sanitizers','linux-native']:
 matches=[j for j in jobs if j['name']==name]
 assert len(matches)==1 and matches[0]['conclusion']=='success',name
print('PASS exact checked-out release commit; Windows, Linux native/pluginval and sanitizer jobs completed successfully:',head)
