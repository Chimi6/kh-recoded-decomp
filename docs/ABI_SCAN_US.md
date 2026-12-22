# US calling-convention scan

Where the US (`BK9E`) C leaned on the ARM calling convention instead of saying what the ROM does,
found with `tools/abi_scan.py` and fixed in branch `us-abi` (from `us-ov041`). The EU side was
fixed upstream in kh-recoded-decomp issues #3, #4, #5, #6, #9 and #12; this does the same for the
US units, with the same wording and method: every changed unit still compiles to the ROM's bytes
with CodeWarrior.

## The tool

```
python tools/abi_scan.py scan        # report in build/abi_scan/report.json (about a minute)
python tools/abi_scan.py show func_ov001_0207f0b8    # ROM params, return r0, every call site
python tools/abi_scan.py verify --eu FILE...         # US match check, and EU wrapper objects before/after
python tools/abi_scan.py fix-short   # pass the caller's parameter or a constant where the ROM does
python tools/abi_scan.py fix-struct  # portable blocks for structure results declared in the other form
```

ROM side (`tools/abi_rom.py`): every US function in the dsd symbol lists is disassembled with
capstone (ARM or Thumb as `symbols.txt` says) from its entry, following branches and mwcc's ARM and
Thumb switch tables. Liveness of r0-r3 is solved over the whole program: a call reads what its
callee reads, so a register passed through a short call counts for the caller too. Conditional
execution is followed path by path (`ldrne r1, ...; strne r1, ...` reads nothing), a
`push {r3, lr}` is stack alignment, a first `push {r0-r3}` is a variadic spill, `mrc` writes its
register, and a call into an address several overlays share reads only what every candidate reads.
A forward pass gives each call site a symbolic value for r0-r3 (`param1`, `const(0x8)`,
`ret(func@addr)`, `load(param0+0x18)`, `&local(-40)`; `?` where paths disagree) and records what r0
holds at each return.

C side: clang's JSON AST of each matched unit (`--target=armv5te-none-eabi`, project headers; only
what the C says is used). For each call: the callee, the argument words (a structure result adds
the address word mwcc passes in r0), whether the result is used, the prototype it goes through. C
calls are paired with the ROM's calls to the same bound address in order (in loops and duplicated
code all ROM sites are compared).

The four classes:

