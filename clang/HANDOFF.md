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
  With `--target linux` it compiles for native Linux (`x86_64-linux-gnu`) instead.
- `clang/linux/` holds what the native target needs in place of Visual C++'s headers. Its functions are declarations: nothing implements them yet.
- `clang/link_check.py FOLDER` reads the objects written with `--out FOLDER` and says what each name they need leads to.
- The rest is `main`. Read `README.md` first ("Names and files", "What you need").

Needed: Clang 18 or newer, Python 3.10 or newer, 7-Zip, and the Visual C++ 2012 headers. `tools/get_vs2012.py` says at its top what to download from Microsoft and
unpacks it; set `F4_MSVC_ROOT` to that folder. Running the result needs the owner's own `Fallout4.exe` 1.10.163 with plain code. Ask the owner for it when you get there.

    python3 clang/build.py --sample 300 --report /tmp/s.json          # quick check
    python3 clang/build.py --out /tmp/objs --report /tmp/full.json    # everything
    python3 clang/link_check.py /tmp/objs
    python3 clang/build.py --target linux --report /tmp/linux.json    # native Linux

## What is known (24 December 2026)

Full runs, Clang 21.1.8 on Linux, all 15,037 files and 269,826 functions:

| Target | Functions that compile | Files that compile whole |
|---|---|---|
| Windows, `build.py` as handed over | 258,606 (95.8%) | 12,795 |
| Windows, now | 268,018 (99.3%) | 13,937 |
| Native Linux, now | 266,301 (98.7%) | 13,359 |

"Compiles" is all that says: the whole was not linked or run. One check went further: three functions (`setMulQH<4>`, `ReadUInt32fixlen`, `SwapOrder`), 33,188 calls
with made-up input, linked with `lld-link` and run under Wine for Windows, and run natively on Linux. Both gave the same hash. `build.py` was not run on a Windows machine since these changes, only for the Windows target on
Linux. A sample (`--sample 300`) is kinder than the full run, because it misses folders with their own kind of error; `--only src/bnet` and the like find those.

**Native Linux.** What stood in the way, and what `build.py` does about it, in the adapted copies only:

- The unknown type name that failed every file was glibc's `__extern_always_inline`: `-fms-compatibility` stops Clang from saying it is GNU C.
  `-fgnuc-version` brings that back. `intrin.h` was missing too, and `char16_t` is off below `-fms-compatibility-version=19`.
- `widths()` turns `long` into `int`, `__int64` and `long long` into `long`, and `long double` into `double`, outside strings and comments. So `size_t`, `int64_t` and
  `__int64` are one type, as on Windows. Clang's 64-bit intrinsics take `long long`, so `linux/wide.h` has its own (tested at run time, `-O0` and `-O2`).
- `windows.h`, Direct3D and XAudio2 come from the 2012 SDK, adapted the same way, so these files need `F4_MSVC_ROOT`. `linux/sdk_begin.h` and `sdk_end.h` go around
  each of those headers, so that only they see `_WIN32` and `_MSC_VER`. The functions they declare still have to be replaced.
- Names from inside Visual C++'s own library (`std::_Wrap_alloc`, `_Tree_val`, ...) are not there on Linux. The functions that use them do not compile.
- **Class layout differs.** Linux puts a derived class's first members into the padding at the end of its base; Visual C++ does not. Clang has no switch for it
  (`-fc++-abi=microsoft` is refused for Linux). The source's own `static_assert`s catch many cases, but **a class without one is silently different**, and code that
  uses fixed offsets into it would be wrong. The fix is explicit padding at the end of the base. `std::string`, `std::vector` and so on differ as well.
- `wchar_t` is 2 bytes (`-fshort-wchar`), so the C library's `wcs...` functions must not be used on it.

**Both targets.** `build.py` now acts on Clang's own errors before it leaves a function out: it renames a declaration that clashes with a header or with data (`name__N`,
as `part()` does), and adds a missing `template<>`. An error inside a header is put down to the function that led there. Files with `#line` are read without it first,
because it moves the line numbers. DirectXMath's operators for `XMVECTOR` are taken out, since Clang has its own.

Errors that are left, that need a decision and not only a fix:

- `operator new` or `operator delete` `cannot be declared inside a namespace`. Renaming or moving them compiles, but can change which allocator a `new` or `delete` uses.
  Look at each.
- `_InterlockedIncrement` and `_InterlockedDecrement` declared by hand with another type: a renamed one would not be the intrinsic any more.

`python3 clang/link_check.py` on the Windows objects: 260,096 functions found under their name, 9,354 not.
Nearly all of those were initializers of globals (`??__E...`), which Clang merges into one function, and functions of unnamed namespaces that Clang drops because the
file does not call them. `clang/windows/first.h` and a name for the namespace (`f4_unnamed`) keep both; the counts above are from before that.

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

1. Done: full run of `build.py`. Fix the errors above by how many functions each costs.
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
