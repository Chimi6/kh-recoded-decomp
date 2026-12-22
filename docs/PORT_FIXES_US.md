# US mistakes found by the native port

khReVita compiles the US (`BK9E`) C with GCC for x86 and ARM Linux and with VitaSDK. Its port patches
and its checking builds (sanitizers, uninitialised-local patterns, call tracing) showed where the C only
gives the ROM's behaviour under CodeWarrior. Branch `us-port-fixes` (from `us-abi2`) corrects those in the
decomp itself. The ROM's bytes do not change.

## What was corrected

**Dropped results and arguments.** These follow `docs/ABI_SCAN_US.md`, whose scan does not follow
indirect calls.
- Results left in r0 for a caller that reaches the function through a table: the ROM archive's open
  procedures (`func_0200cc40`, `func_0200cd70`), the stream reader `func_0202178c`, the shape tests
  `TestCapsuleAgainstCylinder_02040548`, `TestCylinderAgainstSegment_0203b5d4` and `func_02041064`, the
  script commands `ScriptCmd_BindActorTarget_0208ddc8` and `ScriptCmd_ResetAndDispatch_020bdcc8/020be53c`,
  `DispatchCommandHandler_020ad508`, `func_ov025_020b6310`, `_fp_init_02029570` and the 12 scene task
  creators of overlays 22 and 28-38.
- Arguments: `func_ov059_020cbe80` (the actor, r1), `func_ov040_020bda6c` (the entry, r0) and
  `ResizeExpandedHeapBlockWithHeapRef_0202a280` (the size, r2).

**Signatures.** `FloorDiv_02021b08` returns an 8-byte `div_t` in `func_02022674`'s portable block; the
Newton solver and its two callbacks agree on `(float, float, s32)` and return floats, written as float
arithmetic; `CreateTagRecord_020b7fc0`'s last argument is a u64 (`func_ov027_020b7828`) and
`SeedSharedRandomState_0202a984` takes three words (`CloseResultsSession_020bae34`);
`func_ov001_020645dc/020645e8` set and clear a session bit (they were written as a memory fill);
`ScriptOp_StartFieldMotion/StartFieldTimer/StartFieldTimerAt` use the parameter names of the trigger
functions they call.

**Evaluation order and layout.** `CreateStageManagerTask_02099ad0` and `DrawRotatedImageQuad_020cdbc0`
name the value they relied on being evaluated first. `MoveFieldObjectWithCollision_020a34fc` keeps the
swept box in one structure with its shape, where the collision query reads it. 14 units index a table
declared with one element in the middle of a structure; it now has the number of entries that fit before
the next known field, which is an upper bound and not a proven count. The sound command ring has 9 slots
and `MapLayout.groupCells` 12 groups.

