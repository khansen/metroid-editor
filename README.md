# MetEdit

Metroid (NES) editor for Windows.

## Build

Use Borland C++ Builder 3.

## Run

### Wine

```
wine rel/metedit.exe
```

## Portable tests

Run `make test` with Python 3 and a C++17 compiler. The suite checks the
C++Builder project, forms and handlers, then compiles selected functions from
`met.cpp` against synthetic room, structure and palette data. It exercises
ROM pointer decoding, nametable rendering, clipping and attribute updates.
`make sanitize` adds AddressSanitizer and UndefinedBehaviorSanitizer.
The Windows interface still requires C++Builder. No game ROM is needed.
