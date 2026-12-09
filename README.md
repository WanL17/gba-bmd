# Game Boy Advance - SDK && Bare Metal Development

This is a CLI in which you can create a GBA Rom, or retrieve informations from one.

## 1. SDK

A sdk was needed to parse and retrieve informations from the file. For the moment it only retrieve some informations of the header of the rom and can display them.

### 1.1 Header dump

This command is used to check the informations about a rom header anfd check if these informations are valid. \
Here is the result used on a Pokemon Emerald ROM :

```sh
$ ./sdk header dump pkm_emerald.gba

roms/pkm_emerald.gba:
├── entry:
│   ├── valid: valid
│   ├── raw: 0xea00007f
│   └── opcode: 0x204
├── nintendo logo: 
│   ├── status: valid
│   └── debugging: disabled
├── game title: POKEMON EMER
├── game code:
│   ├── code: BPEE
│   ├── date: 2003 (new)
│   └── language: USA/English
├── maker code: 
│   ├── id: 01
│   └── developer: Nintendo
├── fixed value: valid (96h)
├── unit code: 00
├── device type: 00h
├── reserved: valid
├── software version: 00h
└── checksum:
    ├── valid: valid
    ├── rom: 72
    └── our: 72
```

### 1.2 Header generation

This command is used to generate a rom header from a binary file containing a body and an output file name.

### 1.3 Build rom

This command create a gba rom from a given name in the input. An assembly file name bootstrap.S is currently needed at the root of the project for this command to work.

### 1.4 Emulator

This command is used to launch a the emulator from a rom, the launcher can be launch instantly and in fullscreen. \
For this command to work you will have to bring your own copy of the ayyboy-advance emulator and bring it at the root of the project : https://github.com/YannMagnin/ayyboy-advance

## Documentation

https://problemkaputt.de/gbatek.htm
https://problemkaputt.de/gbatek-gba-memory-map.htm