- **short**: a call passes fewer words than the callee reads. `actionable` when every missing
  register up to the last one holds something the caller meant (its own declared parameter, a
  constant, an address, a load, the previous call's result); not when it is a leftover (clobbered
  by a call, a call's r1, an undeclared parameter, paths disagreeing).
- **void**: a caller uses r0 after a call to a function the C defines `void`.
- **struct**: a function some units declare `T f(...)` (T a structure) and others `void f(T *, ...)`.
- **forward**: an unprototyped forwarder `T f() { return g(); }`, or any definition declaring fewer
  parameter words than its ROM code reads.

Tests: `tests/test_abi_scan.py` (synthetic ARM/Thumb code for the liveness, the conditional pairs
and the call results; a clang summary of a small unit; the value classes and argument builder).

## Counts

Scan of `us-ov041` (2600b3c70) against the scan of this branch, same tool. Sites are call sites
(short, void), functions (struct, forward).

| Class | Found | Fixed | Left |
|---|---:|---:|---:|
| short (all) | 164 | 119 | 45 |
| short, actionable | 110 | 100 | 10 |
| void (call sites; 39 definitions) | 139 | 135 | 4 |
| struct (functions) | 33 | 27 | 6 |
| forward (functions) | 41 | 24 | 17 |

Changed: 176 units under `src/`, 52 of them shared bodies that EU wrappers include. No file under
`eu/` changed.

## Verification

- Every changed unit was rebuilt with its recorded compiler and compared with the ROM
  (`abi_scan.py verify`): all match.
- For every changed shared body, each EU wrapper that includes it was compiled with its EU compiler
  (from `eu/config/arm9/file_compilers.json`) on the old and the new source, and the objects' code,
  data and relocations compared: none changed. (The EU ROM is not set up in this checkout, so the
  EU gate itself was not run; identical objects link to the same modules.)
- `python tools/khrecoded.py progress`: all 10,373 US matches verified, 95.039% as before.
- `python tools/khrecoded.py check --profile ci`: passed (32 tests).
- `python tools/khrecoded.py link`: exact linked ROM match (SHA-256 929f36f1...3fd3), all 108 modules byte-exact.

## What was fixed

**Short calls** (commits f1d7484d6, 25e5af318):

- 52 units passed nothing (or too little) where the ROM hands over the caller's own parameter:
  `fix-short` added the argument and the prototype (the caller's parameter type, so no conversion).
  Among them every ov021 script operand helper calling `func_ov021_020b0374(context, operands)`, the
  ov001 field-object resource helpers (`func_ov001_0207ee14/0207ee48/0207f028/0207f7a4(index)`),
  `func_ov001_0208635c(owner, kind)`, `func_ov001_02087224`, `func_ov016_020a6dc4/dd8`,
  `func_ov000_02061b88` (the brightness), `func_ov001_02089584` (the matrix for the first
  `MTX_Identity33`), `GetStageRowIndex_0209c228(assignRow)`, `CompleteFileTransfer_0200b178`.
- 32 units by hand: frees and destroys of the pointer just tested (`NNSi_FndFreeFromDefaultHeap`,
  `PXI_Init_0202a638` = `DestroyRegisteredObject`, `func_0202eee8`; ov001 0207ae58, 020646b8,
  02074cc0, 0207f1e8, 0207f244, 02063c54, 0206fbec, 0207ef78, 0207a944, 0207a4a0, ov010 020a1808),
  previous call results (`func_0200a0fc(func_02009b38())`, ov028/ov030/ov007 `func_ov001_02067ed4`
  chains, `func_ov021_020af4ac(ActorChannel_SelectBuffer())`, ov016 020a2000 and 020a31f0, ov021
  020b1be4 and 020b2860, ov028 020bab00 and 020bb194, ov030 020ba824, ov040 ShutdownScreenWork,
  ov015 advance_wireless_task_step), loaded fields (ov001 0207b3e4/0207b408 panel, 02091ac0, ov040
  UpdateAreaSceneState's pending reward, ov085 RedrawShopMenu's cursor, ov087 020c7b64's selection).
  Where the C reloaded the tested value, it now keeps it in a local, which is what gives the ROM's
  code.

**Void results** (6a66ef2dd): 37 definitions return what they leave in r0, typed as their callers
read it: their last (tail) call's result (`func_02008d24` = `GX_ResetBankForTex`,
`func_020351b8`/`ResetAndQueryWorldCollision`, `BindDescriptor0`, `UpdateScreenWidgetLayer`,
`SNDi_LockMutex_020baf94`, ...), both branches' results (`BuildTabItemList`,
`MenuPanel_ApplyCategoryFilter` ov076/ov077, `ReadActiveMenuState` returning 0 or its call's
result), the stored result (`CreateOverlayTask`, `AllocEffectBufferSlot`), a handler's result
(`PopSessionQueue`, `DispatchModeHandler`), their first argument (`InitImageQuad` ov075/076/077) and
the status flags (`func_02002ed8`).

**Forwarders and undeclared parameters** (986dea3ae): 8 jump-only forwarders take and pass the
parameter list of the function they jump to (`PXI_Init_02013128`, `_02028dac`, `_02028db8`,
`_0202a638`, `_0204f00c`, `_0204f0b4`, ov001 `_02088a88`, ov015 `_02074e74`); 6 table-called
handlers take the work pointer their callee reads (ov015 02072860/878/890, ov093 020bf5ac/5e0, ov103
020bed00); 10 functions declare the registers they pass on (`func_02001908`, `func_0202f4b8`,
`func_020367b0/c0`, `StopSeqArcOrDefault`, `func_ov001_0206dc4c(index)`, `func_ov001_0208a3bc`,
`func_ov021_020adfb8`, `func_ov021_020b2380`, `func_ov059_020cf394`).

**Structure results** (95896a958): 46 declarations in 36 units sit in portable blocks as EU #4 did.
CodeWarrior keeps the unit's form (its tokens are unchanged, so is the code); other compilers
declare the defining form and call it through a static inline `fValue` (definition writes through a
pointer) or `fInto` (definition returns the structure). `fix-struct` checks the other branch with
clang. Among them `FloorDiv_02021b08` in `func_02022674` (the native port's `div_t` patch) and the
collision helpers.

## Left, with reasons

**short, actionable (10)**

- `HandleFallingPieceInput`, `HandleDirectionalPrompt` -> `LoadMenuPhaseGraphics_0207e0b8` (5): its
  second word is read only on the switch's default path, which no caller reaches (as upstream left
  it on EU).
- `StageStateCommandMenu_020bf904` -> `FindFieldMenuEntryValueById_020789b8`: r1 holds an address
  the caller was computing for something else; the callee reads r1 only on a path the C excludes.
- ov075/076/077/078 menu shutdowns -> `func_ov045_020be6a0` (4): the C names ov045's function at an
  address ov039 shares; the menus run with ov039 loaded, whose function there takes no argument.
  The name is likely the wrong overlay (as the native port found for ov053-057).

**short, leftovers (35)**: the register holds nothing the caller meant at every site (`?` 19, a
callee-clobbered register 7, a call's r1 4, an undeclared parameter 5): the callee reads it only on
paths those callers do not take (path-insensitive liveness counts any read). Includes the two DS
Protect thunks `PXI_Init_020d2e58`/`_020d30bc`, which jump with seven arguments (three on the
stack) and stay unprototyped, as upstream left them.

**void (4 call sites, 2 functions)**: `func_ov017_020a29f4` -> `func_020bd6ec` and three ov040/ov041
callers of `func_020bb054`: addresses several overlays share and the C's name gives no overlay; the
void definition the scan pairs them with (ov032 `FollowChainLeader`, ov031 `UpdateSceneScroll`) is
likely not the function they call.

**struct (6)**: `AverageVecs_0204b604` (variadic pointer form; no inline helper can forward `...`),
`MeasurePanelTextPrimary/Secondary` (ov002/ov015 callers pass `int size[2]`, not the structure
type), `NormalizeVectorInto`, `ComputeVectorRejection`, `ActivateSpawnUnit` in
`TestSegmentAgainstCylinder` and `func_ov030_020bcea0` (the other branch does not compile with clang
without types the unit lacks).

**forward (17)**: definitions whose extra reads are leftovers at every direct call (ov001 menu
item tests, `ApplyCurrentFieldMode`, `func_ov001_020789b8` whose r1 read is on the empty-list path,
the movie subtitle decoders in ov003/ov022, `NNS_SndPlayerPause`, `Actor_ChangeMotion`, ov075
`IsMenuModeUnlocked`/`GetModeLabelColor`) and the two DS Protect thunks.

**Not covered by the scan**: indirect calls (function pointers) are not paired with C calls; struct
arguments passed by value are not counted (no site found); the integer width class of EU #9 is not
part of this scan.

## Second pass (branch `us-abi2`)

The first pass missed sites where the register's value is lost on the way to the call: the native
port froze entering the Keyhole in `func_ov017_020a51c8`, a chain walk calling
`func_ov001_0208635c(pool, index)` through `extern unsigned int func_ov001_0208635c();` with the pool
alone. The ROM loads the next index (+0x56) into r1 for the `< 0` test and leaves it there for the
call; on the second trip round the loop the forward pass's value was `?`, so the site counted as a
leftover. What changed in the tool:

- **Writes that reach the call.** The forward pass also carries, for r0-r3, the instructions that
  wrote them. Where the symbolic value is lost (a loop variable, an if's arms), a call site names
  them: `reach(ldrsh r1, [r0, #0x56] @20a2888)` when one instruction (or copies of it) wrote the
  register on every path, `mixed(a | b)` for up to four. Both count as meant unless one of the writes
  is a call's r1-r3 or the entry value of a parameter the caller does not declare.
- **Forwarding chains.** A register a caller passes on without declaring it (`param2 (undeclared)`)
  is followed to every ROM caller of that caller, and on up while it stays undeclared (`chain` in
  the report, for short and forward sites).
- **Calls through a register.** `ldr r3, =f; bx r3` (a long tail call) and `blx r3` with a
  function's address from a literal are calls of `f` (they were indirect); liveness is solved again
  with them.
- **noproto**: every call through a declaration with no prototype whose callee reads registers is
  listed, `short` or `complete`.

Tests: a Thumb loop that leaves a loaded value in r1 for the call (`reach`), a three-function chain
(`chain_values`), the `reach`/`mixed` value classes.

Scan of `us-abi` (8e842b87d) with the new tool against this branch:

| Class | Found | Fixed | Left |
|---|---:|---:|---:|
| short (all) | 45 | 3 | 42 |
| short, actionable (new tracing) | 16 | 3 | 13 |
| noproto (calls) | 1,443 | - | 4 short (in the short list), 1,439 complete |
| forward (functions; chains followed) | 17 | 0 | 17 |
| void, struct | 4, 6 | 0 | 4, 6 |

Fixed (70050b52f): `func_ov017_020a51c8` and `func_ov020_020a2878` pass the next index
(`*(short *)(entry + 0x56)`) to `func_ov001_0208635c(pool, index)`; `func_ov001_020691d4` passes the
node it walks to `ReleaseTaskNode_02069030(node)` (r0: the list head, the next node or the previous
release's result, on the three paths). The three units are not shared with EU (no wrapper includes
them); each still compiles to the ROM's bytes.

Left, actionable by the new tracing but reviewed:

- the 10 of the first pass (above);
- `HandleFallingPieceInput`'s third call of `LoadMenuPhaseGraphics_0207e0b8` (`mixed` of two stack
  loads and an increment): the same default-path read as its other calls;
- `decodeMovieSubtitleCodeUnit_02064ac0` (ov003) and `_020a8b90` (ov022) -> the stream event
  handlers (`func_ov003_020649fc`, `HandleMovieStreamEvent_020a8acc`): r3 is the handlers' own
  `counter`, read uninitialised when the stream's mode is above 4 (the C's switch has no default);
  the `reach(add r3, lr, #1)` is the decoder's cursor arithmetic, not an argument. The forward chains
  above the decoders end in callee-clobbered registers.

The other 29 are leftovers as before; with the reaching writes, the `?` sites resolve to `mixed`
writes that include call-clobbered registers (ov075 menus, ov054 `RefreshModeMenuHighlights`,
`StageStateCommandMenu`'s `ApplyCurrentFieldMode` call) or an undeclared entry value (the subtitle
decoders), or stay `?` past four writes (`Actor_SelectAction` -> `Actor_ChangeMotion`, whose r3 read
is on a path its range tests exclude; `SelectMatrixNode`). No forward chain reaches a meant value at
every caller.

Not covered: 142 calls pass a structure by value (all through full prototypes; their words are not
counted), 1,328 C calls through function pointers are not paired, and 76 C calls have no ROM call to
the bound address (veneers and calls the ROM makes to addresses not in the symbol lists).

Verification: the three units with `abi_scan.py verify`; `khrecoded.py progress` (all 10,373 US
matches rebuilt and verified, 95.039%), `khrecoded.py check --profile ci` (34 tests),
`khrecoded.py link` (exact linked ROM match, SHA-256 929f36f1...3fd3).

The native port can drop `port/patches/ov017/func_ov017_020a51c8.patch` and
`port/patches/ov020/func_ov020_020a2878.patch`. `func_ov001_020691d4` (the task list's release of
nodes with id 0xf8 and above) had no port patch yet: natively it would have released garbage.

## For the native port (khReVita)

Its patches these commits make unnecessary (`port/patches/`): arm9 `func_02008d24`,
`func_0202f4b8`; ov000 `func_ov000_02061b88`; ov001 `func_ov001_02063c54`, `_020646b8`,
`_020664f0`, `_020688d4`, `_0206c9c0`, `_0206dc4c`, `_0206fbec`, `_02074cc0`, `_02078cf8`,
`_02078d7c`, `_0207a944`, `_0207abdc`, `_0207ae58`, `_0207b3e4`, `_0207b408`, `_0207ef78`,
`_0207f038`, `_0207f0a8`, `_0207f0b8`, `_0207f1e8`, `_0207f244`, `_0207f824`, `_0207f84c`,
`_0207f884`, `_0207f998`, `_0207f9fc`, `_02086308`, `_0208877c`, `_02089584`, `_02091ac0`; ov016
`func_ov016_020a6dc4`, `_020a6dd8`; ov021 `func_ov021_020b2024`, `_020b22ec`, `_020b2380`,
`_020b2860`, `_020b2fcc`, `_020b364c`, `_020b3730`, `_020b37a0`, `_020b38d4`; ov022
`func_ov022_020a8ed8`; ov028 `func_ov028_020ba758`. The `func_02022674` struct-return patch the
port dropped for its global rule is also covered (portable block).

Its `rvalue-address` patches for `SweepCylinderAgainstCylinder_020449b4` and
`TestSegmentAgainstCylinder_02040ca4` no longer apply (those units now have portable blocks) and
need refreshing; `SweepSphereAgainstCylinder_02042678` and `TestBoxAgainstCylinder_0203b704` apply
with an offset.
