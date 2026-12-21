# SPDX-License-Identifier: MPL-2.0
"""Run the three real host executables with the same notes and render two bars of OPEN."""
from pathlib import Path
import base64,hashlib,json,sys,tempfile,os,wave
import subprocess as sp
import numpy as np
hosts=[Path(x).resolve() for x in sys.argv[1:]]
assert len(hosts)==3
for host in hosts:print('host',hashlib.sha256(host.read_bytes()).hexdigest())
cases=[
 (5,[(0,4,77),(4,2,76),(6,2,72),(8,6,79),(16,14,72)],(20,65,65)),
 (2,[(0,4,41),(4,2,40),(6,2,36),(8,6,43),(16,14,41)],(69,65,65)),
 (5,[(0,4,77),(4,2,76),(16,16,72)],(20,20,20)),
 (5,[(0,11,65),(16,9,67),(30,5,76)],(81,81,20)),
 (5,[(30,5,76)],(0,0,99))]
pcs='C C# D Eb E F F# G Ab A Bb B'.split()
def render(i,t,notes,slot,patch,host):
    name='round_sub knit' if t==2 else 'glass_bell rayon'
    seq=f'wait 450\nprojnew\nbpm 120\ntrack {t}\npreset {t} {name}\nknob {t} brain 0\npat {t} 1 32\n'
    for j,d,p in notes:seq+=f'notes {t} 1 {j+1} {d} 96 {pcs[p%12]}{p//12-1}\n'
    seq+=f'preset 4 {patch} knit\nknob 4 vmode poly\nknob 4 brain 0\ntap SEQ\nwait 450\nexpect trk {t}\nprojsave 1\ntap SEL\nrow HARMONIZE\nturn ALGO -1\nwait 220\nexpect dirty 0\ntap PLAY\nwait 200\nexpect hnotes {int(slot!=0)}\nwait 3800\nwav take.wav\nwait 4005\nwavstop\nexpect dirty 0\ntap SEL\nwait 220\ntap PLAY\nwait 320\nexpect wireon 0\nexpect dirty {int(slot!=0)}\nprojsave 1\nprojnew\nprojload 1\nwait 350\npress HOME\ntapkey w1\nrelease HOME\nexpect hdraft {slot}\n'
    with tempfile.TemporaryDirectory() as w:
        f=Path(w)/'a.xy';f.write_text(seq)
        r=sp.run([host,'a.xy','.'],cwd=w,env=dict(os.environ,LOOM_LOAD='0',LOOM_WORK='1'),stdout=sp.PIPE,stderr=sp.STDOUT,text=True,timeout=60)
        if r.returncode:raise SystemExit(r.stdout[-850:])
        with wave.open(str(Path(w)/'take.wav'),'rb') as wav:
            assert wav.getframerate()==44100 and wav.getnchannels()==2 and wav.getsampwidth()==2
            data=wav.readframes(44100*4)
        assert len(data)==44100*4*4
        return np.frombuffer(data,dtype='<i2').astype(float).reshape(-1,2)
audio={}
for i,(t,notes,slots) in enumerate(cases):
    for p,patch in enumerate(['dusty_pad','knit_pluck']):
        ys=[render(i,t,notes,s,patch,h) for h,s in zip(hosts,slots)]
        for a,b in [(0,1),(1,2)]:assert np.array_equal(ys[a],ys[b])==(slots[a]==slots[b]),(i,p,a,b)
        side=0 if i<3 else 1
        for k,y in enumerate(ys[side:side+2]):audio[f'{i}{p}{k}']=y
        print(i,patch,*slots,'PCM peak',max(abs(y).max() for y in ys),flush=True)
out={}
for i in range(len(cases)):
    group={k:y for k,y in audio.items() if k.startswith(str(i))}
    gain=min(16,24600/max(abs(y).max() for y in group.values()))
    for k,y in group.items():
        y=y*gain
        y[:33]*=np.linspace(0,1,33)[:,None]
        y[-132:]*=np.linspace(1,0,132)[:,None]
        with tempfile.TemporaryDirectory() as w:
            f=Path(w)/'take.mp3'
            sp.run(['ffmpeg','-nostdin','-v','error','-threads','1','-f','s16le','-ac','2','-ar','44100','-i','-','-c:a','libmp3lame','-b:a','112k',str(f)],check=True,input=y.astype('<i2').tobytes())
            z=np.frombuffer(sp.check_output(['ffmpeg','-nostdin','-v','error','-threads','1','-i',str(f),'-f','f32le','-']),dtype='<f4').reshape(-1,2)
            assert z.shape==y.shape and np.abs(z).max()<.99 and np.max(np.abs(z))>.001,(k,z.shape,np.max(np.abs(z)))
            out[k]=base64.b64encode(f.read_bytes()).decode()
print('20 MP3s, 176400 stereo frames each. Same gain within each group. All host results validated.')
page=Path(__file__).with_name('player.html.in').read_text()
Path('listen.html').write_text(page.replace('__AUDIO__',json.dumps(out)))
