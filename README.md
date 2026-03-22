# bindiff

`bindiff` is a small Linux terminal tool that compares two binary files and prints only the differing bytes.

Each output line shows:
- byte address (hex)
- value in file 1
- value in file 2

Example output:

```text
0x00000001: 02 -> FF
0x00000003: 04 -> 05
0x00000004: -- -> 99
```

`--` means that one file ended at that position.

## Build

```bash
make
```

## Usage

```bash
./bindiff <file1> <file2>
```

## Install (user-local)

```bash
install -m 755 bindiff "$HOME/.local/bin/bindiff"
```
