# Native leaf function contracts

Generated from exact public185 capture bodies by `_BZ_REA/tools/leaf_contracts.py`.
No runtime execution. This page is excluded from the authored topic-citation coverage proxy.

**433 functions / 4,964 bytes** match the strict rules below.

Only complete, non-overlapping inventory spans in `.text` are admitted. An unrecognized instruction,
a partial decode, or a missing final return rejects the whole body. Functions already described in
authored pages or SDK comments are excluded to keep one explanation per function.

`REG_in` means the incoming machine register, not a recovered C++ parameter. In ordered sequences,
bare register names refer to their value at that step: a preceding assignment or aliased write can
change a later read. `ReadN`/`WriteN` use little-endian N-bit memory at the indicated address, reduced
modulo 2^32. Invalid addresses can fault; there is no implicit null check. Partial-register assignments
preserve all other bits of the containing 32-bit register. All effects assume normal completion.
Each RET pops the 32-bit return address; the cleanup column states additional bytes popped by RET n.
Memory-reading/writing instructions do not validate lifetime, thread safety or the meaning of a field.

Accepted bodies: RET alone; or at most 16 MOV/MOVZX/MOVSX/LEA or register self-XOR
operations followed by RET, within 96 bytes. The legacy single-operation rows keep their
incoming-register notation. Ordered sequences do not substitute across memory writes. ESP/SP writes,
segment overrides and address-size overrides are rejected. A write may alias a return address or input
argument; the effects describe normal execution in order, not an ABI or memory-safety guarantee.
Flags are unchanged except for the explicitly recorded XOR rule. No calls, branches, floating-point
operations, indirect dispatch or inferred type names are admitted. This is a bounded machine contract,
not a recovered source signature or proof that the surrounding object model is understood.

Carrier SHA-256: `b3f07e6ca3d6a53f2dcdb2b2b2d9875d75cc3c30e25a36e921e78d23d06ee2c7`. [Carrier convention](BINARY-CARRIERS.md).

