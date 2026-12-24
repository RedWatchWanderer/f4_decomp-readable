# Handoff: Clang build and Linux support

You are picking up a side project of this repository, on a Linux machine. Work on the branch `clang`. **Commit and push to `clang` only, never to `main`.**

## Goal

1. Compile all of the source with Clang.
2. Link it into something that runs.
3. Later: a native Linux version.

The output does **not** have to match the original bytes here. Behaviour has to stay the same.

## Rules

- Commit after each step that works, with numbers in the message, and push: `git push -u origin clang`. No force-push. No pull request to the upstream
  repository (`momusdigital/f4_decomp`) unless the owner asks.
- Do not change `src/`, `include/`, `build/units/` or `tools/` in a way that breaks the byte-exact build. `main` stays byte-exact, and this branch has to
  keep merging from it. Prefer to adapt sources on the fly, as `clang/build.py` does. If a source edit is the better fix, put it behind `#ifdef __clang__`.
- Never commit or upload the game's executable, anything taken from it, Microsoft's compilers or headers, or a built executable. Keep them outside
  the repository or under a git-ignored folder. The branch is public.
- Commit with the identity the setup script put in this clone (a GitHub no-reply address). Put no names, e-mail addresses or home-folder paths in files.
- Report what you measured. Say what was not tested.

## What is here

- `clang/build.py` compiles the source with Clang for the Windows target (`x86_64-pc-windows-msvc`), on Windows or Linux, without Wine. It adapts a temporary
  copy of each file; a function that does not compile is left out and the rest of the file is tried again. Its report lists the first error of each.
- `clang/link_check.py FOLDER` reads the objects written with `--out FOLDER` and says what each name they need leads to.
- The rest is `main`. Read `README.md` first ("Names and files", "What you need").

Needed: Clang 18 or newer, Python 3.10 or newer, 7-Zip, and the Visual C++ 2012 headers. `tools/get_vs2012.py` says at its top what to download from Microsoft and
unpacks it; set `F4_MSVC_ROOT` to that folder. Running the result needs the owner's own `Fallout4.exe` 1.10.163 with plain code. Ask the owner for it when you get there.

    python3 clang/build.py --sample 300 --report /tmp/s.json          # quick check
    python3 clang/build.py --out /tmp/objs --report /tmp/full.json    # everything
    python3 clang/link_check.py /tmp/objs

## What is known (24 December 2026)

These are samples, not full runs. **No full run has been done; do that first.**

| Test | Result |
|---|---|
| Clang 23 on Windows, files unchanged | 242 of 400 files |
| The same with `build.py`'s changes, 300 files | 6,042 of 6,171 functions (97.9%) |
| Clang 23 on Windows, 60 files, current tree | 450 of 483 functions |
| Clang 18 on Linux (WSL), 19 facegen files, current tree | 347 of 395 functions |
| GCC 16 (MinGW), files unchanged | 25 of 40 files |
| Native target `x86_64-linux-gnu`, 60 files | 0 of 938 functions |
| Names needed by 96 objects that lead to a known address | 3,816 of 4,232 (90%) |

- **Native Linux at 0** came almost wholly from one kind of error, an unknown type name that fails the whole file. The name was not recorded. Look at the
  first error of any file: `-fms-extensions -fms-compatibility -fdeclspec -fshort-wchar` were on, and the likely places are `f4_common.h` and `intrin.h`.
- **The unknown names** are mostly the C runtime's (`_fltused`, `memcpy`, `strlen`, `__CxxFrameHandler3`, `_purecall`, `type_info`'s vftable, `operator delete`), then
  inline functions Clang wrote out where the original compiler did not.
- **60 of 1,722 functions** in those objects were not there under the name `build/units` gives. Find out why (inlined away, or another decorated name).

Errors that are left, commonest first:

1. `overloaded 'operator+' must have at least one parameter of class or enumeration type`, in the 2012 SDK's `DirectXMath.h`: `XMVECTOR` is a plain vector to Clang, which has
   operators of its own for it. Try `_XM_NO_XMVECTOR_OVERLOADS_`, or the current DirectXMath from Microsoft's GitHub ahead of the old one.
2. `conflicting types for 'TlsGetValue'`, `EnterCriticalSection`, `DeleteCriticalSection`, `VirtualAlloc`, `_InterlockedDecrement`: functions declare Windows or
   compiler functions by hand with other types than the header, or than another function in the same file. `part()` renames a clash between two functions as
   `name__N`; it misses a clash with an included header, and it skips intrinsics on purpose.
3. `declaration of 'etMemContextS' with C language linkage conflicts with declaration in global scope`: `extern "C"` data declared in a namespace and again outside.
4. `template specialization requires 'template<>'`, `operator delete cannot be declared inside a namespace`, `~X` deleted in a base only: a few places each.

## How the source is built up, and why it matters for linking

- Almost every function was matched alone. It sits in a namespace named after it (`ns_<function>`) with its own copy of the types it uses. **Two files name the
  same function or global differently**, so an ordinary link cannot work. `build/units/*.json` holds the truth: for each file, the address behind each
  decorated name it defines (`functions`) or uses (`symbols`). Link by address.
- `name__N` from `part()` stands for `name`; `link_check.py` already undoes that.
- The source has code, **not data**. Global variables, constants, vtables and strings mostly live in the owner's executable. The 96 objects needed 510 different
  addresses that only the executable has.
- `f4_decomp_exe` (https://github.com/Yeet-Masta/f4_decomp_exe) already links the original compiler's objects by address and patches jumps into a copy of the
  executable. It compares every function with the game and keeps the game's code when they differ, so with Clang it would keep nearly everything. Its reading, binding and
  patching parts are worth reusing without that comparison. That also means that errors it catches today will only show when the game runs.

## Suggested order

1. Full run of `build.py`. Commit the counts, not the objects. Fix the errors above by how many functions each costs.
2. Give each function and global one name by address, for example with `llvm-objcopy --redefine-syms`, so that `lld-link` can link the objects. Functions
   that do not compile keep the game's version.
3. Build an executable that jumps into the Clang code, as `f4_decomp_exe` does. Switch functions over in groups, small leaf functions first, and test under Proton.
   Keep a way to switch half of them off: that is how to find the one that breaks.
4. Only then native Linux.

Watch for these when it runs:

- **Exceptions:** the game's code uses `__CxxFrameHandler3`. Clang's Windows target writes compatible tables; check with a function that throws through both.
- **Floating point:** many files use `/fp:fast`. Clang's version is not the same as Microsoft's.
- **Undefined behaviour** that the old compiler left alone. Keep strict aliasing off, consider `-fwrapv` and `-fno-delete-null-pointer-checks`, and try `/Od` or `/O1` for a function that breaks.
- **Hand-written types** give only the fields a function needs. Sizes and offsets can be wrong where the function did not depend on them.
- **Thread-local variables** (`etMemContextS` and others) have to use the game's slot.

For native Linux, more has to be decided, and it is a much larger job:

- `long` is 8 bytes and `wchar_t` 4 on Linux, calls pass arguments in other registers, and vtables and exceptions have another layout. While any data or code comes from
  the game's executable, functions have to keep the Windows conventions. Compiling for the Windows target and loading that from a Linux program avoids most of it.
- Direct3D 11, XAudio2, Win32 and Steam need replacements: DXVK's native build, FAudio, SDL, and Steam's Linux library are the usual ones.
- The game already runs under Proton. A native version is for portability and for being able to change it.

Update this file as things turn out differently.