**Wrong overlay in a name.** 114 references in the C named a function or variable of an overlay the
relocation excludes, 13 used another overlay's readable name, and the menus of overlays 73-103 named
overlays 34, 36, 40, 43 and 45 for overlay 39's scroll lists. All follow the relocations now, and every
name the EU wrappers map agrees with the EU name at that place. In data: `data_ov001_0209ef24` (overlay
25), `data_ov039_020be8d0` and `data_ov039_020be930` (the overlay in each entry's ID),
`OpenFieldSubScreenLayer_02071d6c` (overlay 45), `data_ov021_020b500c`, whose entry for overlay 66 named
overlay 61's data instead of `CreateOv066SceneObject_020d8548`, and `data_ov051_020c73d0`, whose first entry
is overlay 54's (its number is in `data_ov051_020c7400`), not overlay 53's.

**Numbers recorded as pointers.** 21 words were relocations by coincidence: two entries of the sine table,
two of ov002's record icon table and 17 of ov034's tables. They are numbers again, their relocations are
gone, and so are the labels that existed only for them (they cut two buffers of ov015 into ten pieces).
`data_ov034_020bf970` is one `StageEntry[135]`, `data_ov034_020be960` and `data_ov034_020be9d8` have the types
their readers use, and the sine, background size, volume and icon tables are halfwords, bytes and
structures instead of pointer or word arrays.

**Pointers recorded as numbers.** ov041's 53 battle states are functions. `relocs.txt` gains those (54 entries) and the
379 relocations missing from ov041's code, and six calls marked `module:none` go to overlay 41.

**Missing data.** ov001's actor controller state table (0x020a02f8), so `.data` is complete.

**Names.** `MTX_Transpose43To33_01ff913c` (was `MTX_Copy43To33`), `CreateOv030/031/032FieldSceneTask`,
`CreateResultsScreenTask` and `CreateAreaSceneTask` (were `MobiClip_SrcOpen`), `DestroyHeapRecord_0202a168` and
`ResizeExpandedHeapBlockWithHeapRef_0202a280` (were `NNS_SndPlayerPause`), `ResizeExpandedHeapBlock_02013164`
(was `FreeExpandedHeapBlock`), `DestroyTaskObject_0202a638` and `RerollBoardSlotsWrapper_020b72dc` (were
`PXI_Init`). They came from Days functions with identical code. Other short functions still have such names.

**Standard C.** CodeWarrior's cast pointers as lvalues, `extern` declarations before a `static inline`
definition and addresses of returned structures are written in standard C, or sit in a portable block where
that changes the code (`ResultAddress`).

**Missing functions.** `InitResultsScene_020ba3e0`, `OS_InitLock_02002088`, `qsort_02021c94`,
`MeasureMovieSubtitleWidth_02064c10/020a8ce0` and `FormatResultPanelText_02075034`, from the EU C. Four of them
had a symbol 4 or 8 bytes short, with their unreachable last instructions listed as another function.
The first two only match when the file defines its own zeroed variables, so `compile_match.py`,
`match_tool.py` and `link_c.py` now bind such a variable to the module's address and leave its storage to the
module's `.bss` unit. `WH_StateInStartScan_02073e1c`, `GetCharIndex1D_02016cac` and
`NNS_G2dCharCanvasInitForOBJ1D_02017a58` match too, but contain one inline `clz`; they are in
`asm_matches.json` and do not count as C.

## Verification

- `khrecoded.py progress`, `check --profile ci` and `link`: every match rebuilt from source, and the linked ROM
  is byte-exact (SHA-256 929f36f1...3fd3).
- Every EU wrapper whose shared body or own text changed (138) was compiled with its EU compiler here and on
  `us-abi2`: the same code, data, relocations and names. The EU ROM is not set up in this checkout.
- Every line that `eu/docs` cites in a changed file is where it was, and cited paths follow the renamed files.
- Every changed C file also passes clang's syntax check.

## Not corrected

- `WritePackedBits_0202d560`, `GetRouteWaypointPlacement_0209661c`, `HitTestRoutePoints_02096234` and
  `FillRandomEmptySlots_020b6188` shift by 32 or more (or by -1), which gives 0 on ARM and is undefined in C.
  A test changes the code; a comment says it.
- `InitRandomFromEntropy_02029ad8` folds its two seeds before anything sets them. Setting them adds
  instructions the ROM does not have; a comment says it.
- `MoveActorAndSnapToGround_02037870` leaves the byte at +0x3e of its first query unset, as the ROM does. Its
  second query sets it to 0.
- `NNSi_G3dAnmBlendJnt_01ffda04` blends scales nothing set when an animation has no data for a node, as the SDK
  does; the result's flags say not to use them.
- Tables with one element and no gap after them (the `commandTypes` of ov059's actor): the count is unknown.
- The sine table stays in eight files: C in both regions names its parts by address.
- `OpenSlotHelpPrompt` (ov077 0x020c5c1c) only matches when its file defines the initialised help record it changes,
  which the tools do not allow, and `CARDi_ReadRomWithCPU` (0x02009c4c) does not match from the EU C.
- `TryTriggerActorEvent_0209256c` (it draws the enemy), `ScriptOp_StartFieldMotion` (it makes a range trigger),
  `ScriptOp_StartFieldTimer` (it binds a script to one) and `LayoutEntry` (a floor challenge) keep names the EU
  tree shares.

