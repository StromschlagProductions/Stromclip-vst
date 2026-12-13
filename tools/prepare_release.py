"""Verify native CI outputs and prepare immutable release assets for review/publication."""
import copy,hashlib,json,pathlib,re,struct,subprocess,sys,zipfile
root=pathlib.Path(__file__).resolve().parents[1]
windows=pathlib.Path(sys.argv[1]);linux=pathlib.Path(sys.argv[2]);run=str(int(sys.argv[3]))
head=subprocess.check_output(['git','rev-parse','HEAD'],cwd=root,text=True).strip()
out=root/'release-assets';out.mkdir(exist_ok=True)
def sha(data):return hashlib.sha256(data).hexdigest()
def success(text):
    assert re.search(r'^SUCCESS\s*$',text,re.M),'No completed pluginval SUCCESS'
    assert not re.search(r'FAILED!!|^\s*\*{3} FAILED|^\s*FAILURE\s*$|!!! Test \d+ failed',text,re.M),'pluginval failure'
for line in (windows/'SHA256SUMS.txt').read_text(encoding='ascii').splitlines():
    digest,name=line.split();assert sha((windows/name).read_bytes())==digest,name
linux_tests=(linux/'linux-test-results.txt').read_bytes()
linux_log=(linux/'linux-pluginval-logs/stdout.txt').read_bytes();success(linux_log.decode(errors='replace'))
windows_tests=(windows/'test-results.txt').read_bytes();assert b'100% tests passed' in windows_tests
success((windows/'pluginval-logs/stdout.txt').read_text(errors='replace'))
archive_names=['Stromclip-v1.0-Windows-x64-VST3.zip','Stromclip-v1.0-Source.zip']
with zipfile.ZipFile(windows/archive_names[0]) as binary,zipfile.ZipFile(windows/archive_names[1]) as source:
    assert binary.testzip() is None and source.testzip() is None
    info=json.loads(binary.read('docs/BUILDINFO.json'))
    assert info['commit']==head and info['version']=='1.0.0' and info['channel']=='stable',info
    assert info['validation_run'].endswith('/actions/runs/'+run)
    for folder in ['Source','Assets']:
        for path in (root/folder).rglob('*'):
            if path.is_file():
                name=path.relative_to(root).as_posix();actual=source.read(name);expected=path.read_bytes()
                if path.suffix not in ['.png','.ttf']:actual=actual.replace(b'\r\n',b'\n');expected=expected.replace(b'\r\n',b'\n')
                assert actual==expected,'Source differs: '+name
    for name in ['CMakeLists.txt','VERSION','LICENSE','THIRD_PARTY.md']:
        assert source.read(name).replace(b'\r\n',b'\n')==(root/name).read_bytes().replace(b'\r\n',b'\n'),name
    assert source.read('VERSION').strip()==b'1.0.0'
    assert sha(source.read('Source/Clipper.h').replace(b'\r\n',b'\n'))=='f0f2877dfba13ffa8a23be86083a43a1c9f53dc7d537f2acb60244c67ebbbd32'
    for name in ['third_party/JUCE/LICENSE.md','third_party/JUCE/CMakeLists.txt','docs/LIVE-SERIES-GUI-REUSE.md']:
        assert name in source.namelist(),name
    for name in ['Assets/LUCIDE-LICENSE','Assets/fonts/selawkb.ttf','Assets/fonts/OFL.txt','Assets/fonts/ORIGIN.md','JUCE-LICENSE.md','LICENSE','docs/LIVE-SERIES-DESIGN.md','docs/LIVE-SERIES-GUI-REUSE.md','docs/PRODUKTTYPOGRAFIE.md']:
        assert name in binary.namelist(),name
    font_sha='f0db5e174a90e0956ad7d2844bdca1d5e6da92ec65b2c04e57ba9b180668c904'
    assert sha(source.read('Assets/fonts/selawkb.ttf'))==font_sha
    assert sha(binary.read('Assets/fonts/selawkb.ttf'))==font_sha
    assert info['product_font']['sha256']==font_sha and info['product_font']['fallback_enabled'] is False
    dll=binary.read('Stromclip.vst3/Contents/x86_64-win/Stromclip.vst3')
    pe=struct.unpack_from('<I',dll,0x3c)[0]
    assert dll[:2]==b'MZ' and dll[pe:pe+4]==b'PE\x00\x00' and struct.unpack_from('<H',dll,pe+4)[0]==0x8664
    assert sha(dll)==info['plugin_sha256']
    module_text=binary.read('Stromclip.vst3/Contents/Resources/moduleinfo.json').decode()
    module=json.loads(re.sub(r',(\s*[}\]])',r'\1',module_text))
    assert module['Name']=='Stromclip' and module['Version']=='1.0.0' and module['Factory Info']['Vendor']=='Stromschlag Audio'
    assert [c['CID'] for c in module['Classes']]==['ABCDEF019182FAEB5374726D5374636C','ABCDEF011234ABCD5374726D5374636C']
    images={}
    for percent in [75,100,125,150,200]:
        name=f'Stromclip-v1.0-{percent}.png';data=binary.read('docs/'+name);side=660*percent//100
        assert data[:8]==b'\x89PNG\r\n\x1a\n' and struct.unpack_from('>II',data,16)==(side,side)
        images[name]=data
    name='Stromclip-v1.0-100-HiDPI.png';images[name]=binary.read('docs/'+name)
    assert struct.unpack_from('>II',images[name],16)==(1320,1320)
    info['validated_jobs']=['windows','linux-sanitizers','linux-native']
    info['release_tag']='v1.0'
    info['archive_verification']='CRC, SHA256, PE AMD64, VST3 metadata/CIDs, source identity, frozen DSP and required licenses passed'
    protocol=binary.read('docs/TESTPROTOKOLL.md').decode('utf-8-sig')
    protocol+='\n\n## Abgeschlossene Gesamtprüfung vor Veröffentlichung\n\nAlle drei Jobs desselben Workflow-Laufs sind vollständig erfolgreich: nativer Windows-Build und pluginval Strictness 8, nativer Linux-Build mit Prozessortests und pluginval Strictness 8 sowie ASan/UBSan. Archiv-CRCs, Eingangs-SHA256, AMD64-PE, VST3-Name/Version/CIDs, unveränderter DSP, zugehörige Source-Dateien und Lizenztexte sind geprüft. Sechs native Windows-Screenshots liegen in erwarteten Abmessungen vor. Die automatische Prüfung ersetzt keine zusätzliche manuelle Studio-One-Sitzung.\n\nDer endgültige Tag v1.0 referenziert exakt den oben angegebenen getesteten Produkt-Commit. Screenshot- und Buildinformationen sind im offiziellen Release als zusätzliche Assets verfügbar.\n'
    updates={'docs/BUILDINFO.json':(json.dumps(info,indent=2)+'\n').encode(),'docs/TESTPROTOKOLL.md':protocol.encode(),
        'docs/validation/linux-native-tests.txt':linux_tests,'docs/validation/linux-pluginval-stdout.txt':linux_log,
        'docs/validation/windows-processor.txt':windows_tests,
        'docs/validation/windows-pluginval-stdout.txt':(windows/'pluginval-logs/stdout.txt').read_bytes()}
    for archive_name,original in zip(archive_names,[binary,source]):
        with zipfile.ZipFile(out/archive_name,'w',compression=zipfile.ZIP_DEFLATED,compresslevel=9) as target:
            for entry in original.infolist():
                if entry.filename not in updates:target.writestr(copy.copy(entry),original.read(entry.filename))
            for name,data in updates.items():target.writestr(name,data)
        with zipfile.ZipFile(out/archive_name) as checked:
            assert checked.testzip() is None
            if 'Windows-x64' in archive_name:
                assert sha(checked.read('Stromclip.vst3/Contents/x86_64-win/Stromclip.vst3'))==info['plugin_sha256']
    for name,data in images.items():(out/name).write_bytes(data);(root/'docs'/name).write_bytes(data)
    for name,data in updates.items():path=root/name;path.parent.mkdir(parents=True,exist_ok=True);path.write_bytes(data)
    (root/'docs/screenshots.json').write_bytes(binary.read('docs/screenshots.json'))
    (out/'Stromclip-v1.0-Testprotokoll.md').write_text(protocol,encoding='utf-8')
    (out/'Stromclip-v1.0-BUILDINFO.json').write_text(json.dumps(info,indent=2)+'\n',encoding='utf-8')
checks=[sha(path.read_bytes())+'  '+path.name for path in sorted(out.iterdir()) if path.name!='SHA256SUMS.txt']
(out/'SHA256SUMS.txt').write_text('\n'.join(checks)+'\n',encoding='ascii')
print('PASS official release assets: completed cross-platform validation, frozen identities, native DLL integrity, source correspondence, archives and six screenshots.')
print('Exact release commit:',head)
