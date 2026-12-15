# SHROOM Next — UX specification v0.1

Status: proposed, not implemented. Baseline: existing LOOM-8 fork, docs/MANUAL.md. SHRUB comparison and hardware validation pending.

## Preserve before redesign
LOOM already provides eight instrument tracks, 14 engines, eight patterns per track, 32 scenes, song, conductor, throws, weave, automation, two inserts and two sends. Do not duplicate these systems. Keep project format and audio engine unchanged during UX prototyping.

## Physical control contract
| Control | Existing baseline | Next proposal |
|---|---|---|
| ALGORITHM | Track selection | Retain global track selection |
| SELECT | Subpage navigation | Retain; remember subpage per track and page family |
| PRESETS | Preset/context selection | Retain |
| KNOB 1–4 | Context parameters | Retain, always show labels and values |
| HOME | Arrange/Song; shift | Retain scenes/song and existing undo/redo |
| SEQ | Steps; hold to play | Persistent roll; add latched live input as candidate |
| EDIT | Engine | Retain |
| ENV | Envelope/filter | Retain |
| LFO | Modulation | Retain |
| ARP | Players/weave | Retain |
| FX | Inserts/sends/throws | Retain |
| GLO | Mixer/global | Retain |
| SEL | Context menu/confirm | Retain |
| PLAY/REC/SAVE | Transport/record/save | Retain existing semantics |
| OCT-/+ | Octave/bar depending on context | Explicitly label current role |
| 16 white / 11 black keys | Notes, steps, scenes, drum selection | Explicit input-mode indicator; never silently change roles |

## First vertical slice: SEQ
Separate screen page from key input mode. Step mode retains existing white-step/black-drum behavior. Live mode plays notes or drum pads while the same roll and playhead remain visible. REC retains live overdub behavior. Candidate gesture: double-tap SEQ to latch live mode; single SEQ returns to steps. Validate conflicts with existing hold SEQ and step chord editing before adopting. No delayed transport actions.

Persistent state: track, pattern, visible bar, selected drum/note, page family, subpage, input mode. Track switching preserves page family where supported; fallback to first valid subpage with explicit feedback. Remember subpage per track. Clear held-key state safely on mode changes and release sounding notes correctly.

## Screen hierarchy
Header: track / pattern / transport / input mode. Main: roll or parameter view. Footer: four knob labels and values, contextual hints. Use actual framebuffer dimensions and existing fonts, not a desktop-sized mockup. Hold help must not obscure playhead during live input; evaluate overlay timing and available space.

## Performance
Reuse existing scenes, conductor, throws and mixer. Explore direct access to pattern selection and performance macros only after shortcut collision audit. Keep scene mutes distinct from mixer mutes. Snapshot/restore must be non-destructive and explicitly scoped.

## Acceptance tests
- Start transport, open drum SEQ, switch to live pads, play and overdub, return to steps without losing pattern or bar.
- Switch to melodic track, play chords while roll stays visible, return to step edit.
- Existing hold SEQ, step locks, chord editing, undo/redo, panic and transport continue to work.
- No stuck notes on mode changes, no accidental destructive action, no audio interruption.
- Existing projects load unchanged; no audio engine or serialization changes in first slice.

## Next tasks
1. Inspect input dispatch, UI renderer, emulator and tests; map existing gestures and conflicts.
2. Compare SHRUB guide/source and verify hardware display dimensions.
3. Extend existing browser emulator or build a faithful isolated interaction prototype; test with real FM-1 layout.
4. Implement first vertical slice on this branch and run host tests plus hardware validation before merging.
