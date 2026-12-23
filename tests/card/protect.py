#!/usr/bin/env python3
# SPDX-License-Identifier: MPL-2.0
"""010 integration. The card suite needs just the current card host.
Pass three extra hosts for migration and backup comparisons:
0.4.63 card, new standard, 0.4.63 standard.
Only throwaway FAT32 images. No access to USB, devices or user project files.
"""
from pathlib import Path
import os, re, shutil, struct, subprocess as sp, sys, tempfile, zlib
root = Path(__file__).resolve().parents[2]
kit = "--baukasten" in sys.argv
# MYCEL copies from classic SHROOM's folder as classic SHROOM does from its own old one
MAGIC = b'MYCL' if kit else b'SHRM'
NEW, OLD = ("MYCEL", "SHROOM") if kit else ("SHROOM", "FM-1_16")
if kit:
    sys.argv.remove("--baukasten")
if len(sys.argv) not in (2,5):
    sys.exit("protect.py [--baukasten] CARD [OLD_CARD STANDARD OLD_STANDARD]")
card = str(Path(sys.argv[1]).resolve())
old, std, oldstd = [str(Path(f).resolve()) for f in sys.argv[2:]] or (None,None,None)
def run(*args, **kw):
    return sp.check_output(args, stderr=sp.STDOUT, timeout=60, **kw)
def host(script, binary=card, **flags):
    Path("case.xy").write_text(script+'\n')
    try:
        log=run(binary, "case.xy", ".",env={**os.environ, **flags}).decode()
    except sp.CalledProcessError as e:
        print(e.output.decode()[-1500:])
        raise
    assert not re.search(r"^FAIL",log,re.M) and "not saved" not in log.lower(), log[-1200:]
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
def flash(path):
    data = Path(path).read_bytes()
    pieces = []
    pos = 0
    while pos < len(data):
        size, = struct.unpack_from('<i', data, pos)
        pos += 4
        pieces.append(data[pos:pos+max(0,size)])
        pos += max(0,size)
    assert pos == len(data) and len(pieces) >= 23
    return pieces

def stage_aborted_restore():
    # The backup writer stages a delete as a CRC-only file. A second .NEW
    # simulates a staged replacement. Neither may affect the live projects.
    write(NEW+"/PROJ/S2K0.NEW", bytes(4))
    write(NEW+"/PROJ/S1K1.NEW", struct.pack("<I",zlib.crc32(b"stale"))+b"stale")

