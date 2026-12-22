// SPDX-License-Identifier: MPL-2.0
// These are descriptors, not composition engines. A shared visibility bit
// exposes the four depth pages together. The example contains rendered notes.
const Doors = [
  ['Groove','beat','W1',0], ['Harmony','chord','W2',1], ['Melody','lead','W3',2],
  ['Song','song','W4',3], ['Live','live','W5',4], ['Envelope','env','ENV',5],
  ['LFO','lfo','LFO',5], ['Arpeggio','arp','ARP',5], ['Effects','fx','FX',5]
].map(([name,icon,button,group])=>({name,icon,button,group}))
if (typeof module !== 'undefined') module.exports=Doors