| RVA | Inventory name | Bytes | Normal-completion effect | RET cleanup | Flags |
|---|---|---|---|---|---|
| `0xabb0` | `guard_check_icall` | 1 | No body operation; non-stack general registers and flags unchanged. No return value is established. | 0 | unchanged |
| `0xabdd` | `FUN_00deabdd` | 7 | EAX_out = Read32(ECX_in+0x478); other EAX bits are preserved for AL/AX. | 0 | unchanged |
| `0xac2f` | `FUN_00deac2f` | 6 | EAX_out = 0x1263d58; other EAX bits are preserved for AL/AX. | 0 | unchanged |
| `0xae43` | `FUN_00deae43` | 13 | In order: EAX := 0; then Write32(ECX) := EAX; then Write32(ECX+0x4) := EAX; then Write32(ECX+0x8) := EAX; then EAX := ECX. | 0 | CF=OF=SF=0, ZF=PF=1, AF undefined (last self-XOR); other flags unchanged |
| `0xb2f6` | `FUN_00deb2f6` | 7 | Write32(ECX_in) = 0x1185d3c; non-stack general registers unchanged. | 0 | unchanged |
| `0xb369` | `FUN_00deb369` | 20 | In order: EAX := 0; then Write32(ECX+0x4) := EAX; then Write32(ECX+0x8) := EAX; then Write32(ECX+0xc) := EAX; then EAX := ECX; then Write32(ECX) := 0x1185d44. | 0 | CF=OF=SF=0, ZF=PF=1, AF undefined (last self-XOR); other flags unchanged |
| `0xba24` | `BeginKDF` | 3 | AL_out = 0; other EAX bits are preserved for AL/AX. | 0 | XOR semantics: CF/OF cleared, SF/ZF/PF updated, AF undefined |
| `0xca70` | `FUN_00deca70` | 3 | AL_out = 0x1; other EAX bits are preserved for AL/AX. | 0 | unchanged |
| `0xd97a` | `FUN_00ded97a` | 6 | EAX_out = 0xb6d8ba0; other EAX bits are preserved for AL/AX. | 0 | unchanged |
| `0xf2b9` | `BeginKey` | 5 | AL_out = 0; other EAX bits are preserved for AL/AX. | 4 | XOR semantics: CF/OF cleared, SF/ZF/PF updated, AF undefined |
| `0xfa00` | `OnFailedConnectionAttempt` | 3 | No body operation; non-stack general registers and flags unchanged. No return value is established. | 8 | unchanged |
| `0xfa03` | `FUN_00defa03` | 3 | EAX_out = 0; other EAX bits are preserved for AL/AX. | 0 | XOR semantics: CF/OF cleared, SF/ZF/PF updated, AF undefined |
| `0x1040f` | `uint24_t` | 3 | EAX_out = ECX_in; other EAX bits are preserved for AL/AX. | 0 | unchanged |
| `0x10420` | `operator_unsigned_int` | 3 | EAX_out = Read32(ECX_in); other EAX bits are preserved for AL/AX. | 0 | unchanged |
| `0x105ec` | `BitStream` | 5 | EAX_out = ECX_in; other EAX bits are preserved for AL/AX. | 4 | unchanged |
| `0x10608` | `RNS2EventHandler` | 9 | In order: Write32(ECX) := 0x118cc84; then EAX := ECX. | 0 | unchanged |
| `0x10611` | `~RNS2EventHandler` | 7 | Write32(ECX_in) = 0x118cc84; non-stack general registers unchanged. | 0 | unchanged |
| `0x10618` | `RNS2EventHandler` | 11 | In order: Write32(ECX) := 0x118cc84; then EAX := ECX. | 4 | unchanged |
| `0x106a6` | `SocketLayerOverride` | 9 | In order: Write32(ECX) := 0x118cc74; then EAX := ECX. | 0 | unchanged |
| `0x106af` | `~SocketLayerOverride` | 7 | Write32(ECX_in) = 0x118cc74; non-stack general registers unchanged. | 0 | unchanged |
| `0x106b6` | `SocketLayerOverride` | 11 | In order: Write32(ECX) := 0x118cc74; then EAX := ECX. | 4 | unchanged |
| `0x10744` | `~RakPeerInterface` | 7 | Write32(ECX_in) = 0x118cb10; non-stack general registers unchanged. | 0 | unchanged |
| `0x1074b` | `RakPeerInterface` | 9 | In order: Write32(ECX) := 0x118cb10; then EAX := ECX. | 0 | unchanged |
| `0x10754` | `RakPeerInterface` | 11 | In order: Write32(ECX) := 0x118cb10; then EAX := ECX. | 4 | unchanged |
| `0x10882` | `FUN_00df0882` | 4 | EAX_out = (ECX_in+0x4) modulo 2^32; no memory dereference; other EAX bits preserved for AX. | 0 | unchanged |
| `0x156cf` | `operator_char_const*` | 6 | In order: EAX := Read32(ECX); then EAX := Read32(EAX+0x10). | 0 | unchanged |
| `0x17009` | `FUN_00df7009` | 20 | In order: EAX := 0; then Write32(ECX+0x4) := EAX; then Write32(ECX+0x8) := EAX; then Write32(ECX+0xc) := EAX; then EAX := ECX; then Write32(ECX) := 0x1194a3c. | 0 | CF=OF=SF=0, ZF=PF=1, AF undefined (last self-XOR); other flags unchanged |
| `0x170b3` | `FUN_00df70b3` | 20 | In order: EAX := 0; then Write32(ECX+0x4) := EAX; then Write32(ECX+0x8) := EAX; then Write32(ECX+0xc) := EAX; then EAX := ECX; then Write32(ECX) := 0x1195268. | 0 | CF=OF=SF=0, ZF=PF=1, AF undefined (last self-XOR); other flags unchanged |
| `0x1a54a` | `FUN_00dfa54a` | 6 | In order: EAX := Read32(ECX); then Write32(ECX+0x4) := EAX. | 0 | unchanged |
| `0x1cc5b` | `FUN_00dfcc5b` | 34 | In order: EAX := 0; then Write32(ECX) := EAX; then Write32(ECX+0x4) := EAX; then Write32(ECX+0x8) := EAX; then Write32(ECX+0xc) := EAX; then Write32(ECX+0x10) := EAX; then Write32(ECX+0x14) := EAX; then Write32(ECX+0x18) := EAX; then Write32(ECX+0x1c) := EAX; then Write32(ECX+0x20) := EAX; then Write8(ECX+0x24) := AL; then EAX := ECX. | 0 | CF=OF=SF=0, ZF=PF=1, AF undefined (last self-XOR); other flags unchanged |
| `0x1d8f8` | `FUN_00dfd8f8` | 4 | EAX_out = Read32(ECX_in+0x48); other EAX bits are preserved for AL/AX. | 0 | unchanged |
| `0x1d8fc` | `FUN_00dfd8fc` | 7 | EAX_out = Read32(ECX_in+0x150); other EAX bits are preserved for AL/AX. | 0 | unchanged |
| `0x22816` | `FUN_00e02816` | 18 | In order: EAX := 0x1185d3c; then Write32(ECX+0x54) := EAX; then Write32(ECX+0x40) := EAX; then Write32(ECX+0x2c) := EAX; then Write32(ECX+0x18) := EAX. | 0 | unchanged |
| `0x22932` | `FUN_00e02932` | 20 | In order: EAX := 0; then Write32(ECX+0x4) := EAX; then Write32(ECX+0x8) := EAX; then Write32(ECX+0xc) := EAX; then EAX := ECX; then Write32(ECX) := 0x11aa38c. | 0 | CF=OF=SF=0, ZF=PF=1, AF undefined (last self-XOR); other flags unchanged |
| `0x280e0` | `GetReadOffset` | 4 | EAX_out = Read32(ECX_in+0x8); other EAX bits are preserved for AL/AX. | 0 | unchanged |
| `0x280f7` | `GetData` | 4 | EAX_out = Read32(ECX_in+0xc); other EAX bits are preserved for AL/AX. | 0 | unchanged |
| `0x28228` | `OnClosedConnection` | 3 | No body operation; non-stack general registers and flags unchanged. No return value is established. | 24 | unchanged |
| `0x2822b` | `OnAck` | 3 | No body operation; non-stack general registers and flags unchanged. No return value is established. | 28 | unchanged |
| `0x2822e` | `OnReliabilityLayerNotification` | 3 | No body operation; non-stack general registers and flags unchanged. No return value is established. | 32 | unchanged |
| `0x28231` | `OnInternalPacket` | 3 | No body operation; non-stack general registers and flags unchanged. No return value is established. | 36 | unchanged |
| `0x28234` | `GetDigestByteCount` | 4 | EAX_out = Read32(ECX_in+0x4); other EAX bits are preserved for AL/AX. | 0 | unchanged |
| `0x283a8` | `NatPunchthroughDebugInterface` | 9 | In order: Write32(ECX) := 0x11b546c; then EAX := ECX. | 0 | unchanged |
| `0x283b1` | `~NatPunchthroughDebugInterface` | 7 | Write32(ECX_in) = 0x11b546c; non-stack general registers unchanged. | 0 | unchanged |
| `0x283b8` | `NatPunchthroughDebugInterface` | 11 | In order: Write32(ECX) := 0x11b546c; then EAX := ECX. | 4 | unchanged |
| `0x28446` | `NatPunchthroughDebugInterface_Printf` | 9 | In order: Write32(ECX) := 0x11b5460; then EAX := ECX. | 0 | unchanged |
| `0x2844f` | `NatPunchthroughDebugInterface_Printf` | 11 | In order: Write32(ECX) := 0x11b5460; then EAX := ECX. | 4 | unchanged |
| `0x287ec` | `NatPunchthroughServerDebugInterface` | 9 | In order: Write32(ECX) := 0x11b5400; then EAX := ECX. | 0 | unchanged |
| `0x287f5` | `~NatPunchthroughServerDebugInterface` | 7 | Write32(ECX_in) = 0x11b5400; non-stack general registers unchanged. | 0 | unchanged |
| `0x287fc` | `NatPunchthroughServerDebugInterface` | 11 | In order: Write32(ECX) := 0x11b5400; then EAX := ECX. | 4 | unchanged |
| `0x2888a` | `NatPunchthroughServerDebugInterface_Printf` | 9 | In order: Write32(ECX) := 0x11b53f4; then EAX := ECX. | 0 | unchanged |
| `0x28893` | `NatPunchthroughServerDebugInterface_Printf` | 11 | In order: Write32(ECX) := 0x11b53f4; then EAX := ECX. | 4 | unchanged |
| `0x29446` | `~ICryptHash` | 7 | Write32(ECX_in) = 0x11b5250; non-stack general registers unchanged. | 0 | unchanged |
| `0x29471` | `ICryptHash` | 9 | In order: Write32(ECX) := 0x11b5250; then EAX := ECX. | 0 | unchanged |
| `0x29515` | `Skein` | 9 | In order: Write32(ECX) := 0x11b51c8; then EAX := ECX. | 0 | unchanged |
| `0x296dd` | `HMAC_MD5` | 9 | In order: Write32(ECX) := 0x11b51a0; then EAX := ECX. | 0 | unchanged |
| `0x29884` | `AuthenticatedEncryption` | 27 | In order: EAX := 0x11b51a0; then Write32(ECX+0x8) := 0x11b51c8; then Write32(ECX+0xb8) := EAX; then Write32(ECX+0x140) := EAX; then EAX := ECX. | 0 | unchanged |
| `0x2b9d8` | `Queue<RakNet::RemoteClient**>` | 16 | In order: EAX := 0; then Write32(ECX+0xc) := EAX; then Write32(ECX) := EAX; then Write32(ECX+0x4) := EAX; then Write32(ECX+0x8) := EAX; then EAX := ECX. | 0 | CF=OF=SF=0, ZF=PF=1, AF undefined (last self-XOR); other flags unchanged |
| `0x2c371` | `List<RakNet::NatPunchthroughServer::User*>` | 13 | In order: EAX := 0; then Write32(ECX+0x8) := EAX; then Write32(ECX) := EAX; then Write32(ECX+0x4) := EAX; then EAX := ECX. | 0 | CF=OF=SF=0, ZF=PF=1, AF undefined (last self-XOR); other flags unchanged |
| `0x35d36` | `FUN_00e15d36` | 5 | In order: Write32(ECX) := EDX; then EAX := ECX. | 0 | unchanged |
| `0x3fbc9` | `FUN_00e1fbc9` | 11 | In order: EAX := Read32(0x185fed4); then Write32(0x185fed8) := EAX. | 0 | unchanged |
| `0x4e300` | `FUN_00e2e300` | 37 | In order: Write32(ECX) := 0x0; then EAX := ECX; then Write32(ECX+0x4) := 0x0; then Write32(ECX+0x8) := 0x0; then Write32(ECX+0xc) := 0x3f; then Write32(ECX+0x10) := 0xffffffc0. | 0 | unchanged |
| `0x50740` | `FUN_00e30740` | 79 | In order: Write32(ECX+0x18) := 0x0; then EAX := ECX; then Write32(ECX+0x14) := 0x0; then Write32(ECX+0x10) := 0x0; then Write32(ECX) := 0x3f800000; then Write32(ECX+0xc) := 0x0; then Write32(ECX+0x8) := 0x0; then Write32(ECX+0x4) := 0x0; then Write32(ECX+0x1c) := 0x0; then Write32(ECX+0x20) := 0x0; then Write32(ECX+0x24) := 0x0; then Write32(ECX+0x28) := 0x0. | 0 | unchanged |
| `0x58740` | `FUN_00e38740` | 4 | EAX_out = (ECX_in+0x8) modulo 2^32; no memory dereference; other EAX bits preserved for AX. | 0 | unchanged |
| `0x58750` | `FUN_00e38750` | 4 | EAX_out = Read32(ECX_in+0x2c); other EAX bits are preserved for AL/AX. | 0 | unchanged |
| `0x58860` | `FUN_00e38860` | 9 | Write32(ECX_in) = 0x0; non-stack general registers unchanged. | 4 | unchanged |
| `0x588d0` | `FUN_00e388d0` | 9 | In order: EAX := Read32(ECX); then Write32(ECX) := 0x0. | 0 | unchanged |
| `0x596d2` | `FUN_00e396d2` | 71 | In order: EAX := 0; then Write32(ECX+0xc0) := EAX; then Write32(ECX+0xe4) := EAX; then Write32(ECX+0xe8) := EAX; then Write32(ECX+0xc4) := EAX; then Write32(ECX+0xc8) := EAX; then Write32(ECX+0xcc) := EAX; then Write32(ECX+0xd0) := EAX; then Write32(ECX+0xd4) := EAX; then Write32(ECX+0xd8) := EAX; then Write32(ECX+0xdc) := EAX; then Write32(ECX+0xe0) := EAX; then EAX := ECX. | 0 | CF=OF=SF=0, ZF=PF=1, AF undefined (last self-XOR); other flags unchanged |
| `0x6907a` | `FUN_00e4907a` | 39 | In order: EAX := Read32(ECX+0x34); then EDX := 0; then EAX := Read32(EAX+0x4); then Write32(ECX+0x38) := EAX; then Write32(ECX+0x3c) := EDX; then EAX := Read32(ECX+0x50); then EAX := Read32(EAX+0x4); then Write32(ECX+0x54) := EAX; then Write32(ECX+0x58) := EDX; then EAX := Read32(ECX+0x5c); then EAX := Read32(EAX+0x4); then Write32(ECX+0x60) := EAX; then Write32(ECX+0x64) := EDX. | 0 | CF=OF=SF=0, ZF=PF=1, AF undefined (last self-XOR); other flags unchanged |
| `0x69195` | `FUN_00e49195` | 4 | EAX_out = Read32(ECX_in+0x30); other EAX bits are preserved for AL/AX. | 0 | unchanged |
| `0x69199` | `FUN_00e49199` | 4 | EAX_out = Read32(ECX_in+0x4c); other EAX bits are preserved for AL/AX. | 0 | unchanged |
| `0x69de0` | `FUN_00e49de0` | 4 | EAX_out = Read32(ECX_in+0x8); other EAX bits are preserved for AL/AX. | 0 | unchanged |
| `0x69de4` | `FUN_00e49de4` | 4 | EAX_out = Read32(ECX_in+0xc); other EAX bits are preserved for AL/AX. | 0 | unchanged |
| `0xa16aa` | `FUN_00e816aa` | 29 | In order: EAX := 0; then Write32(ECX) := 0x1185edc; then Write32(ECX+0x4) := EAX; then Write32(ECX+0x8) := EAX; then Write32(ECX+0xc) := EAX; then Write32(ECX+0x10) := EAX; then Write32(ECX+0x14) := EAX; then Write32(ECX+0x18) := EAX; then EAX := ECX. | 0 | CF=OF=SF=0, ZF=PF=1, AF undefined (last self-XOR); other flags unchanged |
| `0xd5617` | `StopCheats` | 25 | In order: EAX := Read32(0x12a2ec0); then ECX := 0; then Write8(EAX+0xe) := 0x1; then Write32(EAX+0x4b8) := ECX; then Write16(EAX+0x4bc) := CX. | 0 | CF=OF=SF=0, ZF=PF=1, AF undefined (last self-XOR); other flags unchanged |
| `0x16dc4e` | `FUN_00f4dc4e` | 28 | In order: Write8(ECX+0x898) := 0x1; then Write32(ECX+0x88c) := 0x41700000; then Write32(ECX+0x890) := 0x3f800000. | 0 | unchanged |
| `0x192e13` | `FUN_00f72e13` | 11 | Write32(0xb65c0a8) = 0x1; non-stack general registers unchanged. | 0 | unchanged |
| `0x195b00` | `FUN_00f75b00` | 32 | In order: EAX := 0; then Write32(ECX+0xc) := EAX; then Write32(ECX+0x8) := EAX; then Write32(ECX+0x4) := EAX; then Write32(ECX) := EAX; then Write32(ECX+0x10) := EAX; then Write32(ECX+0x14) := EAX; then Write32(ECX+0x18) := EAX; then Write32(ECX+0x1c) := EAX; then Write32(ECX+0x20) := EAX; then Write8(ECX+0x24) := AL. | 0 | CF=OF=SF=0, ZF=PF=1, AF undefined (last self-XOR); other flags unchanged |
| `0x1aaec2` | `FUN_00f8aec2` | 1 | No body operation; non-stack general registers and flags unchanged. No return value is established. | 0 | unchanged |
| `0x1bbc48` | `FUN_00f9bc48` | 28 | In order: EAX := 0x1010101; then Write16(0x129a11c) := AX; then Write8(0x129a11e) := AL; then Write16(0x129a170) := AX; then Write8(0x129a172) := AL. | 0 | unchanged |
| `0x1bbd88` | `FUN_00f9bd88` | 28 | In order: EAX := 0x1010101; then Write16(0x129a11c) := AX; then Write8(0x129a11e) := AL; then Write16(0x129a170) := AX; then Write8(0x129a172) := AL. | 0 | unchanged |
| `0x1bc755` | `FUN_00f9c755` | 1 | No body operation; non-stack general registers and flags unchanged. No return value is established. | 0 | unchanged |
| `0x1c2548` | `FUN_00fa2548` | 45 | In order: EAX := 0; then Write32(ECX) := EAX; then Write32(ECX+0x4) := EAX; then Write32(ECX+0x8) := EAX; then Write32(ECX+0xc) := EAX; then Write32(ECX+0x10) := EAX; then Write32(ECX+0x14) := EAX; then Write32(ECX+0x18) := EAX; then Write32(ECX+0x1c) := EAX; then Write32(ECX+0x24) := EAX; then Write32(ECX+0x20) := EAX; then EAX := ECX; then Write32(ECX+0x28) := 0xda000000; then Write8(ECX+0x2c) := 0x7a. | 0 | CF=OF=SF=0, ZF=PF=1, AF undefined (last self-XOR); other flags unchanged |
| `0x1e7496` | `FUN_00fc7496` | 31 | In order: EAX := 0; then Write32(ECX+0x18) := EAX; then Write32(ECX+0x1c) := EAX; then Write32(ECX+0x20) := EAX; then Write32(ECX) := EAX; then Write32(ECX+0x4) := EAX; then Write32(ECX+0x8) := EAX; then Write32(ECX+0xc) := EAX; then Write32(ECX+0x10) := EAX; then Write8(ECX+0x14) := AL; then EAX := ECX. | 0 | CF=OF=SF=0, ZF=PF=1, AF undefined (last self-XOR); other flags unchanged |
| `0x2055fe` | `FUN_00fe55fe` | 43 | In order: Write32(ECX) := 0x11baf8c; then EAX := ECX; then Write16(ECX+0x14) := 0x0; then Write32(ECX+0x4) := 0x123dc60; then Write32(ECX+0x8) := 0x42; then Write32(ECX+0xc) := 0x1244380; then Write32(ECX+0x10) := 0x6. | 0 | unchanged |
| `0x20b589` | `FUN_00feb589` | 4 | EAX_out = (ECX_in+0x1c) modulo 2^32; no memory dereference; other EAX bits preserved for AX. | 0 | unchanged |
| `0x21676e` | `FUN_00ff676e` | 7 | Write32(0x12a2e34) = ECX_in; non-stack general registers unchanged. | 0 | unchanged |
| `0x22058b` | `FUN_0100058b` | 7 | EAX_out = (ECX_in+0x20b8) modulo 2^32; no memory dereference; other EAX bits preserved for AX. | 0 | unchanged |
| `0x22069d` | `FUN_0100069d` | 11 | In order: Write8(ECX+0xe) := 0x1; then EAX := (ECX+0x90) modulo 2^32 (address only). | 0 | unchanged |
| `0x2206a8` | `FUN_010006a8` | 7 | EAX_out = (ECX_in+0x90) modulo 2^32; no memory dereference; other EAX bits preserved for AX. | 0 | unchanged |
| `0x2206af` | `FUN_010006af` | 6 | EAX_out = Read32(0x12a2ec0); other EAX bits are preserved for AL/AX. | 0 | unchanged |
| `0x24c1a8` | `FUN_0102c1a8` | 28 | In order: EAX := 0; then Write32(ECX) := EAX; then Write32(ECX+0x4) := EAX; then Write32(ECX+0x8) := EAX; then Write32(ECX+0xc) := EAX; then Write8(ECX+0x10) := AL; then Write32(ECX+0x14) := EAX; then Write8(ECX+0x18) := AL; then Write32(ECX+0x1c) := EAX; then EAX := ECX. | 0 | CF=OF=SF=0, ZF=PF=1, AF undefined (last self-XOR); other flags unchanged |
| `0x270547` | `FUN_01050547` | 53 | In order: EAX := 0; then Write32(0x12fa884) := EAX; then Write32(0x12fa880) := EAX; then Write32(0x12fa874) := EAX; then Write32(0x12fa870) := EAX; then Write32(0x12fa87c) := EAX; then Write32(0x12fa878) := EAX; then Write32(0x12fa864) := EAX; then Write32(0x12fa860) := EAX; then Write32(0x12fa86c) := EAX; then Write32(0x12fa868) := EAX. | 0 | CF=OF=SF=0, ZF=PF=1, AF undefined (last self-XOR); other flags unchanged |
| `0x2890b9` | `FUN_010690b9` | 30 | In order: EAX := 0; then Write32(ECX) := 0x11c7990; then Write8(ECX+0x8) := AL; then Write32(ECX+0xc) := EAX; then Write32(ECX+0x10) := EAX; then Write8(ECX+0x14) := AL; then EAX := ECX; then Write32(ECX+0x4) := 0x2. | 0 | CF=OF=SF=0, ZF=PF=1, AF undefined (last self-XOR); other flags unchanged |
| `0x292597` | `FUN_01072597` | 37 | In order: EAX := 0xffff; then Write16(ECX+0x8) := AX; then EAX := Read32(0x1257448); then Write32(ECX) := EAX; then EAX := Read32(0x125744c); then Write32(ECX+0x4) := EAX; then AX := Read16(0x1257450); other bits of its 32-bit register are preserved; then Write16(ECX+0x8) := AX; then EAX := ECX. | 0 | unchanged |
| `0x297e3c` | `FUN_01077e3c` | 29 | In order: EAX := 0; then Write32(ECX) := 0x11b52dc; then Write32(ECX+0x4) := EAX; then Write32(ECX+0x8) := EAX; then Write32(ECX+0x14) := EAX; then Write32(ECX+0xc) := EAX; then Write32(ECX+0x10) := EAX; then Write32(ECX+0x18) := EAX; then EAX := ECX. | 0 | CF=OF=SF=0, ZF=PF=1, AF undefined (last self-XOR); other flags unchanged |
| `0x29b82b` | `FUN_0107b82b` | 23 | In order: EAX := 0; then Write32(ECX+0xc) := EAX; then Write32(ECX+0x1c) := EAX; then Write32(ECX+0x20) := EAX; then Write32(ECX+0x24) := EAX; then Write32(ECX+0x30) := EAX; then Write32(ECX+0x34) := EAX; then EAX := ECX. | 0 | CF=OF=SF=0, ZF=PF=1, AF undefined (last self-XOR); other flags unchanged |
| `0x2a23af` | `FUN_010823af` | 33 | In order: EAX := 0; then Write32(ECX+0x14) := 0x70000000; then Write32(ECX+0x8) := EAX; then Write32(ECX+0xc) := EAX; then Write32(ECX+0x10) := EAX; then Write32(ECX+0x98) := EAX; then Write8(ECX+0xa8) := AL; then AL := 0x1; other bits of its 32-bit register are preserved. | 0 | CF=OF=SF=0, ZF=PF=1, AF undefined (last self-XOR); other flags unchanged |
| `0x2a23d0` | `FUN_010823d0` | 33 | In order: EAX := 0; then Write32(ECX+0x14) := 0x50000000; then Write32(ECX+0x8) := EAX; then Write32(ECX+0xc) := EAX; then Write32(ECX+0x10) := EAX; then Write32(ECX+0x98) := EAX; then Write8(ECX+0xa8) := AL; then AL := 0x1; other bits of its 32-bit register are preserved. | 0 | CF=OF=SF=0, ZF=PF=1, AF undefined (last self-XOR); other flags unchanged |
| `0x2a23f1` | `FUN_010823f1` | 34 | In order: EAX := 0; then Write32(ECX+0x14) := 0x54000000; then Write32(ECX+0x8) := EAX; then Write32(ECX+0xc) := EAX; then Write32(ECX+0x10) := EAX; then Write32(ECX+0x98) := EAX; then AL := 0x1; other bits of its 32-bit register are preserved; then Write8(ECX+0xa8) := 0x1. | 0 | CF=OF=SF=0, ZF=PF=1, AF undefined (last self-XOR); other flags unchanged |
| `0x2b2990` | `FUN_01092990` | 1 | No body operation; non-stack general registers and flags unchanged. No return value is established. | 0 | unchanged |
| `0x2b75b0` | `FUN_010975b0` | 40 | In order: Write32(ECX) := 0x0; then EAX := ECX; then Write32(ECX+0x4) := 0x0; then Write32(ECX+0x8) := 0x3f; then Write32(ECX+0xc) := 0x0; then Write16(ECX+0x10) := 0x1; then Write8(ECX+0x12) := 0x1. | 0 | unchanged |
| `0x2ca300` | `FUN_010aa300` | 44 | In order: Write32(ECX+0x4) := 0x0; then EAX := ECX; then Write32(ECX) := 0x0; then Write32(ECX+0x8) := 0x0; then Write32(ECX+0x10) := 0x0; then Write32(ECX+0xc) := 0x0; then Write32(ECX+0x14) := 0x0. | 0 | unchanged |
| `0x2cf970` | `FUN_010af970` | 6 | EAX_out = Read32(0x13dc3c4); other EAX bits are preserved for AL/AX. | 0 | unchanged |
| `0x2deb20` | `FUN_010beb20` | 4 | EAX_out = (ECX_in+0x18) modulo 2^32; no memory dereference; other EAX bits preserved for AX. | 0 | unchanged |
| `0x301e20` | `FUN_010e1e20` | 93 | In order: Write32(ECX+0x30) := 0x0; then EAX := ECX; then Write32(ECX+0x2c) := 0x0; then Write32(ECX+0x28) := 0x0; then Write32(ECX+0x24) := 0x0; then Write32(ECX) := 0x0; then Write32(ECX+0x4) := 0x0; then Write32(ECX+0x18) := 0x0; then Write32(ECX+0x1c) := 0x0; then Write32(ECX+0x20) := 0x0; then Write32(ECX+0x8) := 0x0; then Write32(ECX+0xc) := 0x0; then Write32(ECX+0x10) := 0x0; then Write32(ECX+0x14) := 0x0. | 0 | unchanged |
| `0x319091` | `FUN_010f9091` | 1 | No body operation; non-stack general registers and flags unchanged. No return value is established. | 0 | unchanged |
| `0x32ce34` | `FUN_0110ce34` | 1 | No body operation; non-stack general registers and flags unchanged. No return value is established. | 0 | unchanged |
| `0x32d0de` | `FUN_0110d0de` | 26 | In order: EAX := 0; then Write32(ECX) := 0x2; then Write32(ECX+0x4) := EAX; then Write32(ECX+0x8) := EAX; then Write32(ECX+0xc) := EAX; then Write32(ECX+0x10) := EAX; then Write8(ECX+0x14) := AL; then EAX := ECX. | 0 | CF=OF=SF=0, ZF=PF=1, AF undefined (last self-XOR); other flags unchanged |
| `0x32f066` | `FUN_0110f066` | 13 | In order: EAX := 0; then Write32(ECX) := EAX; then Write32(ECX+0x4) := EAX; then Write32(ECX+0x8) := EAX; then EAX := ECX. | 0 | CF=OF=SF=0, ZF=PF=1, AF undefined (last self-XOR); other flags unchanged |
| `0x32fdbc` | `FUN_0110fdbc` | 1 | No body operation; non-stack general registers and flags unchanged. No return value is established. | 0 | unchanged |
| `0x32fdc0` | `FUN_0110fdc0` | 6 | EAX_out = 0x11be97c; other EAX bits are preserved for AL/AX. | 0 | unchanged |
| `0x32fdc6` | `FUN_0110fdc6` | 1 | No body operation; non-stack general registers and flags unchanged. No return value is established. | 0 | unchanged |
| `0x33336a` | `FUN_0111336a` | 8 | EAX_out = Read32(ECX_in*4+0x11847c0); other EAX bits are preserved for AL/AX. | 0 | unchanged |
| `0x34e633` | `FUN_0112e633` | 11 | Write32(0x1246908) = 0x1185d3c; non-stack general registers unchanged. | 0 | unchanged |
| `0x34e682` | `FUN_0112e682` | 11 | Write32(0x1246918) = 0x1185dd4; non-stack general registers unchanged. | 0 | unchanged |
| `0x34e68d` | `FUN_0112e68d` | 11 | Write32(0x1246934) = 0x1185dd4; non-stack general registers unchanged. | 0 | unchanged |
| `0x34e698` | `FUN_0112e698` | 11 | Write32(0x1246950) = 0x1185dd4; non-stack general registers unchanged. | 0 | unchanged |
| `0x34e760` | `FUN_0112e760` | 11 | Write32(0x1246994) = 0x1185dd4; non-stack general registers unchanged. | 0 | unchanged |
| `0x34e7e3` | `FUN_0112e7e3` | 11 | Write32(0x1246a20) = 0x118790c; non-stack general registers unchanged. | 0 | unchanged |
| `0x34e85c` | `FUN_0112e85c` | 11 | Write32(0x1246a24) = 0x1185dd4; non-stack general registers unchanged. | 0 | unchanged |
| `0x34e91b` | `FUN_0112e91b` | 11 | Write32(0x1246a2c) = 0x1185dd4; non-stack general registers unchanged. | 0 | unchanged |
| `0x34ead4` | `FUN_0112ead4` | 11 | Write32(0x1246a34) = 0x1185dd4; non-stack general registers unchanged. | 0 | unchanged |
| `0x34edc3` | `FUN_0112edc3` | 11 | Write32(0x1246b44) = 0x1185dd4; non-stack general registers unchanged. | 0 | unchanged |
| `0x34edef` | `FUN_0112edef` | 11 | Write32(0x1246d70) = 0x1185d3c; non-stack general registers unchanged. | 0 | unchanged |
| `0x34edfa` | `FUN_0112edfa` | 11 | Write32(0x1246d80) = 0x1185d3c; non-stack general registers unchanged. | 0 | unchanged |
| `0x34ee05` | `FUN_0112ee05` | 11 | Write32(0x1246d90) = 0x1185d3c; non-stack general registers unchanged. | 0 | unchanged |
| `0x34ee10` | `FUN_0112ee10` | 11 | Write32(0x1246da0) = 0x1185d3c; non-stack general registers unchanged. | 0 | unchanged |
| `0x34ee1b` | `FUN_0112ee1b` | 11 | Write32(0x1246db0) = 0x1185d3c; non-stack general registers unchanged. | 0 | unchanged |
| `0x34ee26` | `FUN_0112ee26` | 11 | Write32(0x1246dc0) = 0x1185d3c; non-stack general registers unchanged. | 0 | unchanged |
| `0x34ee31` | `FUN_0112ee31` | 11 | Write32(0x1246dd0) = 0x1185d3c; non-stack general registers unchanged. | 0 | unchanged |
| `0x34ee3c` | `FUN_0112ee3c` | 11 | Write32(0x1246de0) = 0x1185d3c; non-stack general registers unchanged. | 0 | unchanged |
| `0x34ee47` | `FUN_0112ee47` | 11 | Write32(0x1246df0) = 0x1185d3c; non-stack general registers unchanged. | 0 | unchanged |
| `0x34ee52` | `FUN_0112ee52` | 11 | Write32(0x1246e00) = 0x1185d3c; non-stack general registers unchanged. | 0 | unchanged |
| `0x34ee5d` | `FUN_0112ee5d` | 11 | Write32(0x1246e10) = 0x1185d3c; non-stack general registers unchanged. | 0 | unchanged |
| `0x34ee68` | `FUN_0112ee68` | 11 | Write32(0x1246e20) = 0x1185d3c; non-stack general registers unchanged. | 0 | unchanged |
| `0x34ee73` | `FUN_0112ee73` | 11 | Write32(0x1246e30) = 0x1185d3c; non-stack general registers unchanged. | 0 | unchanged |
| `0x34ee7e` | `FUN_0112ee7e` | 11 | Write32(0x1246e40) = 0x1185d3c; non-stack general registers unchanged. | 0 | unchanged |
| `0x34ee89` | `FUN_0112ee89` | 11 | Write32(0x1246e50) = 0x1185d3c; non-stack general registers unchanged. | 0 | unchanged |
| `0x34ee94` | `FUN_0112ee94` | 11 | Write32(0x1246e60) = 0x1185d3c; non-stack general registers unchanged. | 0 | unchanged |
| `0x34ee9f` | `FUN_0112ee9f` | 11 | Write32(0x1246e70) = 0x1185d3c; non-stack general registers unchanged. | 0 | unchanged |
| `0x34eeaa` | `FUN_0112eeaa` | 11 | Write32(0x1246e80) = 0x1185d3c; non-stack general registers unchanged. | 0 | unchanged |
| `0x34eeb5` | `FUN_0112eeb5` | 11 | Write32(0x1246e90) = 0x1185d3c; non-stack general registers unchanged. | 0 | unchanged |
| `0x34eec0` | `FUN_0112eec0` | 11 | Write32(0x1246ea0) = 0x1185d3c; non-stack general registers unchanged. | 0 | unchanged |
| `0x34eecb` | `FUN_0112eecb` | 11 | Write32(0x1246eb0) = 0x1185d3c; non-stack general registers unchanged. | 0 | unchanged |
| `0x34eed6` | `FUN_0112eed6` | 11 | Write32(0x1246ec0) = 0x1185d3c; non-stack general registers unchanged. | 0 | unchanged |
| `0x34eee1` | `FUN_0112eee1` | 11 | Write32(0x1246ed0) = 0x1185d3c; non-stack general registers unchanged. | 0 | unchanged |
| `0x34eeec` | `FUN_0112eeec` | 11 | Write32(0x1246ee0) = 0x1185d3c; non-stack general registers unchanged. | 0 | unchanged |
| `0x34eef7` | `FUN_0112eef7` | 11 | Write32(0x1246ef0) = 0x1185d3c; non-stack general registers unchanged. | 0 | unchanged |
| `0x34ef02` | `FUN_0112ef02` | 11 | Write32(0x1246f00) = 0x1185d3c; non-stack general registers unchanged. | 0 | unchanged |
| `0x34ef0d` | `FUN_0112ef0d` | 11 | Write32(0x1246f10) = 0x1185d3c; non-stack general registers unchanged. | 0 | unchanged |
| `0x34ef18` | `FUN_0112ef18` | 11 | Write32(0x1246f20) = 0x1185d3c; non-stack general registers unchanged. | 0 | unchanged |
| `0x34ef23` | `FUN_0112ef23` | 11 | Write32(0x1246f30) = 0x1185d3c; non-stack general registers unchanged. | 0 | unchanged |
| `0x34ef2e` | `FUN_0112ef2e` | 11 | Write32(0x1246f40) = 0x1185d3c; non-stack general registers unchanged. | 0 | unchanged |
| `0x34ef39` | `FUN_0112ef39` | 11 | Write32(0x1246f50) = 0x1185d3c; non-stack general registers unchanged. | 0 | unchanged |
| `0x34ef44` | `FUN_0112ef44` | 11 | Write32(0x1246f60) = 0x1185d3c; non-stack general registers unchanged. | 0 | unchanged |
| `0x34ef4f` | `FUN_0112ef4f` | 11 | Write32(0x1246f70) = 0x1185d3c; non-stack general registers unchanged. | 0 | unchanged |
| `0x34ef5a` | `FUN_0112ef5a` | 11 | Write32(0x1246f80) = 0x1185d3c; non-stack general registers unchanged. | 0 | unchanged |
| `0x34ef65` | `FUN_0112ef65` | 11 | Write32(0x1246f90) = 0x1185d3c; non-stack general registers unchanged. | 0 | unchanged |
| `0x34ef70` | `FUN_0112ef70` | 11 | Write32(0x1246fa0) = 0x1185d3c; non-stack general registers unchanged. | 0 | unchanged |
| `0x34ef7b` | `FUN_0112ef7b` | 11 | Write32(0x1246fb0) = 0x1185d3c; non-stack general registers unchanged. | 0 | unchanged |
| `0x34ef86` | `FUN_0112ef86` | 11 | Write32(0x1246fc0) = 0x1185d3c; non-stack general registers unchanged. | 0 | unchanged |
| `0x34ef91` | `FUN_0112ef91` | 11 | Write32(0x1246fd0) = 0x1185d3c; non-stack general registers unchanged. | 0 | unchanged |
| `0x34ef9c` | `FUN_0112ef9c` | 11 | Write32(0x1246fe0) = 0x1185d3c; non-stack general registers unchanged. | 0 | unchanged |
| `0x34efa7` | `FUN_0112efa7` | 11 | Write32(0x1246ff0) = 0x1185d3c; non-stack general registers unchanged. | 0 | unchanged |
| `0x34efb2` | `FUN_0112efb2` | 11 | Write32(0x1247000) = 0x1185d3c; non-stack general registers unchanged. | 0 | unchanged |
| `0x34efbd` | `FUN_0112efbd` | 11 | Write32(0x1247010) = 0x1185d3c; non-stack general registers unchanged. | 0 | unchanged |
| `0x34efc8` | `FUN_0112efc8` | 11 | Write32(0x1247020) = 0x1185d3c; non-stack general registers unchanged. | 0 | unchanged |
| `0x34efd3` | `FUN_0112efd3` | 11 | Write32(0x1247030) = 0x1185d3c; non-stack general registers unchanged. | 0 | unchanged |
| `0x34efde` | `FUN_0112efde` | 11 | Write32(0x1247040) = 0x1185d3c; non-stack general registers unchanged. | 0 | unchanged |
| `0x34efe9` | `FUN_0112efe9` | 11 | Write32(0x1247050) = 0x1185d3c; non-stack general registers unchanged. | 0 | unchanged |
| `0x34eff4` | `FUN_0112eff4` | 11 | Write32(0x1247060) = 0x1185d3c; non-stack general registers unchanged. | 0 | unchanged |
| `0x34efff` | `FUN_0112efff` | 11 | Write32(0x1247070) = 0x1185d3c; non-stack general registers unchanged. | 0 | unchanged |
| `0x34f00a` | `FUN_0112f00a` | 11 | Write32(0x1247080) = 0x1185d3c; non-stack general registers unchanged. | 0 | unchanged |
| `0x34f015` | `FUN_0112f015` | 11 | Write32(0x1247090) = 0x1185d3c; non-stack general registers unchanged. | 0 | unchanged |
| `0x34f020` | `FUN_0112f020` | 11 | Write32(0x12470a0) = 0x1185d3c; non-stack general registers unchanged. | 0 | unchanged |
| `0x34f02b` | `FUN_0112f02b` | 11 | Write32(0x12470b0) = 0x1185d3c; non-stack general registers unchanged. | 0 | unchanged |
| `0x34f036` | `FUN_0112f036` | 11 | Write32(0x12470c0) = 0x1185d3c; non-stack general registers unchanged. | 0 | unchanged |
| `0x34f041` | `FUN_0112f041` | 11 | Write32(0x12470d0) = 0x1185d3c; non-stack general registers unchanged. | 0 | unchanged |
| `0x34f04c` | `FUN_0112f04c` | 11 | Write32(0x12470e0) = 0x1185d3c; non-stack general registers unchanged. | 0 | unchanged |
| `0x34f057` | `FUN_0112f057` | 11 | Write32(0x12470f0) = 0x1185d3c; non-stack general registers unchanged. | 0 | unchanged |
| `0x34f062` | `FUN_0112f062` | 11 | Write32(0x1247100) = 0x1185d3c; non-stack general registers unchanged. | 0 | unchanged |
| `0x34f06d` | `FUN_0112f06d` | 11 | Write32(0x1247110) = 0x1185d3c; non-stack general registers unchanged. | 0 | unchanged |
| `0x34f078` | `FUN_0112f078` | 11 | Write32(0x1247120) = 0x1185d3c; non-stack general registers unchanged. | 0 | unchanged |
| `0x34f083` | `FUN_0112f083` | 11 | Write32(0x1247130) = 0x1185d3c; non-stack general registers unchanged. | 0 | unchanged |
| `0x34f08e` | `FUN_0112f08e` | 11 | Write32(0x1247140) = 0x1185d3c; non-stack general registers unchanged. | 0 | unchanged |
| `0x34f099` | `FUN_0112f099` | 11 | Write32(0x1247150) = 0x1185d3c; non-stack general registers unchanged. | 0 | unchanged |
| `0x34f0a4` | `FUN_0112f0a4` | 11 | Write32(0x1247160) = 0x1185d3c; non-stack general registers unchanged. | 0 | unchanged |
| `0x34f0af` | `FUN_0112f0af` | 11 | Write32(0x1247170) = 0x1185d3c; non-stack general registers unchanged. | 0 | unchanged |
| `0x34f0ba` | `FUN_0112f0ba` | 11 | Write32(0x1247180) = 0x1185d3c; non-stack general registers unchanged. | 0 | unchanged |
| `0x34f0c5` | `FUN_0112f0c5` | 11 | Write32(0x1247190) = 0x1185d3c; non-stack general registers unchanged. | 0 | unchanged |
| `0x34f0d0` | `FUN_0112f0d0` | 11 | Write32(0x12471a0) = 0x1185d3c; non-stack general registers unchanged. | 0 | unchanged |
| `0x34f0db` | `FUN_0112f0db` | 11 | Write32(0x12471b0) = 0x1185d3c; non-stack general registers unchanged. | 0 | unchanged |
| `0x34f0e6` | `FUN_0112f0e6` | 11 | Write32(0x12471c0) = 0x1185d3c; non-stack general registers unchanged. | 0 | unchanged |
| `0x34f0f1` | `FUN_0112f0f1` | 11 | Write32(0x12471d0) = 0x1185d3c; non-stack general registers unchanged. | 0 | unchanged |
| `0x34f0fc` | `FUN_0112f0fc` | 11 | Write32(0x12471e0) = 0x1185d3c; non-stack general registers unchanged. | 0 | unchanged |
| `0x34f107` | `FUN_0112f107` | 11 | Write32(0x12471f0) = 0x1185d3c; non-stack general registers unchanged. | 0 | unchanged |
| `0x34f112` | `FUN_0112f112` | 11 | Write32(0x1247200) = 0x1185d3c; non-stack general registers unchanged. | 0 | unchanged |
| `0x34f11d` | `FUN_0112f11d` | 11 | Write32(0x1247210) = 0x1185d3c; non-stack general registers unchanged. | 0 | unchanged |
| `0x34f128` | `FUN_0112f128` | 11 | Write32(0x1247220) = 0x1185d3c; non-stack general registers unchanged. | 0 | unchanged |
| `0x34f133` | `FUN_0112f133` | 11 | Write32(0x1247230) = 0x1185d3c; non-stack general registers unchanged. | 0 | unchanged |
| `0x34f13e` | `FUN_0112f13e` | 11 | Write32(0x1247240) = 0x1185d3c; non-stack general registers unchanged. | 0 | unchanged |
| `0x34f149` | `FUN_0112f149` | 11 | Write32(0x1247250) = 0x1185d3c; non-stack general registers unchanged. | 0 | unchanged |
| `0x34f154` | `FUN_0112f154` | 11 | Write32(0x1247260) = 0x1185d3c; non-stack general registers unchanged. | 0 | unchanged |
| `0x34f15f` | `FUN_0112f15f` | 11 | Write32(0x1247270) = 0x1185d3c; non-stack general registers unchanged. | 0 | unchanged |
| `0x34f16a` | `FUN_0112f16a` | 11 | Write32(0x1247280) = 0x1185d3c; non-stack general registers unchanged. | 0 | unchanged |
| `0x34f175` | `FUN_0112f175` | 11 | Write32(0x1247290) = 0x1185d3c; non-stack general registers unchanged. | 0 | unchanged |
| `0x34f180` | `FUN_0112f180` | 11 | Write32(0x12472a0) = 0x1185d3c; non-stack general registers unchanged. | 0 | unchanged |
| `0x34f18b` | `FUN_0112f18b` | 11 | Write32(0x12472b0) = 0x1185d3c; non-stack general registers unchanged. | 0 | unchanged |
| `0x34f196` | `FUN_0112f196` | 11 | Write32(0x12472c0) = 0x1185d3c; non-stack general registers unchanged. | 0 | unchanged |
| `0x34f1a1` | `FUN_0112f1a1` | 11 | Write32(0x12472d0) = 0x1185d3c; non-stack general registers unchanged. | 0 | unchanged |
| `0x34f1ac` | `FUN_0112f1ac` | 11 | Write32(0x12472e0) = 0x1185d3c; non-stack general registers unchanged. | 0 | unchanged |
| `0x34f1b7` | `FUN_0112f1b7` | 11 | Write32(0x12472f0) = 0x1185d3c; non-stack general registers unchanged. | 0 | unchanged |
| `0x34f1c2` | `FUN_0112f1c2` | 11 | Write32(0x1247300) = 0x1185d3c; non-stack general registers unchanged. | 0 | unchanged |
| `0x34f1cd` | `FUN_0112f1cd` | 11 | Write32(0x1247310) = 0x1185d3c; non-stack general registers unchanged. | 0 | unchanged |
| `0x34f1d8` | `FUN_0112f1d8` | 11 | Write32(0x1247320) = 0x1185d3c; non-stack general registers unchanged. | 0 | unchanged |
| `0x34f1e3` | `FUN_0112f1e3` | 11 | Write32(0x1247330) = 0x1185d3c; non-stack general registers unchanged. | 0 | unchanged |
| `0x34f1ee` | `FUN_0112f1ee` | 11 | Write32(0x1247340) = 0x1185d3c; non-stack general registers unchanged. | 0 | unchanged |
| `0x34f1f9` | `FUN_0112f1f9` | 11 | Write32(0x1247350) = 0x1185d3c; non-stack general registers unchanged. | 0 | unchanged |
| `0x34f293` | `FUN_0112f293` | 11 | Write32(0x1247360) = 0x1185d3c; non-stack general registers unchanged. | 0 | unchanged |
| `0x34f29e` | `FUN_0112f29e` | 11 | Write32(0x12473a4) = 0x1185d3c; non-stack general registers unchanged. | 0 | unchanged |
| `0x34f2a9` | `FUN_0112f2a9` | 11 | Write32(0x12473b4) = 0x1185d3c; non-stack general registers unchanged. | 0 | unchanged |
| `0x34f2b4` | `FUN_0112f2b4` | 11 | Write32(0x12473c4) = 0x1185d3c; non-stack general registers unchanged. | 0 | unchanged |
| `0x34f2bf` | `FUN_0112f2bf` | 11 | Write32(0x12473d4) = 0x1185d3c; non-stack general registers unchanged. | 0 | unchanged |
| `0x34f2ca` | `FUN_0112f2ca` | 11 | Write32(0x12473e4) = 0x1185d3c; non-stack general registers unchanged. | 0 | unchanged |
| `0x34f2d5` | `FUN_0112f2d5` | 11 | Write32(0x12473f4) = 0x1185d3c; non-stack general registers unchanged. | 0 | unchanged |
| `0x34f2e0` | `FUN_0112f2e0` | 11 | Write32(0x1247404) = 0x1185d3c; non-stack general registers unchanged. | 0 | unchanged |
| `0x34f2eb` | `FUN_0112f2eb` | 11 | Write32(0x1247414) = 0x1185d3c; non-stack general registers unchanged. | 0 | unchanged |
| `0x34f2f6` | `FUN_0112f2f6` | 11 | Write32(0x1247424) = 0x1185d3c; non-stack general registers unchanged. | 0 | unchanged |
| `0x34f301` | `FUN_0112f301` | 11 | Write32(0x1247434) = 0x1185d3c; non-stack general registers unchanged. | 0 | unchanged |
| `0x34f30c` | `FUN_0112f30c` | 11 | Write32(0x1247444) = 0x1185d3c; non-stack general registers unchanged. | 0 | unchanged |
| `0x34f317` | `FUN_0112f317` | 11 | Write32(0x1247454) = 0x1185d3c; non-stack general registers unchanged. | 0 | unchanged |
| `0x34f322` | `FUN_0112f322` | 11 | Write32(0x1247464) = 0x1185d3c; non-stack general registers unchanged. | 0 | unchanged |
| `0x34f32d` | `FUN_0112f32d` | 11 | Write32(0x1247474) = 0x1185d3c; non-stack general registers unchanged. | 0 | unchanged |
| `0x34f338` | `FUN_0112f338` | 11 | Write32(0x1247484) = 0x1185d3c; non-stack general registers unchanged. | 0 | unchanged |
| `0x34f343` | `FUN_0112f343` | 11 | Write32(0x1247494) = 0x1185d3c; non-stack general registers unchanged. | 0 | unchanged |
| `0x34f34e` | `FUN_0112f34e` | 11 | Write32(0x12474a4) = 0x1185d3c; non-stack general registers unchanged. | 0 | unchanged |
| `0x34f359` | `FUN_0112f359` | 11 | Write32(0x12474b4) = 0x1185d3c; non-stack general registers unchanged. | 0 | unchanged |
| `0x34f364` | `FUN_0112f364` | 11 | Write32(0x12474c4) = 0x1185d3c; non-stack general registers unchanged. | 0 | unchanged |
| `0x34f36f` | `FUN_0112f36f` | 11 | Write32(0x12474d4) = 0x1185d3c; non-stack general registers unchanged. | 0 | unchanged |
| `0x34f37a` | `FUN_0112f37a` | 11 | Write32(0x12474e4) = 0x1185d3c; non-stack general registers unchanged. | 0 | unchanged |
| `0x34f385` | `FUN_0112f385` | 11 | Write32(0x12474f4) = 0x1185d3c; non-stack general registers unchanged. | 0 | unchanged |
| `0x34f390` | `FUN_0112f390` | 11 | Write32(0x1247504) = 0x1185d3c; non-stack general registers unchanged. | 0 | unchanged |
| `0x34f39b` | `FUN_0112f39b` | 11 | Write32(0x1247514) = 0x1185d3c; non-stack general registers unchanged. | 0 | unchanged |
| `0x34f3a6` | `FUN_0112f3a6` | 11 | Write32(0x1247524) = 0x1185d3c; non-stack general registers unchanged. | 0 | unchanged |
| `0x34f3b1` | `FUN_0112f3b1` | 11 | Write32(0x1247534) = 0x1185d3c; non-stack general registers unchanged. | 0 | unchanged |
| `0x34f3bc` | `FUN_0112f3bc` | 11 | Write32(0x1247544) = 0x1185d3c; non-stack general registers unchanged. | 0 | unchanged |
| `0x34f3c7` | `FUN_0112f3c7` | 11 | Write32(0x1247554) = 0x1185d3c; non-stack general registers unchanged. | 0 | unchanged |
| `0x34f3d2` | `FUN_0112f3d2` | 11 | Write32(0x1247564) = 0x1185d3c; non-stack general registers unchanged. | 0 | unchanged |
| `0x34f3dd` | `FUN_0112f3dd` | 11 | Write32(0x1247574) = 0x1185d3c; non-stack general registers unchanged. | 0 | unchanged |
| `0x34f3e8` | `FUN_0112f3e8` | 11 | Write32(0x1247584) = 0x1185d3c; non-stack general registers unchanged. | 0 | unchanged |
| `0x34f3f3` | `FUN_0112f3f3` | 11 | Write32(0x1247594) = 0x1185d3c; non-stack general registers unchanged. | 0 | unchanged |
| `0x34f3fe` | `FUN_0112f3fe` | 11 | Write32(0x12475a4) = 0x1185d3c; non-stack general registers unchanged. | 0 | unchanged |
| `0x34f409` | `FUN_0112f409` | 11 | Write32(0x12475b4) = 0x1185d3c; non-stack general registers unchanged. | 0 | unchanged |
| `0x34f414` | `FUN_0112f414` | 11 | Write32(0x12475c4) = 0x1185d3c; non-stack general registers unchanged. | 0 | unchanged |
| `0x34f41f` | `FUN_0112f41f` | 11 | Write32(0x12475d4) = 0x1185d3c; non-stack general registers unchanged. | 0 | unchanged |
| `0x34f42a` | `FUN_0112f42a` | 11 | Write32(0x12475e4) = 0x1185d3c; non-stack general registers unchanged. | 0 | unchanged |
| `0x34f435` | `FUN_0112f435` | 11 | Write32(0x12475f4) = 0x1185d3c; non-stack general registers unchanged. | 0 | unchanged |
| `0x34f440` | `FUN_0112f440` | 11 | Write32(0x1247b28) = 0x1185d3c; non-stack general registers unchanged. | 0 | unchanged |
| `0x34f44b` | `FUN_0112f44b` | 11 | Write32(0x1247b38) = 0x1185d3c; non-stack general registers unchanged. | 0 | unchanged |
| `0x34f456` | `FUN_0112f456` | 11 | Write32(0x1247b48) = 0x1185d3c; non-stack general registers unchanged. | 0 | unchanged |
| `0x34f49d` | `FUN_0112f49d` | 11 | Write32(0x1247b58) = 0x1185d3c; non-stack general registers unchanged. | 0 | unchanged |
| `0x34f4a8` | `FUN_0112f4a8` | 11 | Write32(0x1247b68) = 0x1185d3c; non-stack general registers unchanged. | 0 | unchanged |
| `0x34f4b3` | `FUN_0112f4b3` | 11 | Write32(0x1247b78) = 0x1185d3c; non-stack general registers unchanged. | 0 | unchanged |
| `0x34f4be` | `FUN_0112f4be` | 11 | Write32(0x1247b88) = 0x1185d3c; non-stack general registers unchanged. | 0 | unchanged |
| `0x34f4c9` | `FUN_0112f4c9` | 11 | Write32(0x1247b98) = 0x1185d3c; non-stack general registers unchanged. | 0 | unchanged |
| `0x34f4de` | `FUN_0112f4de` | 11 | Write32(0x1247ba8) = 0x1185d3c; non-stack general registers unchanged. | 0 | unchanged |
| `0x34f4e9` | `FUN_0112f4e9` | 11 | Write32(0x1247bb8) = 0x1185d3c; non-stack general registers unchanged. | 0 | unchanged |
| `0x34f4f4` | `FUN_0112f4f4` | 11 | Write32(0x1247bc8) = 0x1185d3c; non-stack general registers unchanged. | 0 | unchanged |
| `0x34f513` | `FUN_0112f513` | 11 | Write32(0x1247bd8) = 0x1185d3c; non-stack general registers unchanged. | 0 | unchanged |
| `0x34f51e` | `FUN_0112f51e` | 11 | Write32(0x1247be8) = 0x1185d3c; non-stack general registers unchanged. | 0 | unchanged |
| `0x34f529` | `FUN_0112f529` | 11 | Write32(0x1247bf8) = 0x1185d3c; non-stack general registers unchanged. | 0 | unchanged |
| `0x34f534` | `FUN_0112f534` | 11 | Write32(0x1247c08) = 0x1185d3c; non-stack general registers unchanged. | 0 | unchanged |
| `0x34f53f` | `FUN_0112f53f` | 11 | Write32(0x1247c18) = 0x1185d3c; non-stack general registers unchanged. | 0 | unchanged |
| `0x34f54a` | `FUN_0112f54a` | 11 | Write32(0x1247c28) = 0x1185d3c; non-stack general registers unchanged. | 0 | unchanged |
| `0x34f555` | `FUN_0112f555` | 11 | Write32(0x1247c38) = 0x1185d3c; non-stack general registers unchanged. | 0 | unchanged |
| `0x34f560` | `FUN_0112f560` | 11 | Write32(0x1247c48) = 0x1185d3c; non-stack general registers unchanged. | 0 | unchanged |
| `0x34f56b` | `FUN_0112f56b` | 11 | Write32(0x1247c58) = 0x1185d3c; non-stack general registers unchanged. | 0 | unchanged |
| `0x34f576` | `FUN_0112f576` | 11 | Write32(0x1247c68) = 0x1185d3c; non-stack general registers unchanged. | 0 | unchanged |
| `0x34f581` | `FUN_0112f581` | 11 | Write32(0x1247c78) = 0x1185d3c; non-stack general registers unchanged. | 0 | unchanged |
| `0x34f58c` | `FUN_0112f58c` | 11 | Write32(0x1247c88) = 0x1185d3c; non-stack general registers unchanged. | 0 | unchanged |
| `0x34f597` | `FUN_0112f597` | 11 | Write32(0x1247c98) = 0x1185d3c; non-stack general registers unchanged. | 0 | unchanged |
| `0x34f5a2` | `FUN_0112f5a2` | 11 | Write32(0x1247ca8) = 0x1185d3c; non-stack general registers unchanged. | 0 | unchanged |
| `0x34f5ad` | `FUN_0112f5ad` | 11 | Write32(0x1247cb8) = 0x1185d3c; non-stack general registers unchanged. | 0 | unchanged |
| `0x34f5b8` | `FUN_0112f5b8` | 11 | Write32(0x1247cc8) = 0x1185d3c; non-stack general registers unchanged. | 0 | unchanged |
| `0x34f5c3` | `FUN_0112f5c3` | 11 | Write32(0x1247cd8) = 0x1185d3c; non-stack general registers unchanged. | 0 | unchanged |
| `0x34f5e2` | `FUN_0112f5e2` | 11 | Write32(0x1247ce8) = 0x1185d3c; non-stack general registers unchanged. | 0 | unchanged |
| `0x34f5ed` | `FUN_0112f5ed` | 11 | Write32(0x1247cf8) = 0x1185d3c; non-stack general registers unchanged. | 0 | unchanged |
| `0x34f5f8` | `FUN_0112f5f8` | 11 | Write32(0x1247d08) = 0x1185d3c; non-stack general registers unchanged. | 0 | unchanged |
| `0x34f603` | `FUN_0112f603` | 11 | Write32(0x1247d18) = 0x1185d3c; non-stack general registers unchanged. | 0 | unchanged |
| `0x34f60e` | `FUN_0112f60e` | 11 | Write32(0x1247d28) = 0x1185d3c; non-stack general registers unchanged. | 0 | unchanged |
| `0x34f619` | `FUN_0112f619` | 11 | Write32(0x1247d38) = 0x1185d3c; non-stack general registers unchanged. | 0 | unchanged |
| `0x34f624` | `FUN_0112f624` | 11 | Write32(0x1247d48) = 0x1185d3c; non-stack general registers unchanged. | 0 | unchanged |
| `0x34f62f` | `FUN_0112f62f` | 11 | Write32(0x1247d58) = 0x1185d3c; non-stack general registers unchanged. | 0 | unchanged |
| `0x34f63a` | `FUN_0112f63a` | 11 | Write32(0x1247d68) = 0x1185d3c; non-stack general registers unchanged. | 0 | unchanged |
| `0x34f645` | `FUN_0112f645` | 11 | Write32(0x1247d78) = 0x1185d3c; non-stack general registers unchanged. | 0 | unchanged |
| `0x34f650` | `FUN_0112f650` | 11 | Write32(0x1247d88) = 0x1185d3c; non-stack general registers unchanged. | 0 | unchanged |
| `0x34f65b` | `FUN_0112f65b` | 11 | Write32(0x1247d98) = 0x1185d3c; non-stack general registers unchanged. | 0 | unchanged |
| `0x34f666` | `FUN_0112f666` | 11 | Write32(0x1247da8) = 0x1185d3c; non-stack general registers unchanged. | 0 | unchanged |
| `0x34f671` | `FUN_0112f671` | 11 | Write32(0x1247db8) = 0x1185d3c; non-stack general registers unchanged. | 0 | unchanged |
| `0x34f67c` | `FUN_0112f67c` | 11 | Write32(0x1247dc8) = 0x1185d3c; non-stack general registers unchanged. | 0 | unchanged |
| `0x34f687` | `FUN_0112f687` | 11 | Write32(0x1247dd8) = 0x1185d3c; non-stack general registers unchanged. | 0 | unchanged |
| `0x34f692` | `FUN_0112f692` | 11 | Write32(0x1247de8) = 0x1185d3c; non-stack general registers unchanged. | 0 | unchanged |
| `0x34f69d` | `FUN_0112f69d` | 11 | Write32(0x1247df8) = 0x1185d3c; non-stack general registers unchanged. | 0 | unchanged |
| `0x34f6a8` | `FUN_0112f6a8` | 11 | Write32(0x1247e08) = 0x1185d3c; non-stack general registers unchanged. | 0 | unchanged |
| `0x34f6b3` | `FUN_0112f6b3` | 11 | Write32(0x1247e18) = 0x1185d3c; non-stack general registers unchanged. | 0 | unchanged |
| `0x34f6be` | `FUN_0112f6be` | 11 | Write32(0x1247e28) = 0x1185d3c; non-stack general registers unchanged. | 0 | unchanged |
| `0x34f6c9` | `FUN_0112f6c9` | 11 | Write32(0x1247e38) = 0x1185d3c; non-stack general registers unchanged. | 0 | unchanged |
| `0x34f6d4` | `FUN_0112f6d4` | 11 | Write32(0x1247e48) = 0x1185d3c; non-stack general registers unchanged. | 0 | unchanged |
| `0x34f6df` | `FUN_0112f6df` | 11 | Write32(0x1247e58) = 0x1185d3c; non-stack general registers unchanged. | 0 | unchanged |
| `0x34f6f4` | `FUN_0112f6f4` | 11 | Write32(0x1247af8) = 0x1185dd4; non-stack general registers unchanged. | 0 | unchanged |
| `0x34f709` | `FUN_0112f709` | 11 | Write32(0x1248420) = 0x1185d3c; non-stack general registers unchanged. | 0 | unchanged |
| `0x34f714` | `FUN_0112f714` | 11 | Write32(0x1248430) = 0x1185d3c; non-stack general registers unchanged. | 0 | unchanged |
| `0x34f77c` | `FUN_0112f77c` | 11 | Write32(0x1248440) = 0x1185d3c; non-stack general registers unchanged. | 0 | unchanged |
| `0x34f787` | `FUN_0112f787` | 11 | Write32(0x1248450) = 0x1185d3c; non-stack general registers unchanged. | 0 | unchanged |
| `0x34f792` | `FUN_0112f792` | 11 | Write32(0x1248460) = 0x1185d3c; non-stack general registers unchanged. | 0 | unchanged |
| `0x34f79d` | `FUN_0112f79d` | 11 | Write32(0x1248470) = 0x1185d3c; non-stack general registers unchanged. | 0 | unchanged |
| `0x34f7a8` | `FUN_0112f7a8` | 11 | Write32(0x1248480) = 0x1185d3c; non-stack general registers unchanged. | 0 | unchanged |
| `0x34f7b3` | `FUN_0112f7b3` | 11 | Write32(0x1248490) = 0x1185d3c; non-stack general registers unchanged. | 0 | unchanged |
| `0x34f7be` | `FUN_0112f7be` | 11 | Write32(0x12484a0) = 0x1185d3c; non-stack general registers unchanged. | 0 | unchanged |
| `0x34f7c9` | `FUN_0112f7c9` | 11 | Write32(0x12484b0) = 0x1185d3c; non-stack general registers unchanged. | 0 | unchanged |
| `0x34f7d4` | `FUN_0112f7d4` | 11 | Write32(0x12484c0) = 0x1185d3c; non-stack general registers unchanged. | 0 | unchanged |
| `0x34f7df` | `FUN_0112f7df` | 11 | Write32(0x12484d0) = 0x1185d3c; non-stack general registers unchanged. | 0 | unchanged |
| `0x34f7ea` | `FUN_0112f7ea` | 11 | Write32(0x12484e0) = 0x1185d3c; non-stack general registers unchanged. | 0 | unchanged |
| `0x34f7f5` | `FUN_0112f7f5` | 11 | Write32(0x12484f0) = 0x1185d3c; non-stack general registers unchanged. | 0 | unchanged |
| `0x34f800` | `FUN_0112f800` | 11 | Write32(0x1248500) = 0x1185d3c; non-stack general registers unchanged. | 0 | unchanged |
| `0x34f80b` | `FUN_0112f80b` | 11 | Write32(0x1248510) = 0x1185d3c; non-stack general registers unchanged. | 0 | unchanged |
| `0x34f816` | `FUN_0112f816` | 11 | Write32(0x1248520) = 0x1185d3c; non-stack general registers unchanged. | 0 | unchanged |
| `0x34f821` | `FUN_0112f821` | 11 | Write32(0x1248530) = 0x1185d3c; non-stack general registers unchanged. | 0 | unchanged |
| `0x34f82c` | `FUN_0112f82c` | 11 | Write32(0x1248540) = 0x1185d3c; non-stack general registers unchanged. | 0 | unchanged |
| `0x34f837` | `FUN_0112f837` | 11 | Write32(0x1248550) = 0x1185d3c; non-stack general registers unchanged. | 0 | unchanged |
| `0x34f94b` | `FUN_0112f94b` | 11 | Write32(0x1247ed8) = 0x1185dd4; non-stack general registers unchanged. | 0 | unchanged |
| `0x34f956` | `FUN_0112f956` | 11 | Write32(0x12485a0) = 0x1185dd4; non-stack general registers unchanged. | 0 | unchanged |
| `0x34f99d` | `FUN_0112f99d` | 11 | Write32(0x12485a8) = 0x1185dd4; non-stack general registers unchanged. | 0 | unchanged |
| `0x34f9b2` | `FUN_0112f9b2` | 11 | Write32(0x12485b0) = 0x1185dd4; non-stack general registers unchanged. | 0 | unchanged |
| `0x34f9ef` | `FUN_0112f9ef` | 11 | Write32(0x12485b8) = 0x1185dd4; non-stack general registers unchanged. | 0 | unchanged |
| `0x34fa5e` | `FUN_0112fa5e` | 11 | Write32(0x12485c0) = 0x1185dd4; non-stack general registers unchanged. | 0 | unchanged |
| `0x34facf` | `FUN_0112facf` | 11 | Write32(0x1248604) = 0x1185dd4; non-stack general registers unchanged. | 0 | unchanged |
| `0x34fb48` | `FUN_0112fb48` | 1 | No body operation; non-stack general registers and flags unchanged. No return value is established. | 0 | unchanged |
| `0x34fb49` | `FUN_0112fb49` | 1 | No body operation; non-stack general registers and flags unchanged. No return value is established. | 0 | unchanged |
| `0x34fb4a` | `FUN_0112fb4a` | 1 | No body operation; non-stack general registers and flags unchanged. No return value is established. | 0 | unchanged |
| `0x34fd38` | `FUN_0112fd38` | 11 | Write32(0x1248634) = 0x1185dd4; non-stack general registers unchanged. | 0 | unchanged |
| `0x34fd6b` | `FUN_0112fd6b` | 11 | Write32(0x124863c) = 0x1185dd4; non-stack general registers unchanged. | 0 | unchanged |
| `0x34fe3e` | `FUN_0112fe3e` | 11 | Write32(0x1248648) = 0x1185dd4; non-stack general registers unchanged. | 0 | unchanged |
| `0x34ffd5` | `FUN_0112ffd5` | 11 | Write32(0x124a274) = 0x1185d3c; non-stack general registers unchanged. | 0 | unchanged |
| `0x34ffe0` | `FUN_0112ffe0` | 11 | Write32(0x124a284) = 0x1185d3c; non-stack general registers unchanged. | 0 | unchanged |
| `0x34ffeb` | `FUN_0112ffeb` | 11 | Write32(0x124a294) = 0x1185d3c; non-stack general registers unchanged. | 0 | unchanged |
| `0x34fff6` | `FUN_0112fff6` | 11 | Write32(0x124a2b0) = 0x1185dd4; non-stack general registers unchanged. | 0 | unchanged |
| `0x350015` | `FUN_01130015` | 11 | Write32(0x124a448) = 0x1185d3c; non-stack general registers unchanged. | 0 | unchanged |
| `0x350020` | `FUN_01130020` | 11 | Write32(0x124a458) = 0x1185d3c; non-stack general registers unchanged. | 0 | unchanged |
| `0x35003f` | `FUN_0113003f` | 11 | Write32(0x124a468) = 0x1185d3c; non-stack general registers unchanged. | 0 | unchanged |
| `0x35004a` | `FUN_0113004a` | 11 | Write32(0x124a478) = 0x1185d3c; non-stack general registers unchanged. | 0 | unchanged |
| `0x350094` | `FUN_01130094` | 11 | Write32(0x124a2a4) = 0x1185dd4; non-stack general registers unchanged. | 0 | unchanged |
| `0x35009f` | `FUN_0113009f` | 11 | Write32(0x124a4a0) = 0x1185d3c; non-stack general registers unchanged. | 0 | unchanged |
| `0x3500aa` | `FUN_011300aa` | 11 | Write32(0x124a4b0) = 0x1185d3c; non-stack general registers unchanged. | 0 | unchanged |
| `0x35012a` | `FUN_0113012a` | 11 | Write32(0x124a500) = 0x1185dd4; non-stack general registers unchanged. | 0 | unchanged |
| `0x35015d` | `FUN_0113015d` | 11 | Write32(0x124a510) = 0x1185dd4; non-stack general registers unchanged. | 0 | unchanged |
| `0x350168` | `FUN_01130168` | 11 | Write32(0x1256120) = 0x1185dd4; non-stack general registers unchanged. | 0 | unchanged |
| `0x350187` | `FUN_01130187` | 11 | Write32(0x1256130) = 0x1185dd4; non-stack general registers unchanged. | 0 | unchanged |
| `0x350192` | `FUN_01130192` | 11 | Write32(0x1256138) = 0x1185dd4; non-stack general registers unchanged. | 0 | unchanged |
| `0x35019d` | `FUN_0113019d` | 11 | Write32(0x1256b00) = 0x1185dd4; non-stack general registers unchanged. | 0 | unchanged |
| `0x3501a8` | `FUN_011301a8` | 11 | Write32(0x1256b08) = 0x1185dd4; non-stack general registers unchanged. | 0 | unchanged |
| `0x3501b3` | `FUN_011301b3` | 11 | Write32(0x1256c90) = 0x11ab69c; non-stack general registers unchanged. | 0 | unchanged |
| `0x3501be` | `FUN_011301be` | 11 | Write32(0x1256d50) = 0x1185dd4; non-stack general registers unchanged. | 0 | unchanged |
| `0x3501c9` | `FUN_011301c9` | 11 | Write32(0x1256f20) = 0x1185d3c; non-stack general registers unchanged. | 0 | unchanged |
| `0x3501d4` | `FUN_011301d4` | 11 | Write32(0x1256f30) = 0x1185d3c; non-stack general registers unchanged. | 0 | unchanged |
| `0x3501df` | `FUN_011301df` | 11 | Write32(0x1256f40) = 0x1185d3c; non-stack general registers unchanged. | 0 | unchanged |
| `0x3501fe` | `FUN_011301fe` | 11 | Write32(0x1256f50) = 0x1185dd4; non-stack general registers unchanged. | 0 | unchanged |
| `0x350209` | `FUN_01130209` | 11 | Write32(0x1256f58) = 0x1185d3c; non-stack general registers unchanged. | 0 | unchanged |
| `0x350214` | `FUN_01130214` | 11 | Write32(0x1256f68) = 0x1185d3c; non-stack general registers unchanged. | 0 | unchanged |
| `0x35021f` | `FUN_0113021f` | 11 | Write32(0x1256f78) = 0x1185d3c; non-stack general registers unchanged. | 0 | unchanged |
| `0x35022a` | `FUN_0113022a` | 11 | Write32(0x1256f88) = 0x1185d3c; non-stack general registers unchanged. | 0 | unchanged |
| `0x350271` | `FUN_01130271` | 11 | Write32(0x1256f98) = 0x1185dd4; non-stack general registers unchanged. | 0 | unchanged |
| `0x3502f4` | `FUN_011302f4` | 11 | Write32(0x1256fa0) = 0x1185dd4; non-stack general registers unchanged. | 0 | unchanged |
| `0x35054e` | `FUN_0113054e` | 11 | Write32(0x1257068) = 0x11b546c; non-stack general registers unchanged. | 0 | unchanged |
| `0x350559` | `FUN_01130559` | 11 | Write32(0x125706c) = 0x11b5400; non-stack general registers unchanged. | 0 | unchanged |
| `0x35060d` | `FUN_0113060d` | 11 | Write32(0x1257088) = 0x1185dd4; non-stack general registers unchanged. | 0 | unchanged |
| `0x350894` | `FUN_01130894` | 11 | Write32(0x12570a4) = 0x1185dd4; non-stack general registers unchanged. | 0 | unchanged |
| `0x350afc` | `FUN_01130afc` | 11 | Write32(0x1257134) = 0x1185dd4; non-stack general registers unchanged. | 0 | unchanged |
| `0x350c1e` | `FUN_01130c1e` | 11 | Write32(0x1257194) = 0x1185dd4; non-stack general registers unchanged. | 0 | unchanged |
| `0x350ff4` | `FUN_01130ff4` | 11 | Write32(0x12571b4) = 0x1185dd4; non-stack general registers unchanged. | 0 | unchanged |
| `0x35117e` | `FUN_0113117e` | 11 | Write32(0x16bb974) = 0x1185dd4; non-stack general registers unchanged. | 0 | unchanged |
| `0x3512d3` | `FUN_011312d3` | 11 | Write32(0x12571e4) = 0x1185dd4; non-stack general registers unchanged. | 0 | unchanged |
| `0x351454` | `FUN_01131454` | 11 | Write32(0x1257214) = 0x1185dd4; non-stack general registers unchanged. | 0 | unchanged |
| `0x3514f0` | `FUN_011314f0` | 11 | Write32(0x12573d0) = 0x1185d3c; non-stack general registers unchanged. | 0 | unchanged |
| `0x3514fb` | `FUN_011314fb` | 11 | Write32(0x12573e0) = 0x1185d3c; non-stack general registers unchanged. | 0 | unchanged |
| `0x351506` | `FUN_01131506` | 11 | Write32(0x12573f0) = 0x1185d3c; non-stack general registers unchanged. | 0 | unchanged |
| `0x351511` | `FUN_01131511` | 11 | Write32(0x1257400) = 0x1185d3c; non-stack general registers unchanged. | 0 | unchanged |
| `0x351691` | `FUN_01131691` | 11 | Write32(0x1257338) = 0x1185dd4; non-stack general registers unchanged. | 0 | unchanged |
| `0x3516fb` | `FUN_011316fb` | 1 | No body operation; non-stack general registers and flags unchanged. No return value is established. | 0 | unchanged |
| `0x351840` | `FUN_01131840` | 11 | Write32(0x125826c) = 0x11cc3dc; non-stack general registers unchanged. | 0 | unchanged |
| `0x351870` | `FUN_01131870` | 11 | Write32(0x12586b0) = 0x11cca78; non-stack general registers unchanged. | 0 | unchanged |
| `0x3523b0` | `FUN_011323b0` | 11 | Write32(0x12589e4) = 0x11cdd44; non-stack general registers unchanged. | 0 | unchanged |
| `0x3523c0` | `FUN_011323c0` | 1 | No body operation; non-stack general registers and flags unchanged. No return value is established. | 0 | unchanged |
| `0x3523d0` | `FUN_011323d0` | 11 | Write32(0x1258fb0) = 0x1185d3c; non-stack general registers unchanged. | 0 | unchanged |
| `0x3523e0` | `FUN_011323e0` | 11 | Write32(0x1258fc0) = 0x1185d3c; non-stack general registers unchanged. | 0 | unchanged |
| `0x3523f0` | `FUN_011323f0` | 11 | Write32(0x1258fd0) = 0x1185d3c; non-stack general registers unchanged. | 0 | unchanged |
| `0x352400` | `FUN_01132400` | 11 | Write32(0x1258fe0) = 0x1185d3c; non-stack general registers unchanged. | 0 | unchanged |
| `0x352410` | `FUN_01132410` | 11 | Write32(0x1258ff0) = 0x1185d3c; non-stack general registers unchanged. | 0 | unchanged |
| `0x352420` | `FUN_01132420` | 11 | Write32(0x12589f8) = 0x11cddd8; non-stack general registers unchanged. | 0 | unchanged |
| `0x35260e` | `FUN_0113260e` | 1 | No body operation; non-stack general registers and flags unchanged. No return value is established. | 0 | unchanged |
| `0x35260f` | `FUN_0113260f` | 1 | No body operation; non-stack general registers and flags unchanged. No return value is established. | 0 | unchanged |
| `0x35273a` | `FUN_0113273a` | 1 | No body operation; non-stack general registers and flags unchanged. No return value is established. | 0 | unchanged |
| `0x35273b` | `FUN_0113273b` | 1 | No body operation; non-stack general registers and flags unchanged. No return value is established. | 0 | unchanged |
| `0x352762` | `FUN_01132762` | 1 | No body operation; non-stack general registers and flags unchanged. No return value is established. | 0 | unchanged |
| `0x35278c` | `FUN_0113278c` | 1 | No body operation; non-stack general registers and flags unchanged. No return value is established. | 0 | unchanged |
| `0x35278d` | `FUN_0113278d` | 26 | In order: EAX := 0x1185d3c; then Write32(0x1259248) := EAX; then Write32(0x1259238) := EAX; then Write32(0x1259228) := EAX; then Write32(0x1259218) := EAX. | 0 | unchanged |
| `0x3527a7` | `FUN_011327a7` | 1 | No body operation; non-stack general registers and flags unchanged. No return value is established. | 0 | unchanged |
| `0x3527a8` | `FUN_011327a8` | 1 | No body operation; non-stack general registers and flags unchanged. No return value is established. | 0 | unchanged |
| `0x3527ec` | `FUN_011327ec` | 1 | No body operation; non-stack general registers and flags unchanged. No return value is established. | 0 | unchanged |
| `0x3527ed` | `FUN_011327ed` | 11 | Write32(0x1259258) = 0x1185d3c; non-stack general registers unchanged. | 0 | unchanged |
| `0x3527f8` | `FUN_011327f8` | 11 | Write32(0x1259268) = 0x1185d3c; non-stack general registers unchanged. | 0 | unchanged |
| `0x352803` | `FUN_01132803` | 11 | Write32(0x1259278) = 0x1185d3c; non-stack general registers unchanged. | 0 | unchanged |
| `0x35280e` | `FUN_0113280e` | 1 | No body operation; non-stack general registers and flags unchanged. No return value is established. | 0 | unchanged |
| `0x35280f` | `FUN_0113280f` | 1 | No body operation; non-stack general registers and flags unchanged. No return value is established. | 0 | unchanged |
| `0x352810` | `FUN_01132810` | 1 | No body operation; non-stack general registers and flags unchanged. No return value is established. | 0 | unchanged |
| `0x352811` | `FUN_01132811` | 1 | No body operation; non-stack general registers and flags unchanged. No return value is established. | 0 | unchanged |
| `0x352812` | `FUN_01132812` | 1 | No body operation; non-stack general registers and flags unchanged. No return value is established. | 0 | unchanged |
| `0x35281d` | `FUN_0113281d` | 1 | No body operation; non-stack general registers and flags unchanged. No return value is established. | 0 | unchanged |
| `0x352828` | `FUN_01132828` | 1 | No body operation; non-stack general registers and flags unchanged. No return value is established. | 0 | unchanged |
| `0x352833` | `FUN_01132833` | 1 | No body operation; non-stack general registers and flags unchanged. No return value is established. | 0 | unchanged |
| `0x352841` | `FUN_01132841` | 1 | No body operation; non-stack general registers and flags unchanged. No return value is established. | 0 | unchanged |
| `0x352879` | `FUN_01132879` | 1 | No body operation; non-stack general registers and flags unchanged. No return value is established. | 0 | unchanged |
| `0x35287a` | `FUN_0113287a` | 11 | Write32(0x1259288) = 0x11fc328; non-stack general registers unchanged. | 0 | unchanged |
| `0x352885` | `FUN_01132885` | 1 | No body operation; non-stack general registers and flags unchanged. No return value is established. | 0 | unchanged |
| `0x352904` | `FUN_01132904` | 11 | Write32(0x12592f0) = 0x1185d3c; non-stack general registers unchanged. | 0 | unchanged |
| `0x35290f` | `FUN_0113290f` | 11 | Write32(0x1259300) = 0x1185d3c; non-stack general registers unchanged. | 0 | unchanged |
| `0x35291a` | `FUN_0113291a` | 11 | Write32(0x1259310) = 0x1185d3c; non-stack general registers unchanged. | 0 | unchanged |
| `0x352925` | `FUN_01132925` | 11 | Write32(0x1259320) = 0x1185d3c; non-stack general registers unchanged. | 0 | unchanged |
| `0x352930` | `FUN_01132930` | 11 | Write32(0x1259330) = 0x1185d3c; non-stack general registers unchanged. | 0 | unchanged |
| `0x35293b` | `FUN_0113293b` | 11 | Write32(0x1259340) = 0x1185d3c; non-stack general registers unchanged. | 0 | unchanged |
| `0x352946` | `FUN_01132946` | 11 | Write32(0x1259390) = 0x11fcda8; non-stack general registers unchanged. | 0 | unchanged |
| `0x352951` | `FUN_01132951` | 1 | No body operation; non-stack general registers and flags unchanged. No return value is established. | 0 | unchanged |
| `0x352952` | `FUN_01132952` | 11 | Write32(0x123c000) = 0x11351a4; non-stack general registers unchanged. | 0 | unchanged |

The retained JSON at `_BZ_REA/evidence/deep/coverage/leaf-contracts.json` also records exact body
bytes, per-body hashes, disassembly, capture/inventory identity and the generator hash.
Regenerate with `python tools/leaf_contracts.py`; verify with `python tools/verify_leaf_contracts.py`.
