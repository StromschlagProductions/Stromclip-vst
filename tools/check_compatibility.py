"""Frozen 0.1 DSP, parameter layout and VST3 identity gates."""
import hashlib
from pathlib import Path
import re
import sys
root=Path(__file__).resolve().parents[1]
checks={
'Source/Clipper.h':'f0f2877dfba13ffa8a23be86083a43a1c9f53dc7d537f2acb60244c67ebbbd32',
'Assets/stromschlag-logo.png':'612dd08abdb094faf7b3d4118f51420f148d6028f78a69a5dbd5bc5c512bc016',
'Assets/fonts/selawkb.ttf':'f0db5e174a90e0956ad7d2844bdca1d5e6da92ec65b2c04e57ba9b180668c904'}
for name,expected in checks.items():
    raw=(root/name).read_bytes()
    if name.endswith('.h'):raw=raw.replace(b'\r\n',b'\n')
    assert hashlib.sha256(raw).hexdigest()==expected,name+' modified'
h=(root/'Source/PluginProcessor.h').read_text()
chunk=h[h.index('    template<class T> void process('):h.index('    JUCE_DECLARE')]
assert hashlib.sha256(chunk.encode()).hexdigest()=="efdcd3195e316a3cb7c9acd45737668ecd6f86e2b5242d336c7e57626a665feb",'Audio wrapper modified'
cmake=(root/'CMakeLists.txt').read_text()
for identity in ['PLUGIN_MANUFACTURER_CODE Strm','PLUGIN_CODE Stcl','BUNDLE_ID "audio.stromschlag.stromclip"']:
    assert identity in cmake,identity
assert 'PRODUCT_NAME "Stromclip"' in cmake
if len(sys.argv)>1:
    module=Path(sys.argv[1]).read_text()
    cids=re.findall(r'"CID"\s*:\s*"([^"\n]+)"',module)
    assert cids==['ABCDEF019182FAEB5374726D5374636C','ABCDEF011234ABCD5374726D5374636C'],cids
    assert re.search(r'"Name"\s*:\s*"Stromclip"',module)
print('PASS frozen 0.1 DSP and audio wrapper; original logo; manufacturer/plugin/bundle IDs; product Stromclip'+('; original VST3 CIDs' if len(sys.argv)>1 else ''))
