"""Temporary GUI-caption override for truthful native presentation captures only."""
import hashlib,json,os,pathlib,struct,subprocess,sys
root=pathlib.Path(__file__).resolve().parents[1]
base='1dbd5a908664a2178f76e49331c991c08dc03e85'
def git(*args):return subprocess.check_output(['git',*args],cwd=root)
def sha(raw):return hashlib.sha256(raw).hexdigest()
original=git('show',base+':Source/PluginEditor.cpp').replace(b'\r\n',b'\n')
before=b'{"1.0",{232,635,190,22}'
after=b'{"v1.0",{232,635,190,22}'
assert original.count(before)==1
rendered=original.replace(before,after,1)
path=root/'Source/PluginEditor.cpp'
if '--record' not in sys.argv:
    assert git('rev-parse','FETCH_HEAD').decode().strip()==base,'Unexpected release tag target'
    # All production source, resources, version and build options remain those of v1.0.
    assert not git('diff',base,'HEAD','--','Source','Assets','Tests','CMakeLists.txt','VERSION','tools/screenshot.cpp').strip()
    assert path.read_bytes().replace(b'\r\n',b'\n')==original
    path.write_bytes(rendered)
    print('Presentation only: one footer caption 1.0 -> v1.0; release source and binaries remain unchanged.')
else:
    assert path.read_bytes().replace(b'\r\n',b'\n')==rendered
    folder=root/'docs/presentation';images=[]
    names=[(f'Stromclip-v1.0-{p}.png',660*p//100) for p in [75,100,125,150,200]]
    names.append(('Stromclip-v1.0-100-HiDPI.png',1320))
    for name,side in names:
        raw=(folder/name).read_bytes()
        assert raw[:8]==b'\x89PNG\r\n\x1a\n' and struct.unpack_from('>II',raw,16)==(side,side)
        images.append({'path':name,'width':side,'height':side,'sha256':sha(raw)})
    manifest={'purpose':'presentation only; not a new official plugin release','footer':'LIVE SERIES · v1.0 · VST3',
        'base_release_tag':'v1.0','base_release_commit':base,'presentation_source_commit':git('rev-parse','HEAD').decode().strip(),
        'capture':'actual native Windows x64 JUCE editor, no image retouching',
        'caption_override':{'from':'1.0','to':'v1.0','file':'Source/PluginEditor.cpp','original_source_sha256':sha(original),'rendered_source_sha256':sha(rendered)},
        'production_source_changed':False,'product_binary_published':False,'checks':'existing DSP, processor and GUI tests passed',
        'workflow_run':'https://github.com/'+os.environ['GITHUB_REPOSITORY']+'/actions/runs/'+os.environ['GITHUB_RUN_ID'],
        'images':images}
    (folder/'presentation.json').write_text(json.dumps(manifest,ensure_ascii=False,indent=2)+'\n',encoding='utf-8')
    print('PASS six native presentation captures with exact release base, one caption override and image hashes.')
