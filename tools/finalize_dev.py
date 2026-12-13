"""Repackage tested CI bytes as persistent DEV downloads, without rebuilding DSP."""
import copy
import hashlib
import json
from pathlib import Path
import shutil
import sys
import zipfile

root = Path(__file__).resolve().parents[1]
artifacts = Path(sys.argv[1])
expected_run = str(int(sys.argv[2]))
for line in (artifacts / 'SHA256SUMS.txt').read_text(encoding='ascii').splitlines():
    digest, filename = line.split()
    if hashlib.sha256((artifacts / filename).read_bytes()).hexdigest() != digest:
        raise RuntimeError('Original CI checksum mismatch: ' + filename)

binary_name = 'Stromclip-0.2-DEV-Windows-x64-VST3.zip'
source_name = 'Stromclip-0.2-DEV-Source.zip'
downloads = root / 'downloads'
downloads.mkdir(exist_ok=True)
with zipfile.ZipFile(artifacts / source_name) as source, zipfile.ZipFile(artifacts / binary_name) as binary:
    if source.testzip() or binary.testzip():
        raise RuntimeError('Corrupt CI archive')
    info = json.loads(binary.read('docs/BUILDINFO.json'))
    if not info['validation_run'].endswith('/actions/runs/' + expected_run):
        raise RuntimeError('Unexpected validation provenance')
    for path in (root / 'Source').glob('*'):
        if path.is_file() and source.read('Source/' + path.name).replace(b'\r\n', b'\n') != path.read_bytes().replace(b'\r\n', b'\n'):
            raise RuntimeError('Production source changed after validation: ' + path.name)
    notices = {
        'Assets/LUCIDE-LICENSE': (root / 'Assets/LUCIDE-LICENSE').read_bytes(),
        'JUCE-LICENSE.md': source.read('third_party/JUCE/LICENSE.md'),
    }
    with zipfile.ZipFile(downloads / binary_name, 'w', compression=zipfile.ZIP_DEFLATED, compresslevel=9) as output:
        for entry in binary.infolist():
            if entry.filename not in notices:
                output.writestr(copy.copy(entry), binary.read(entry.filename))
        for name, data in notices.items():
            output.writestr(name, data)
    for name in ['TESTPROTOKOLL.md', 'BUILDINFO.json', 'screenshots.json']:
        (root / 'docs' / name).write_bytes(binary.read('docs/' + name))
    for name in binary.namelist():
        if name.startswith('docs/Stromclip-0.2-DEV-') and name.endswith('.png'):
            (root/name).write_bytes(binary.read(name))
    plugin_path = 'Stromclip.vst3/Contents/x86_64-win/Stromclip.vst3'
    plugin_hash = hashlib.sha256(binary.read(plugin_path)).hexdigest()
    with zipfile.ZipFile(downloads / binary_name) as result:
        if result.testzip():
            raise RuntimeError('Corrupt finalized archive')
        if hashlib.sha256(result.read(plugin_path)).hexdigest() != plugin_hash:
            raise RuntimeError('Plugin binary changed during packaging')
    info['plugin_sha256'] = plugin_hash
    info['packaging_note'] = 'Native CI binary unchanged; ISC and JUCE license notices added to the Windows ZIP.'
    (root / 'docs/BUILDINFO.json').write_text(json.dumps(info, indent=2) + '\n', encoding='utf-8')
shutil.copyfile(artifacts / source_name, downloads / source_name)
for path in (artifacts / 'pluginval-logs').glob('*.txt'):
    target = root / 'docs' / 'validation' / ('windows-pluginval-' + path.name)
    target.write_bytes(path.read_bytes())
shutil.copyfile(artifacts / 'test-results.txt', root / 'docs' / 'validation' / 'windows-processor.txt')
checksums = []
for name in [binary_name, source_name]:
    checksums.append(hashlib.sha256((downloads / name).read_bytes()).hexdigest() + '  ' + name)
(downloads / 'SHA256SUMS.txt').write_text('\n'.join(checksums) + '\n', encoding='ascii')
print('Verified original CI checksums, archive CRCs, source identity (normalized line endings) and unchanged Windows plugin binary.')
print('Windows plugin SHA256:', plugin_hash)
