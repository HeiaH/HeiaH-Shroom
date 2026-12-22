#!/usr/bin/env python3
# SPDX-License-Identifier: MPL-2.0
"""010 integration. Hosts: new card, 0.4.63 card, new standard, 0.4.63 standard.
Only throwaway FAT32 images. No access to USB, devices or user project files.
"""
from pathlib import Path
import os, re, shutil, struct, subprocess as sp, sys, tempfile, zlib
root = Path(__file__).resolve().parents[2]
card, old, std, oldstd = map(lambda f: str(Path(f).resolve()), sys.argv[1:])
def run(*args, **kw):
    return sp.check_output(args, stderr=sp.STDOUT, timeout=60, **kw)
def host(script, binary=card, **flags):
    Path("case.xy").write_text(script+'\n')
    try:
        log=run(binary, "case.xy", ".",env={**os.environ, **flags}).decode()
    except sp.CalledProcessError as e:
        print(e.output.decode()[-1500:])
        raise
    assert "FAIL" not in log and "not saved" not in log, log[-1200:]
    return log
def m(cmd,*args):
    return run(cmd, "-i","card.img", *args)
def read(path):
    return m("mcopy","::/FM1/"+path,"-")
def write(path,data):
    Path("obj").write_bytes(data)
    m("mcopy","-o","obj","::/FM1/"+path)
def tree(name):
    with tempfile.TemporaryDirectory(dir=".") as home:
        m("mcopy","-sm","::/FM1/"+name,home)
        return {str(p.relative_to(Path(home)/name)).upper():p.read_bytes()
                for p in (Path(home)/name).rglob("*") if p.is_file()}
def image():
    shutil.copyfile("seed.img","card.img")
def sample(name):
    return f'wait 2000\nexpect msregs 1 4\nexpect msloaded 1 4\nwav {name}.wav\nplay 4 57 on 40\nwait 600\nplay 4 57 off\nwait 500\nwavstop\n'