def foreign_and_failure():
    # A same-slot foreign project must survive a failed archive attempt.
    # A second successful visit must leave the preceding archive untouched.
    image()
    host(mount+"projnew\nbpm 139\nwait 80\nprojsave 1\nwait 500\nstoresave local.bin")
    first = tree(NEW)
    slots = {k:v for k,v in first.items() if k.startswith("PROJ/")}
    raw = flash("local.bin")
    assert raw[2].startswith(MAGIC) and raw[3]
    raw[2] = b'LOM8'+struct.pack('<I',40)+raw[2][8:]
    raw[9] = b'NEXT'+struct.pack('<I',201)+raw[2][8:]
    raw[10] = raw[3]
    # Two distinct slot numbers and headers; neither is an eligible SHROOM project.
    Path("other.bin").write_bytes(b''.join(struct.pack('<i',len(v))+v for v in raw))
    boot = "sd card.img\nstoreload other.bin\nlisten\nreboot\nwait 800\n"
    assert "PROJ/S2K0" in slots
    stage_aborted_restore()
    path = NEW+"/PROJ/S2K0.NEW"
    m("mattrib","+r","::/FM1/"+path)
    log = host(boot+"expect sd_present 0\nexpect projslot 0\nstoresave blocked.bin")
    assert "IMPORT FAILED" in log and flash("blocked.bin")[2:23] == raw[2:23]
    disk = tree(NEW)
    assert all(disk.get(k)==v for k,v in slots.items())
    assert not any(k.startswith("FREMD/") for k in disk)
    print("PASS N1 read-only restore remnant blocks mount before any foreign slot is released")
    m("mattrib","-r","::/FM1/"+path)
    log = host(boot+"expect sd_present 0\nexpect projslot 0\nstoresave failed.bin",SHROOM_COPY_FAIL="1")
    assert "IMPORT FAILED" in log and flash("failed.bin")[2:23] == raw[2:23],log[-500:]
    assert {k:v for k,v in tree(NEW).items() if k.startswith("PROJ/")} == slots
    print("PASS B1 archive failure keeps both foreign slots in flash, leaves PROJ intact")
    log = host(boot+"expect sd_present 0\nexpect projslot 0\nstoresave mismatch.bin",SHROOM_VERIFY_FAIL="1")
    assert "IMPORT FAILED" in log and flash("mismatch.bin")[2:23] == raw[2:23],log[-500:]
    disk = tree(NEW)
    assert disk['FREMD/2/S1K0'][4:] == raw[2] and disk['FREMD/2/S2K0'][4:] != raw[9]
    assert all(disk.get(k)==v for k,v in slots.items())
    print("PASS B1 read-back mismatch on second K0 keeps both slots, including verified first slot")
    for generation in (3,4):
        if generation == 3:
            stage_aborted_restore()
        host(boot+"expect tempo 139\nexpect projslot 1\nstoresave live.bin")
        current = flash("live.bin")
        assert current[2].startswith(MAGIC) and not any(current[9:16])
        disk = tree(NEW)
        for g in range(3,generation+1):
            for i,buf in enumerate(raw[2:23]):
                if buf:
                    assert disk[f'FREMD/{g}/S{1+i//7}K{i%7}']==struct.pack('<I',zlib.crc32(buf))+buf
        assert {k:v for k,v in disk.items() if k.startswith("PROJ/")} == slots
    print("PASS N1 staged delete and replacement discarded, all live project files byte-identical across reboots")
    print("PASS B1 separate verified archives across two switches, same-slot SHROOM project loaded")
    # Refuse the first flash write of lp_in. An edit followed by autosave
    # must not replace good data, even once the store is writable again.
    host("sd card.img\nflash_fail 1\ncardin\nwait 500\nexpect projslot 0\nflash_fail 0\n"
         "bpm 157\nwait 80\ntapkey w3\nwait 9000\nexpect projslot 0")
    assert {k:v for k,v in tree(NEW).items() if k.startswith("PROJ/")} == slots
    host(mount+"expect tempo 139")
    print("PASS B1 failed lp_in leaves no autosave target, original reloads after retry")
    # Control: a committed restore has emptied flash. Its staged deletion
    # must still take effect; merely ignoring every .NEW would break this.
    write(NEW+"/PROJ/S2K0.NEW",bytes(4))
    host(mount+"expect tempo 139\nexpect projat 2 0")
    disk = tree(NEW)
    assert "PROJ/S2K0" not in disk and "PROJ/S2K0.NEW" not in disk
    assert disk["PROJ/S1K0"]==slots["PROJ/S1K0"]
    print("PASS N1 empty flash retains the committed-restore path")


def short_legacy(before):
    for length in (0,11):
        image()
        write(OLD+"/PROJ/S1K0",before['PROJ/S1K0'][:length])
        source = tree(OLD)
        start = "sd card.img\nlisten\ncardin\nwait 700\nexpect sd_present 1\nexpect tempo 113\nexpect projat 1 0\n"
        for attempt in (0,1):
            log = host(start)
            assert log.count("OLD SLOT SKIPPED")==1-attempt,log[-600:]
            assert tree(OLD)==source
            dest = tree(NEW)
            assert 'IMPORT.OK' in dest and not any(k.startswith("PROJ/S1") for k in dest)
            for k,v in source.items():
                if k.startswith(("PROJ/S2","PROJ/S3")):
                    assert dest[k]==v
    print("PASS B2 0 and 11 byte legacy headers, one warning, other projects and card available on both boots")

def seed():
    run(sys.executable,root/"tests/card/make_image.py","card.img","--multi")
    if kit:                                  # (make_image: the factory sounds in classic SHROOM's folder)
        m("mren","::/FM1/SHROOM","::/FM1/"+NEW)
    check=None
    if old:
        check=make_old_slots()
    else:
        # For CI, exercise the import walk with a synthetic legacy header.
        # Both versions share the same K0 layout. Only the four-host run
        # can prove compatibility with an actual pre-200 writer.
        script = mount+"projnew\n"
        for slot in (1,2,3):
            script+=f"bpm {110+slot}\nwait 80\nprojsave {slot}\nwait 500\n"
        host(script)
        for slot in (1,2,3):
            name=f"{NEW}/PROJ/S{slot}K0"
            header=bytearray(read(name))
            assert header[4:12]==MAGIC+struct.pack('<I',200)
            header[4:12]=b'LOM8'+struct.pack('<I',39)
            struct.pack_into('<I',header,0,zlib.crc32(header[4:]))
            write(name,header)
        m("mren","::/FM1/"+NEW,"::/FM1/"+OLD)
    shutil.copyfile("card.img","seed.img")
    return tree(OLD),check

def make_old_slots():
    m("mren","::/FM1/"+NEW,"::/FM1/"+OLD)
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
    return check

