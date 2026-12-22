// SPDX-License-Identifier: MPL-2.0
// Immutable module registry, shared by the pure reducer and the panel.
// Unimplemented entries remain doors without musical behaviour.
const Doors = [
  {name:'Groove',icon:'beat',button:'W1',group:0},
  typeof module!=='undefined'?require('./harmony.js'):Harmony,
  {name:'Melody',icon:'lead',button:'W3',group:2},
  {name:'Song',icon:'song',button:'W4',group:3},
  {name:'Live',icon:'live',button:'W5',group:4},
  ...[['Envelope','env','ENV'],['LFO','lfo','LFO'],['Arpeggio','arp','ARP'],['Effects','fx','FX']]
    .map(([name,icon,button])=>({name,icon,button,group:5}))
].map(d=>Object.freeze(d))
Object.freeze(Doors)
if (typeof module !== 'undefined') module.exports=Doors
