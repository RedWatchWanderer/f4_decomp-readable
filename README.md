# Fallout 4 decompilation: the readable copy

This is **RedWatchWanderer's working copy** of the Fallout 4 decompilation, published so that others can see what has been done. It is **not the official
version**: that is [momusdigital/f4_decomp](https://github.com/momusdigital/f4_decomp), and its maintainers have not reviewed what is added here.

**The goal:** source that reads more like the original, while every function still compiles to the same machine code as the game.

**What it is built on.** The work of everyone who matched the game (see [CREDITS.md](CREDITS.md)), and
[pull request 62](https://github.com/momusdigital/f4_decomp/pull/62) by Yeet-Masta: original names for functions and files, and shared types. Their commits are in the
history under their own names.

**What is added here**

- Original names for many local variables and parameters.
- Original names for class members, in place of raw offsets such as `*(int*)(p + 0x40)` (more than 3,000 of them on 1 January, and about 3,500 members that
  had no name), and original arrays in place of numbered members.
- Named enumerators in place of bare numbers.
- Virtual functions called by name, in place of calls through a table or with only a number (reading and writing files is now `stream->Read(...)`),
  and about 15,000 declarations of virtual functions with their original names. About 2,800 wrong or made-up names of virtual functions are corrected.
- Simpler flow without `goto` in about 260 functions. In a blind comparison of 56 of them, the new version read better 53 times.
  Several hundred loops are now one plain `for` loop.
- Original types for about 1,100 local variables.
- Original names for about 1,270 more functions that had a made-up name, and about 3,000 comment lines that were out of date.
- Original names in about 9,600 comments that said the name was unknown, or gave a wrong one.
- The original class name for more than 2,500 stand-in structs that had a made-up name, where the size and the members agree with the original class.
- All original parameters for about 3,400 more functions, with their original types, and the original result type for about 4,900 (most of them return nothing).
  The parameters of about 7,850 functions have their original names.
- Shared classes: about 25,000 member functions of template classes (`BSTArray`, `BSTHashMap`, `BSTObjectArena`, `hkArray`, `BSTEventSource`, the script thunks of
  Scaleform) now come from one definition each, and about 3,800 local copies of plain classes (`BSFixedString`, `NiPoint3`, `NiPointer`, `TESForm`, `Actor` and others) are gone. That is about
  650,000 lines less. About 11,700 more copies, of classes that a file only points at, are gone too or are just declared (another 70,000 lines less).
  The classes and templates of the combat code are among them: 6,833 of its functions are now one line each (about 236,000 lines less).
- Five files that read like normal source, without any private copy of a class: `DamageEffect.cpp`, for example, went from 483 to 77 lines. They show where the rest should go.
- The procedures of AI packages (`BGSProcedureWait` and the others): 1,085 functions now come from one shared definition.
- Twelve important classes complete, with all their original members and functions, among them `TESObjectREFR`, `BGSInventoryList`, `ExtraDataList` and `BSNavmesh`.
- Microsoft's own C++ headers in 54 files, in place of copied or imitated text.
- Text and number constants written out, in place of compiler labels.
- Exception handling written the way the game has it, for 111 more functions: real classes, containers, lambdas and `std::function` in place of imitations.
  One function is left that still differs.
- Original small functions called again, in place of their written-out code: `MemoryManager::Instance()` in more than 15,000 places (over 250,000 lines less), and about 850
  other calls such as `NiPoint3::Dot`. Nearly 1,200 more small helpers are calls again.
- Original names for about 2,300 constants (`PTYPE_SLEEP`, where a guessed name had said "wander"), and for 269 members and constants of Havok, taken from
  the class tables that the game itself contains.
- `operator new`, `operator delete` and the game's own two allocation functions called as in the original, in place of calls to the memory manager: about 16,700 places.
  In 184 more it is simply `new T` or `delete p` again.
- Plainer lines: more than 35,000 places without needless casts, `x = x + 1`, `== false` or a `return;` at the end.
- About 12,800 fewer numbered variables (`value6`): those that nothing needed are gone, and others have a plain name. The plain names are ours, not the original ones.
- The game's global variables under their original names (`pPlayer`, not `pPlayer_2`), and over 1,100 pointers to them with the original class.

**Where the names come from.** The debug symbols of the game's 1.10.155 build, and for most of the local variables those of a beta build. The symbol files are not
here. Most names were placed by programs that line the builds up. Matching machine code does not prove a name, so **some names can be wrong**.
A search by program had found about 4,000 places that contradict the original records, among them 579 wrong constant names and stand-in classes with a wrong name.
About 2,300 of them are corrected now; about 1,750 are left.

**How it was checked.** All 269,826 functions matched in a full comparison of this exact source. For 440 names of constants, members and virtual functions, 60 of them
made wrong on purpose, AI reviewers judged without knowing which: they found 55 of the 60 and called none of the other 380 wrong. For 300 names of local variables
(45 of them exchanged on purpose) they found 43 of the 45 and called 2 of the other 255 wrong. For 94 of the newest member names (26 exchanged on purpose, 14 of them for a neighboring member)
they found all 26 and called none of ours wrong. For 120 member names placed with the help of IDA (30 exchanged on purpose) they found 27 of the 30 and called none of the
other 90 wrong. For 120 renamed constants (36 exchanged on purpose) they found all 36, and one real mistake of ours, which is corrected. Much of this work was done with AI tools (Claude, with reviews by other models).

**What is still rough.** Most files still have their own copies of many types they use (more than 300,000 copies in all), and many functions still use raw offsets.
Some files also have their own copy of a small helper function that is not in the list in `build/units/`, and the comparison does not look at such copies. Of the 17,580
copies we could check, 3,441 differed from the game's function, most of them in small ways and 37 in what they do. About 1,550 are corrected or gone now; about 1,890 are left.
In two functions of the Umbra library, some branches never run on PC and leave no code; what stands inside them is an assumption, and the comments there say so.

The rest of this page comes from the main project.

---

## The project

The decompilation of Fallout 4 for PC (version 1.10.163): C++ source code rebuilt function by function from the game's executable. Built with the
compilers the game was built with, every function listed in `build/units/` compiles to the same machine code as the original.

The project was run on [f4decomp.com](https://f4decomp.com), after the same work on Fallout: New Vegas (`fnv_decomp`) and Fallout 3 (`f3_decomp`).

- **What it is for.** Research, modding and game preservation.
- **Not a way around buying the game.** It is not meant to replace owning the game and must not be used to play or share it without a copy of your own.
- **Source code only.** It contains no game files, no assets, no executables and nothing you can play.
- **You need the game.** To compare anything here you need your own copy of Fallout 4 for PC, version 1.10.163 (see [What you need](#what-you-need)).
- **Public domain (CC0).** The contributors' own work here is dedicated to the public domain under CC0 1.0. That covers only what the contributors
  wrote, never the game itself; see [Legal](#legal).

## Status

- Functions matched: 273,058 of 273,101.
- Bytes matched: 39,782,651 of 39,784,765.
- Listed in this repository: 269,826 functions in 15,451 files. The others in the count are small pieces the compiler makes from their parent
  function (cleanup code and thunks) and have no source of their own.

The 43 functions still missing are pieces nobody has been able to write as normal source, mostly linker stubs and code from Microsoft's runtime library.

"Matched" means the code bytes are the game's and every call and data reference leads to the same address. The comparison also checks the
exception-handling data and counts it apart: 1 function (`tools/exception_data.json`) has the game's code but describes its cleanup slightly differently.

**It runs.** [f4_decomp_exe](https://github.com/momusdigital/f4_decomp_exe) links all of this source into one image, checks each function again, and builds an
executable from your own copy of the game that runs these functions in place of the game's code. The game's data stays your own copy's.

**It does not read like the original source yet.** Files, globals and most functions carry their original names where the 1.10.155 PDB (moved to
1.10.163 addresses) has them. Some functions still have a made-up name, often inside a namespace with the original one. Most were matched on their own:
each sits in a namespace named after it (`ns_<function>`) with its own copy of the types it uses, and those copies can disagree. Turning them into
shared headers, with real member and parameter names, is the largest piece of work left, and a good place to help.

## What you need

1. **The game.** A legally owned copy of Fallout 4 for PC.
2. **The 1.10.163 executable from that copy, with plain code.** The comparison checks it against a few fingerprints first and runs on nothing else.
   This repository does not supply the executable, any part of it, or any way to produce it. Never share yours.
3. **Python 3.10 or newer** and **7-Zip**.
4. **Microsoft's compilers**, from Microsoft's own packages. None of them is included here. Each script unpacks one without installing anything and
   says at its top which file to download:

   | Compiler | Used for | Script | Variable |
   |---|---|---|---|
   | Visual C++ 2012 Update 5 | the game | `tools/get_vs2012.py` | `F4_MSVC_ROOT` |
   | Visual C++ 2010 | libpng, PCRE, expat | `tools/get_vs2010.py` | `F4_MSVC2010_ROOT` |
   | Visual C++ 2008 SP1 | NVIDIA's nvapi | `tools/get_vs2008.py` | `F4_MSVC2008_ROOT` |
   | Visual C++ 2005 SP1 | DirectX audio objects | `tools/get_vs2005.py` | `F4_MSVC2005_ROOT` |

   On Linux and macOS the compilers run under Wine; `F4_MSVC_PREFIX` names the Wine prefix to use.

## Build and compare

    python3 tools/build_and_match.py --image /path/to/your/Fallout4.exe

Every file is compiled and every function compared. `--only TEXT` takes the files whose path contains the text, `--every K` every Kth file,
`--jobs N` sets how many compile at once, and `--out results.json` writes the results (names, addresses and counts, never bytes of your executable).
This gives you object files to compare. To build an executable, use [f4_decomp_exe](https://github.com/momusdigital/f4_decomp_exe).

## Contributing

Open a pull request. An automatic check compiles every unit your change can affect twice, once from `main` and once with the change, and compares
each function: its code, where its references lead, and its exception data. It needs no part of the game, and it passes when every function
stays the same.

- **Good changes:** better names, types and comments, shared headers in place of a file's own copy of a type, and functions moved to the file they
  came from. When a name changes, change it in the unit's entry in `build/units/` too: the entry holds the compiler's decorated names.
- **What a change may touch:** `src/`, `include/`, `build/units/*.json` and Markdown files. Every function keeps its address and size and stays listed
  once. Anything else needs a maintainer.
- **Never include** any part of the game: no executable, no bytes or listings from it, no assets.

To run the same check yourself, on two clean checkouts of the repository (`base` at `main`, `head` with your change) and a third clone to build in:

    python3 tools/compare_builds.py plan base head --out plan.json
    python3 tools/compare_builds.py shard clone --plan plan.json --shard 0 --out result.json
    python3 tools/compare_builds.py report --plan plan.json result.json

The clone must have both commits. A large plan has more than one shard: run each, and give all the results to `report`.

## Layout

| Path | What it holds |
|---|---|
| `src/game/`, `src/shared/`, `src/bs*/`, `src/gamebryo/`, `src/facegen/` | The game and its engine, under the original source paths. |
| `src/Havok/`, `src/Scaleform/`, `src/Umbra/`, `src/bnet/`, `src/nvapi/`, `src/jsoncpp/`, `src/crt/`, `src/directx/`, `src/CryptLibrary/` | Libraries linked into the game. |
| `src/lib/` | libpng, PCRE and expat, and code whose object file is known but not its source path. |
| `include/` | Shared headers. |
| `third_party/` | zlib 1.2.7, unmodified, under its own licence. |
| `build/units/` | The build recipe: for each file its compiler, options, functions (address, name, size) and the address of every name it refers to. |
| `build/image_check.json` | SHA-256 fingerprints of a few functions. |
| `tools/` | The compiler wrapper, the scripts that fetch the compilers, the comparison with the game and the check on pull requests. |
| `.github/` | The automatic check on pull requests. |

### Names and files

- A function is in the file of the object it was linked from, as the PDB lists it. `TES.cpp` holds the functions built with that file's usual options;
  `TES.f4.cpp`, `TES.o2_2.cpp` and so on hold those matched with other options or headers. `TES/TES_SetWorldSpace.cpp` is one function that
  compiles as ordinary source.
- `Class_Method` stands for `Class::Method`; `_ctor`, `_dtor` and `_operator_...` for the special members; `init_X` and `atexit_X` for the code that
  builds and destroys a global. Overloads, template instances and per-file copies are told apart by parameters, by file, or by a number.
- `vftable_X`, `typeinfo_X`, `str_...`, `flt_...`, `dbl_...`, `vec_...` and `imp_X` are compiler-made data. `X_part`, `X_helper`, `X_caller` and
  `X_data` are descriptions, not original names: the PDB has none for them.
- `include/shared/` holds types that many functions had identical copies of, one per file. A function that keeps a type of the same name in its own
  namespace needs a different version of it. Names there that the PDB does not have are descriptions.
- The address of a function is in the `// @f4` comment above it and in `build/units/`.

A comment `// src:` says where a name came from.

## Credits

This was a community effort, coordinated on [f4decomp.com](https://f4decomp.com). Contributors who chose to be named are listed in `CREDITS.md`.

## Legal

Fallout, Fallout 4, Bethesda, Bethesda Softworks, Bethesda Game Studios and ZeniMax are trademarks or registered trademarks of ZeniMax Media Inc.,
a Microsoft company, in the U.S. and/or other countries. The libraries linked into the game belong to their owners, among them Havok (Microsoft),
Scaleform GFx (Autodesk) and nvapi (NVIDIA). libpng, PCRE, expat and zlib are under their own licences, not CC0, and their notices stay with their
code. All other trademarks belong to their respective holders. This project is not affiliated with or endorsed by any of them.

### Licence: CC0 1.0

The contributors dedicate their own work in this repository to the public domain under CC0 1.0 Universal: the reconstructed source as they wrote it,
the names, comments and documentation, the build recipe and the tools. The full text is in `LICENSE`. By opening a pull request you dedicate your
contribution under the same terms.

CC0 covers only what the contributors could give. It grants no rights in Fallout 4, its code, its data or its assets, in the libraries linked into
it, or in any trademark: those stay with their owners.

### Takedown requests

If you hold rights in this material and want something changed or removed, write to contact@f4decomp.com. We will respond promptly and comply. We
will not contest a takedown request from a rights holder.