def compare_old(before,check):
    for s in (1,2,3):
        # Both sound engines must start on the same slot, with identical flash
        # and clock. The old firmware touches its native K0 on open: own copy.
        shutil.copyfile("seed.img","prev.img")
        boot="storeload seed.bin\nreboot\nwait 500\n"
        host("sd prev.img\n"+boot+f"projload {s}\nexpect tempo {110+s}\n"+sample("original")+check,old)
        host("sd card.img\n"+boot+f"projload {s}\nexpect tempo {110+s}\n"+sample("check")+check)
        assert Path("check.wav").read_bytes()==Path("original.wav").read_bytes(),s
        assert read(f"{NEW}/PROJ/S{s}K0")==before[f"PROJ/S{s}K0"]
    assert before==tree(OLD)
    print("PASS 3 slots, grip, scene, SFZ audio, legacy K0 unchanged on load, source tree unchanged")

def main():
    before,check=seed()
    files={k:v for k,v in before.items() if re.fullmatch(r'PROJ/S[123]K[0-6]|(INST|TAB)/(CUR|PROJ[123])',k)}
    for cut in range(1,len(files)+1):
        image()
        host(mount+"expect projat 2 4", SHROOM_CUT_AFTER=str(cut))
        assert "IMPORT.OK" not in tree(NEW)
        host(mount+"expect tempo 113")
        fresh=tree(NEW)
        assert "IMPORT.OK" in fresh and all(fresh.get(k)==v for k,v in files.items()),cut
    print(f"PASS {len(files)} interruptions after each verified file, retry, byte compare",flush=True)
    if old:
        compare_old(before,check)
    host(mount+"projload 2\nbpm 135\nwait 60\nprojsave 2\nwait 400")
    assert read(NEW+"/PROJ/S2K0")[4:12]==MAGIC+struct.pack('<I',200)
    host(mount+"expect tempo 135")
    assert before==tree(OLD)
    image()
    other=bytearray(before["PROJ/S2K0"])
    struct.pack_into("<I",other,8,40)
    struct.pack_into("<I",other,0,zlib.crc32(other[4:]))
    write(OLD+"/PROJ/S2K0",other)
    host(mount+"expect tempo 113\nexpect projat 2 0")
    assert "PROJ/S2K0" not in tree(NEW)
    print("PASS format 40 skipped, first explicit save upgrades, second boot preserves new data")
    image()
    m("mmd","::/FM1/"+NEW,"::/FM1/"+NEW+"/TAB")
    write(NEW+"/TAB/CUR",b'locked')
    m("mattrib","+r","::/FM1/"+NEW+"/TAB/CUR")
    host(mount+"expect projat 2 4\nexpect sd_present 0")
    assert "IMPORT.OK" not in tree(NEW) and before==tree(OLD)
    image()
    free=int(re.search(rb'([0-9 ]+) bytes free',m("mdir","::")).group(1).replace(b' ',b''))
    with open('full','wb') as f: f.truncate(free)
    m("mcopy","full","::/")
    host(mount+"expect projat 2 4\nexpect sd_present 0")
    assert before==tree(OLD)
    print("PASS read-only destination and full FAT32 lock card slots")
    image()
    host(mount+"projnew\nbpm 125\nwait 50\nprojsave 1\nwait 500\nstoresave alt.bin")
    earlier=read(NEW+"/PROJ/S1K0")
    host("sd card.img\nstoreload alt.bin\nreboot\nwait 1000\nbpm 145\nwait 60\nprojsave 1\nwait 800")
    newer=tree(NEW)
    assert newer['PROJ/S1K0']!=earlier
    host("sd card.img\nstoreload alt.bin\nreboot\nwait 800\nexpect tempo 125\nbpm 123\nwait 50\nprojsave 1\nwait 500")
    saved=tree(NEW)
    for k in newer:
        if k.startswith('PROJ/S1K') or k in ('TAB/PROJ1','INST/PROJ1'):
            assert saved[k+'.BAK']==newer[k],k
    host(mount+"expect tempo 123")
    write(NEW+"/PROJ/S1K0",earlier)
    assert 'copy-start' in host("sd card.img\nstoreload alt.bin\nreboot\nwait 900\nbpm 160\nwait 100\nprojsave 1\nwait 200\nstoresave newer.bin",SHROOM_COPY_TRACE="1")
    latest=read(NEW+"/PROJ/S1K0")
    write(NEW+"/PROJ/S1K0",earlier)
    host("sd card.img\nstoreload newer.bin\nreboot\nwait 1000")
    assert read(NEW+"/PROJ/S1K0")==latest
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
    if kit:
        script = script.replace("spin ALGO 2", "press HOME\ntapkey b2\nrelease HOME")
    # Old demo projects start on the harmony track, factory.xy assumes T1.
    host(script.replace("cardin\n", "cardin\nprojnew\n"))
    print("PASS factory fallback")
    short_legacy(before)
    foreign_and_failure()
    if not old:
        return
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