mount="sd card.img\ncardin\nwait 500\n"
def main():
    run(sys.executable,root/"tests/card/make_image.py","card.img","--multi")
    m("mren","::/FM1/SHROOM","::/FM1/FM-1_16")
    # Real old K0s, not just a patched version number. Leave slot 3 in flash too.
    make=mount+"""projnew
param 4 0 14
param 4 2 0
param 4 3 64
param 4 4 0
msload 4 Inst/tone.sfz 1
wait 3000
expect msloaded 1 4
"""
    # Include a learned grip and a real Scene chord in all three old slots.
    grip=(root/"tests/scenarios/shroom_grip.xy").read_text().split("projnew")[1].split("expect grip 1")[0]
    make+=grip+"expect grip 1\ntap SEQ\nwait 300\npress HOME\ntapkey w1\nrelease HOME\nwait 300\nkey w1 down\ntapkey w8\nkey w1 up\nkey w4 down\ntapkey w9\nkey w4 up\ntapkey w0\ntap SEL\nexpect hdraft 338\n"
    check="""press HOME
tapkey w1
release HOME
wait 300
expect hdraft 338
press HOME
tapkey b2
release HOME
wait 300
expect trk 3
expect grip 1
"""
    for s in (1,2,3):
        make+=f"bpm {110+s}\nwait 80\nprojsave {s}\n"
    host(make+"storesave seed.bin\nprojload 1\n",old)
    before=tree("FM-1_16")
    shutil.copyfile("card.img","seed.img")
    files={k:v for k,v in before.items() if re.fullmatch(r'PROJ/S[123]K[0-6]|(INST|TAB)/(CUR|PROJ[123])',k)}
    for cut in range(1,len(files)+1):
        image()
        host(mount+"expect projat 2 4", SHROOM_CUT_AFTER=str(cut))
        assert "IMPORT.OK" not in tree("SHROOM")
        host(mount+"expect tempo 113")
        fresh=tree("SHROOM")
        assert "IMPORT.OK" in fresh and all(fresh.get(k)==v for k,v in files.items()),cut
    print(f"PASS {len(files)} interruptions after each verified file, retry, byte compare",flush=True)
    for s in (1,2,3):
        # Both sound engines must start on the same slot, with identical flash
        # and clock. The old firmware touches its native K0 on open: own copy.
        shutil.copyfile("seed.img","prev.img")
        boot="storeload seed.bin\nreboot\nwait 500\n"
        host("sd prev.img\n"+boot+f"projload {s}\nexpect tempo {110+s}\n"+sample("original")+check,old)
        host("sd card.img\n"+boot+f"projload {s}\nexpect tempo {110+s}\n"+sample("check")+check)
        assert Path("check.wav").read_bytes()==Path("original.wav").read_bytes(),s
        assert read(f"SHROOM/PROJ/S{s}K0")==before[f"PROJ/S{s}K0"]
    assert before==tree("FM-1_16")
    print("PASS 3 slots, grip, scene, SFZ audio, legacy K0 unchanged on load, source tree unchanged")
    host(mount+"projload 2\nbpm 135\nwait 60\nprojsave 2\nwait 400")
    assert read("SHROOM/PROJ/S2K0")[4:12]==b'SHRM'+struct.pack('<I',200)
    host(mount+"expect tempo 135")
    assert before==tree("FM-1_16")
    image()
    other=bytearray(before["PROJ/S2K0"])
    struct.pack_into("<I",other,8,40)
    struct.pack_into("<I",other,0,zlib.crc32(other[4:]))
    write("FM-1_16/PROJ/S2K0",other)
    host(mount+"expect tempo 113\nexpect projat 2 0")
    assert "PROJ/S2K0" not in tree("SHROOM")
    print("PASS format 40 skipped, first explicit save upgrades, second boot preserves new data")
    image()
    m("mmd","::/FM1/SHROOM","::/FM1/SHROOM/TAB")
    write("SHROOM/TAB/CUR",b'locked')
    m("mattrib","+r","::/FM1/SHROOM/TAB/CUR")
    host(mount+"expect projat 2 4\nexpect sd_present 0")
    assert "IMPORT.OK" not in tree("SHROOM") and before==tree("FM-1_16")
    image()
    free=int(re.search(rb'([0-9 ]+) bytes free',m("mdir","::")).group(1).replace(b' ',b''))
    with open('full','wb') as f: f.truncate(free)
    m("mcopy","full","::/")
    host(mount+"expect projat 2 4\nexpect sd_present 0")
    assert before==tree("FM-1_16")
    print("PASS read-only destination and full FAT32 lock card slots")
    image()
    host(mount+"projnew\nbpm 125\nwait 50\nprojsave 1\nwait 500\nstoresave alt.bin")
    earlier=read("SHROOM/PROJ/S1K0")
    host("sd card.img\nstoreload alt.bin\nreboot\nwait 1000\nbpm 145\nwait 60\nprojsave 1\nwait 800")
    newer=tree("SHROOM")
    assert newer['PROJ/S1K0']!=earlier
    host("sd card.img\nstoreload alt.bin\nreboot\nwait 800\nexpect tempo 125\nbpm 123\nwait 50\nprojsave 1\nwait 500")
    saved=tree("SHROOM")
    for k in newer:
        if k.startswith('PROJ/S1K') or k in ('TAB/PROJ1','INST/PROJ1'):
            assert saved[k+'.BAK']==newer[k],k
    host(mount+"expect tempo 123")
    write("SHROOM/PROJ/S1K0",earlier)
    assert 'copy-start' in host("sd card.img\nstoreload alt.bin\nreboot\nwait 900\nbpm 160\nwait 100\nprojsave 1\nwait 200\nstoresave newer.bin",SHROOM_COPY_TRACE="1")
    latest=read("SHROOM/PROJ/S1K0")
    write("SHROOM/PROJ/S1K0",earlier)
    host("sd card.img\nstoreload newer.bin\nreboot\nwait 1000")
    assert read("SHROOM/PROJ/S1K0")==latest
    print("PASS .BAK of newer slot and tables, flash ahead caught up")
    image()
    log=host(mount+"projnew\nprojsave 3\nwait 2500\nprojsave 3\nwait 2500",SHROOM_COPY_FAIL="1",SHROOM_COPY_TRACE="1")
    calls=[int(v) for v in re.findall('copy-start ([0-9]+)',log)]
    assert len(calls)==6 and min(b-a for a,b in zip(calls,calls[1:]))>=500,calls
    chords='\n'.join(x for x in (root/'tests/card/proj.xy').read_text().splitlines() if x.startswith('chord '))
    image()
    log=host(mount+'projnew\n'+chords+'\nprojsave 3\nwait 500',SHROOM_COPY_TRACE="1")
    writes=re.findall('copy-object (\\d) (\\d+)',log)
    assert ''.join(x[0] for x in writes[-7:])=='1234560'
    print("PASS retry times (ms)",calls,"large copy bytes",sum(int(x[1]) for x in writes[-7:]),"host CPU us",re.findall('copy-cpu-us (\\d+)',log)[-1])
    image()
    script=(root/'tests/card/factory.xy').read_text().split('cardrm')[0].replace('build/gen/card.img','card.img').replace('cardcheck','cardin')
    # Old demo projects start on the harmony track, factory.xy assumes T1.
    host(script.replace("cardin\n", "cardin\nprojnew\n"))
    print("PASS factory fallback")
    # Exercise both backup directions with actual persisted SHROOM extensions.
    for feature,stop,check in [('shroom_grip','expect grip 1','expect grip 1'),
            ('shroom_matrix','expect route1 100','expect route1 100'),
            ('shroom_scene_build','expect hdraft 342','scene 2\npress HOME\ntapkey w1\nrelease HOME\nexpect hdraft 342'),
            ('shroom_band','expect hlink 1','expect hslots 2\nexpect hlink 1\nexpect hvoice 3')]:
        script=(root/f'tests/scenarios/{feature}.xy').read_text().split(stop)[0]+stop+'\n'
        host(script+"bpm 111\nwait 80\nprojsave 1\nstoresave std.bin\nbackup out:from.loom8",std)
        image()
        host(mount+"restore out:from.loom8\nwait 1500\nprojload 1\nwait 100\nexpect tempo 111\n"+check+"\nprojsave 1\nwait 400\nbackup out:return.loom8")
        host("restore out:return.loom8\nwait 1500\nprojload 1\nwait 100\nexpect tempo 111\n"+check,std)
        print("PASS standard -> card -> standard",feature)
    host("storeload std.bin\nreboot\nwait 500\ntap SEQ\nturn K1 1\ntapkey w3\nwait 9000\nstoresave after.bin",oldstd)
    host("storeload after.bin\nreboot\nwait 800\nexpect tempo 111\nexpect hlink 1",std)
    print("PASS 0.4.63 standard did not autosave over format 200")

with tempfile.TemporaryDirectory() as td:
    os.chdir(td)
    main()
