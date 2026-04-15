# lib0xc
`lib0xc` is a set of C language utilities and extensions meant to facilitate
safe programming practices for common workflows in the language. Additionally,
it provides a systems programming toolbox for common, basic systems needs.

`lib0xc` aims to enable C projects to turn on as many safety warnings in the
compiler as possible in conjunction with `-Werror`. GNU C extensions in `clang`
and `gcc` can catch many unsafe patterns in C, but often they go unused or
disabled because mitigating them is awkward due to portability or language-level
limitations.

## REQUIREMENTS
`lib0xc` assumes a reasonably modern `libc` and support for C11. Many features
rely on GNU C extensions as well. These sites are generally guarded with the
appropriate checks, but generally speaking, only `clang` and `gcc` have been
validated. Building `lib0xc` requires at least GNUMake 3.81.

## BUILDING
To build the POSIX version of `lib0xc` appropriate for the host:

```bash
make posix
```

This will make a host subpackage in the `lib0xc` FunOS package.

## TESTING
The test suite is intended for use on POSIX platforms and can be run with:

```bash
make test
```

## HIERARCHY
Generally speaking, each subdirectory represents a target. The exception is
`src`, which is the set of generic source files used by every target. The
content of `src/mk` defines the list of generic sources and headers to be
included in any actual target.

Each target directory has a `mk` directory which contains its build files and a
`0xc` directory which contains its headers (if it deploys any target-specific
headers).
