import pathlib,re,sys
text=pathlib.Path(sys.argv[1]).read_text(errors='replace')
assert re.search(r'^SUCCESS\s*$',text,re.M),'pluginval has no final SUCCESS'
assert not re.search(r'FAILED!!|^\s*\*{3} FAILED|^\s*FAILURE\s*$|!!! Test \d+ failed',text,re.M),'pluginval reported failure'
print('PASS completed pluginval SUCCESS; no failure markers')
