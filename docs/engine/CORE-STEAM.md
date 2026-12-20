# Steam module contracts: achievements, invites, GOG authorisation and Workshop

The [coverage ledger](COVERAGE.md) attributes a procedure to `steam` when one of its instructions
references a `steam` `__FILE__` string. The module has
**14 procedures / 3,114 bytes**.
This page contracts **all 14 / 3,114 bytes** of
them, so the module closes at its binding lower bound with `0` procedures left.

Capture SHA-256 `b3f07e6ca3d6a53f2dcdb2b2b2d9875d75cc3c30e25a36e921e78d23d06ee2c7`. Inventory SHA-256 `c494a0813354b9ce6f395b547fa3330c2934e6f5eb6dea7059c7a2e2e7e5023e`.
Byte map SHA-256 `d6e8475c546e207458f0dbdf36df7f037be94717225837121b3c3bd7ad919a42`.

Each entry is one inventory procedure, read from the file-backed part of its section, decoded in full
and hashed. Nothing is executed; a purpose the bytes do not establish is stated as unestablished.

## Scope by source file

| source file (measured binding) | procedures | bytes |
|---|---|---|
| achievementssteam.cpp | 2 | 226 |
| netfriendsgog.cpp | 2 | 283 |
| netfriendssteam.cpp | 2 | 334 |
| platformgog.cpp | 3 | 381 |
| workshop.cpp | 4 | 1,181 |
| workshopsteam.cpp | 1 | 709 |

## State shared between bodies

| global | bodies | procedure |
|---|---|---|
| `0x1133d5c` | 3 | `0x206925`, `0x208555`, `0x20b80a` |
| `0xb6746ab` | 3 | `0x208a43`, `0x208aa9`, `0x208b31` |
| `0x113390c` | 2 | `0x207792`, `0x20849d` |
| `0x123c034` | 2 | `0x208b31`, `0x20b80a` |

## Contracts

### achievementssteam.cpp

#### `0x206925` — store_achievement_attempt (132 bytes)

Inventory name `FUN_00fe6925`; body SHA-256 `db9e99aa812d5c39c1d133d9d8c21740869634f588143a6259f661ff5539bfdf`;
40 decoded instructions over 132 bytes;
1 direct and 3 indirect call sites.

No direct `call` to this entry was found; its reach is not established.

Stores one Steam achievement. The Steam interface pointer is read from `0x1133d5c`, the
achievement name arrives as the single stack argument (`ret 4`), and the attempt is logged as
`Attempting to Store Achievement for Steam : %s` before the call at `0x32d6a8`. `0x12594e8` is
the only other global it touches.

Direct call edges:

| site | target | inventory name | already documented by |
|---|---|---|---|
| `0x20699b` | `0x32d6a8` | FUN_0110d6a8 | [LOG-LINE-SINK-0x32d6a8.md](LOG-LINE-SINK-0x32d6a8.md) |

Referenced strings (exact):

- `Fri Jul  6 11:55:38 2018` at `0x1185e58`
- `e:\bigboat\bz2\source\steam\achievementssteam.cpp` at `0x11bb50c`
- `Attempting to Store Achievement for Steam : %s` at `0x11bb5dc`

#### `0x2069a9` — store_achievement_success (94 bytes)

Inventory name `FUN_00fe69a9`; body SHA-256 `b58e256ba56f74ed5dbfd86f0405c7739021fe6a986defc95f17f401d7df158b`;
22 decoded instructions over 94 bytes;
1 direct and 0 indirect call sites.

No direct `call` to this entry was found; its reach is not established.

The success half of the achievement pair: it logs
`Successfully Stored Achievement for Steam : %s`, reads the achievement record through
`[ecx + 0x18]`, and returns with `ret 4`.

Direct call edges:

| site | target | inventory name | already documented by |
|---|---|---|---|
| `0x2069fb` | `0x32d6a8` | FUN_0110d6a8 | [LOG-LINE-SINK-0x32d6a8.md](LOG-LINE-SINK-0x32d6a8.md) |

Referenced strings (exact):

- `Fri Jul  6 11:55:38 2018` at `0x1185e58`
- `e:\bigboat\bz2\source\steam\achievementssteam.cpp` at `0x11bb50c`
- `Successfully Stored Achievement for Steam : %s` at `0x11bb5ac`

### netfriendsgog.cpp

#### `0x207792` — gog_accept_invite (108 bytes)

Inventory name `FUN_00fe7792`; body SHA-256 `8931f2b65fdbabcae4acb9326c971597411d5f202badd5a5524364b45ff540a1`;
27 decoded instructions over 108 bytes;
2 direct and 1 indirect call sites.

No direct `call` to this entry was found; its reach is not established.

The GOG invite acceptance path. It logs `Received Accepted Invite Request '%s'`, then appends
`-connect-mp ` to build a command line, and returns with `ret 0xc` (three arguments). The GOG
interface pointer is `0x113390c` and the hand-off goes through `0x207370`. No direct caller is
recorded.

Direct call edges:

| site | target | inventory name | already documented by |
|---|---|---|---|
| `0x2077e8` | `0x32d6a8` | FUN_0110d6a8 | [LOG-LINE-SINK-0x32d6a8.md](LOG-LINE-SINK-0x32d6a8.md) |
| `0x2077f4` | `0x207370` | FUN_00fe7370 | [T-506-0x207370-FUN_00fe7370.md](T-506-0x207370-FUN_00fe7370.md) |

Referenced strings (exact):

- `Fri Jul  6 11:55:38 2018` at `0x1185e58`
- `-connect-mp ` at `0x11b1da8`
- `e:\bigboat\bz2\source\steam\netfriendsgog.cpp` at `0x11bb718`
- `Received Accepted Invite Request '%s'` at `0x11bb8b0`

#### `0x207b0a` — gog_send_invite (175 bytes)

Inventory name `FUN_00fe7b0a`; body SHA-256 `0f96587111bd479cace2a331f0f8122d6dc77c67d2d3b8c0d785cef644c13a40`;
42 decoded instructions over 175 bytes;
8 direct and 1 indirect call sites.

Direct callers: `0x207cdc` (inside `0x207ccc`).

The GOG invite sender. It formats the invite (`Inviting player with string : %s`), allocates a
240-byte (`0xf0`) buffer, and calls the send helper `0x207f01` twice with `0x207134` for the
party state. The single recorded caller is a site inside `0x207ccc`.

Direct call edges:

| site | target | inventory name | already documented by |
|---|---|---|---|
| `0x207b14` | `0x73a97` | __EH_prolog3_catch_GS | — |
| `0x207b1f` | `0x1d0094` | FUN_00fb0094 | [T-242-0x1d0094-FUN_00fb0094.md](T-242-0x1d0094-FUN_00fb0094.md) |
| `0x207b6d` | `0x32d6a8` | FUN_0110d6a8 | [LOG-LINE-SINK-0x32d6a8.md](LOG-LINE-SINK-0x32d6a8.md) |
| `0x207b79` | `0x207f01` | FUN_00fe7f01 | [T-507-0x207f01-FUN_00fe7f01.md](T-507-0x207f01-FUN_00fe7f01.md) |
| `0x207b82` | `0x207f01` | FUN_00fe7f01 | [T-507-0x207f01-FUN_00fe7f01.md](T-507-0x207f01-FUN_00fe7f01.md) |
| `0x207b9a` | `0x207134` | FUN_00fe7134 | [T-629-0x207134-FUN_00fe7134.md](T-629-0x207134-FUN_00fe7134.md) |
| `0x207bac` | `0x120ed` | FUN_00df20ed | [STRING-STORAGE-RESET-0x120ed.md](STRING-STORAGE-RESET-0x120ed.md) |
| `0x207bb1` | `0x739e4` | FUN_00e539e4 | [T-479-0x739e4-FUN_00e539e4.md](T-479-0x739e4-FUN_00e539e4.md) |

Referenced strings (exact):

- `Fri Jul  6 11:55:38 2018` at `0x1185e58`
- `e:\bigboat\bz2\source\steam\netfriendsgog.cpp` at `0x11bb718`
- `Inviting player with string : %s` at `0x11bb7d8`

### netfriendssteam.cpp

#### `0x20849d` — steam_accept_invite (113 bytes)

Inventory name `FUN_00fe849d`; body SHA-256 `9d4f1338913461772d0152383d286bded7ed0aa7f27e2a9de0aa822d600610c9`;
30 decoded instructions over 113 bytes;
2 direct and 1 indirect call sites.

No direct `call` to this entry was found; its reach is not established.

The Steam twin of the invite path: the same `-connect-mp ` prefix, the same
`Received Accepted Invite Request '%s'` log, and the same hand-off to `0x207370`; it returns
with `ret 4`. The Steam interface pointer is `0x113390c`.

Direct call edges:

| site | target | inventory name | already documented by |
|---|---|---|---|
| `0x2084f7` | `0x32d6a8` | FUN_0110d6a8 | [LOG-LINE-SINK-0x32d6a8.md](LOG-LINE-SINK-0x32d6a8.md) |
| `0x208503` | `0x207370` | FUN_00fe7370 | [T-506-0x207370-FUN_00fe7370.md](T-506-0x207370-FUN_00fe7370.md) |

Referenced strings (exact):

- `Fri Jul  6 11:55:38 2018` at `0x1185e58`
- `-connect-mp ` at `0x11b1da8`
- `Received Accepted Invite Request '%s'` at `0x11bb8b0`
- `e:\bigboat\bz2\source\steam\netfriendssteam.cpp` at `0x11bb9bc`

#### `0x208555` — steam_local_player_identity (221 bytes)

Inventory name `FUN_00fe8555`; body SHA-256 `504ed12d70ecefcc803f42b14562315977a5204c6cd0c66da41449b3fa0f38c3`;
66 decoded instructions over 221 bytes;
6 direct and 4 indirect call sites.

Direct callers: `0x2088f3` (inside `0x208839`).

Resolves the local player's Steam identity: it logs `Local Player is UID %s, Name %s`,
allocates a 60-byte (`0x3c`) frame, and reads the Steam interface from `0x1133d5c` with the
user record at `0x12594e8`.
`0x2072b0` provides the identity and `0x120ed` formats the two strings; the single recorded
caller is a site inside `0x208839`.

Direct call edges:

| site | target | inventory name | already documented by |
|---|---|---|---|
| `0x20855c` | `0x739f5` | __EH_prolog3 | — |
| `0x2085ef` | `0x2072b0` | FUN_00fe72b0 | [T-176-0x2072b0-FUN_00fe72b0.md](T-176-0x2072b0-FUN_00fe72b0.md) |
| `0x208614` | `0x32d6a8` | FUN_0110d6a8 | [LOG-LINE-SINK-0x32d6a8.md](LOG-LINE-SINK-0x32d6a8.md) |
| `0x20861f` | `0x120ed` | FUN_00df20ed | [STRING-STORAGE-RESET-0x120ed.md](STRING-STORAGE-RESET-0x120ed.md) |
| `0x208627` | `0x120ed` | FUN_00df20ed | [STRING-STORAGE-RESET-0x120ed.md](STRING-STORAGE-RESET-0x120ed.md) |
| `0x20862c` | `0x739be` | __EH_epilog3 | — |

Referenced strings (exact):

- `Fri Jul  6 11:55:38 2018` at `0x1185e58`
- `Local Player is UID %s, Name %s` at `0x11bb748`
- `e:\bigboat\bz2\source\steam\netfriendssteam.cpp` at `0x11bb9bc`

### platformgog.cpp

#### `0x208a43` — gog_authorisation_lost (102 bytes)

Inventory name `FUN_00fe8a43`; body SHA-256 `4a95e6d1ac4828e1e746386a3be916a4302a704f5fbbf45290f50895d179a38f`;
24 decoded instructions over 102 bytes;
2 direct and 1 indirect call sites.

No direct `call` to this entry was found; its reach is not established.

GOG run-authorisation loss. It clears the authorisation byte `0xb6746ab`, logs
`Lost run authorization from GoG, attempting to sign back in`, and re-enters the sign-in
routine at `0x207695`. This file's build stamp is `Fri Jul 27 09:01:51 2018`.

1 jump(s) leave the body's span to reach shared code.

Direct call edges:

| site | target | inventory name | already documented by |
|---|---|---|---|
| `0x208a4d` | `0x207695` | FUN_00fe7695 | [T-164-0x207695-FUN_00fe7695.md](T-164-0x207695-FUN_00fe7695.md) |
| `0x208a92` | `0x32d6a8` | FUN_0110d6a8 | [LOG-LINE-SINK-0x32d6a8.md](LOG-LINE-SINK-0x32d6a8.md) |

Referenced strings (exact):

- `e:\bigboat\bz2\source\steam\platformgog.cpp` at `0x11bbc34`
- `Fri Jul 27 09:01:51 2018` at `0x11bbcc0`
- `Lost run authorization from GoG, attempting to sign back in` at `0x11bbda0`

#### `0x208aa9` — gog_authorisation_failed (136 bytes)

Inventory name `FUN_00fe8aa9`; body SHA-256 `a5f8d3d457b916e17c761b393e5d0d4a557a753e0f74bc5f3561ee1e70a9c584`;
35 decoded instructions over 136 bytes;
1 direct and 0 indirect call sites.

No direct `call` to this entry was found; its reach is not established.

The GOG authorisation failure reporter. It prints either
`Failed to authorize running gog (%d), MP will not be available until game is restarted` or
the retrying variant that names a delay, and `0x7530` (30,000) is the millisecond constant
behind that retry.
It clears `0xb6746ab` so the next attempt starts unauthorised, and `ret 4` cleans the result
argument.

Direct call edges:

| site | target | inventory name | already documented by |
|---|---|---|---|
| `0x208b24` | `0x32d6a8` | FUN_0110d6a8 | [LOG-LINE-SINK-0x32d6a8.md](LOG-LINE-SINK-0x32d6a8.md) |

Referenced strings (exact):

- `e:\bigboat\bz2\source\steam\platformgog.cpp` at `0x11bbc34`
- `Fri Jul 27 09:01:51 2018` at `0x11bbcc0`
- `Failed to authorize running gog (%d), MP will not be available until game is restarted` at `0x11bbce0`
- `Failed to authorize running gog (%d), MP will not be available until corrected, retrying in 30 seconds` at `0x11bbd38`

#### `0x208b31` — gog_authorisation_granted (143 bytes)

Inventory name `FUN_00fe8b31`; body SHA-256 `3a1b3d13cdca9b8d4ec2b28480e9c6df98341c12231faa71c6a6ca71f98f7423`;
37 decoded instructions over 143 bytes;
5 direct and 3 indirect call sites.

No direct `call` to this entry was found; its reach is not established.

GOG authorisation success. It logs `Authorized game with gog, MP will now be available`, then
re-runs the multiplayer setup through `0x208cb6`, `0x205995` and `0x207695`; the authorisation
byte `0xb6746ab` is the shared state.
A 12-byte (`0xc`) frame with the cookie `0x123c034` guards the call chain.

Direct call edges:

| site | target | inventory name | already documented by |
|---|---|---|---|
| `0x208b4c` | `0x208cb6` | FUN_00fe8cb6 | [T-640-0x208cb6-FUN_00fe8cb6.md](T-640-0x208cb6-FUN_00fe8cb6.md) |
| `0x208b95` | `0x32d6a8` | FUN_0110d6a8 | [LOG-LINE-SINK-0x32d6a8.md](LOG-LINE-SINK-0x32d6a8.md) |
| `0x208b9c` | `0x205995` | FUN_00fe5995 | [T-226-0x205995-FUN_00fe5995.md](T-226-0x205995-FUN_00fe5995.md) |
| `0x208ba8` | `0x207695` | FUN_00fe7695 | [T-164-0x207695-FUN_00fe7695.md](T-164-0x207695-FUN_00fe7695.md) |
| `0x208bb9` | `0x72e4c` | __security_check_cookie | [SECURITY-CHECK-COOKIE-0x72e4c.md](SECURITY-CHECK-COOKIE-0x72e4c.md) |

Referenced strings (exact):

- `e:\bigboat\bz2\source\steam\platformgog.cpp` at `0x11bbc34`
- `Authorized game with gog, MP will now be available` at `0x11bbc8c`
- `Fri Jul 27 09:01:51 2018` at `0x11bbcc0`

### workshop.cpp

#### `0x208f96` — open_multi_download_dialog (283 bytes)

Inventory name `FUN_00fe8f96`; body SHA-256 `b5ca22dd920a59539ff9681312fbdb56c817195a598b9eda5491602bbaed3668`;
77 decoded instructions over 283 bytes;
8 direct and 1 indirect call sites.

Direct callers: `0x20ac61` (inside `0x20ab8c`), `0x20bee1`, `0x20c29b`, `0x20c569`.

The multi-download dialog opener. It resolves the control `|MultiDownloadDialog` and the
button `RESTART`, then hands the dialog to `0x178c0` twice with `0x31698b` for the shell
state.
The body never returns: its last instruction is `int3`, so the recorded path ends in a trap.
Four call sites reach it, inside `0x20ab8c` and three callers with no named owner.

Final instruction `int3` traps instead of returning.

Direct call edges:

| site | target | inventory name | already documented by |
|---|---|---|---|
| `0x208fc6` | `0x178c0` | operator= | — |
| `0x20900f` | `0x32d6a8` | FUN_0110d6a8 | [LOG-LINE-SINK-0x32d6a8.md](LOG-LINE-SINK-0x32d6a8.md) |
| `0x20901c` | `0x120ed` | FUN_00df20ed | [STRING-STORAGE-RESET-0x120ed.md](STRING-STORAGE-RESET-0x120ed.md) |
| `0x20906a` | `0x32d6a8` | FUN_0110d6a8 | [LOG-LINE-SINK-0x32d6a8.md](LOG-LINE-SINK-0x32d6a8.md) |
| `0x20907f` | `0x178c0` | operator= | — |
| `0x209089` | `0x31698b` | FUN_010f698b | [T-172-0x31698b-FUN_010f698b.md](T-172-0x31698b-FUN_010f698b.md) |
| `0x20909c` | `0x725d6` | FUN_00e525d6 | [T-321-0x725d6-FUN_00e525d6.md](T-321-0x725d6-FUN_00e525d6.md) |
| `0x2090ab` | `0x323e6` | FUN_00e123e6 | — |

Referenced strings (exact):

- `RESTART` at `0x1194344`
- `Sun May  5 18:51:57 2019` at `0x11bbea0`
- `e:\bigboat\bz2\source\steam\workshop.cpp` at `0x11bbebc`
- `|MultiDownloadDialog` at `0x11bc098`

#### `0x209174` — reconcile_launch_ini_addons (557 bytes)

Inventory name `FUN_00fe9174`; body SHA-256 `55e0fc50302f9291e4dfbfff4ee530202c017039d7034e3c6e0f6ad270cdf252`;
137 decoded instructions over 557 bytes;
22 direct and 2 indirect call sites.

Direct callers: `0x209c92` (inside `0x209abe`).

The launch.ini addon reconciler. It prints `Addon active mod : ` per active entry and prunes
stale ones with `addon mod from launch.ini not found in parsed workshop list, removing %s`,
tagging the record at line `0x1e3`.
The workshop state it reads is `0x16bb548` and `0x16bb54c`, and the body ends in a tail jump
The workshop state it reads is `0x16bb548` and `0x16bb54c`, and the body ends with an
internal `jmp 0xfe926b` inside its own span rather than a `ret`. Its single recorded caller is
a site inside `0x209abe`.

Direct call edges:

| site | target | inventory name | already documented by |
|---|---|---|---|
| `0x20917e` | `0x73a29` | __EH_prolog3_GS | — |
| `0x209192` | `0x16406` | FUN_00df6406 | [T-165-0x16406-FUN_00df6406.md](T-165-0x16406-FUN_00df6406.md) |
| `0x20919a` | `0x209d61` | FUN_00fe9d61 | [T-164-0x209d61-FUN_00fe9d61.md](T-164-0x209d61-FUN_00fe9d61.md) |
| `0x2091c8` | `0x20a096` | FUN_00fea096 | [T-157-0x20a096-FUN_00fea096.md](T-157-0x20a096-FUN_00fea096.md) |
| `0x2091d6` | `0x18787` | FUN_00df8787 | [T-291-0x18787-FUN_00df8787.md](T-291-0x18787-FUN_00df8787.md) |
| `0x2091f3` | `0x22ac8` | FUN_00e02ac8 | [T-486-0x22ac8-FUN_00e02ac8.md](T-486-0x22ac8-FUN_00e02ac8.md) |
| `0x20924f` | `0x32d6a8` | FUN_0110d6a8 | [LOG-LINE-SINK-0x32d6a8.md](LOG-LINE-SINK-0x32d6a8.md) |
| `0x209262` | `0x17866` | FUN_00df7866 | [T-291-0x17866-FUN_00df7866.md](T-291-0x17866-FUN_00df7866.md) |
| `0x209280` | `0x2090b1` | FUN_00fe90b1 | [T-157-0x2090b1-FUN_00fe90b1.md](T-157-0x2090b1-FUN_00fe90b1.md) |
| `0x209288` | `0x18787` | FUN_00df8787 | [T-291-0x18787-FUN_00df8787.md](T-291-0x18787-FUN_00df8787.md) |
| `0x209290` | `0x120ed` | FUN_00df20ed | [STRING-STORAGE-RESET-0x120ed.md](STRING-STORAGE-RESET-0x120ed.md) |
| `0x209295` | `0x739d3` | FUN_00e539d3 | [T-375-0x739d3-FUN_00e539d3.md](T-375-0x739d3-FUN_00e539d3.md) |
| `0x2092ab` | `0x7458d` | memset | — |
| `0x2092b7` | `0x15779` | FUN_00df5779 | [T-165-0x15779-FUN_00df5779.md](T-165-0x15779-FUN_00df5779.md) |
| `0x2092cb` | `0x15d77` | FUN_00df5d77 | — |
| `0x2092e4` | `0x15fc1` | FUN_00df5fc1 | [T-335-0x15fc1-FUN_00df5fc1.md](T-335-0x15fc1-FUN_00df5fc1.md) |
| `0x20932e` | `0x15ccc` | FUN_00df5ccc | [T-165-0x15ccc-FUN_00df5ccc.md](T-165-0x15ccc-FUN_00df5ccc.md) |
| `0x209351` | `0x32d6a8` | FUN_0110d6a8 | [LOG-LINE-SINK-0x32d6a8.md](LOG-LINE-SINK-0x32d6a8.md) |
| `0x209362` | `0x120ed` | FUN_00df20ed | [STRING-STORAGE-RESET-0x120ed.md](STRING-STORAGE-RESET-0x120ed.md) |
| `0x20936d` | `0x322ea` | FUN_00e122ea | [T-329-0x322ea-FUN_00e122ea.md](T-329-0x322ea-FUN_00e122ea.md) |
| `0x20937f` | `0x32290` | FUN_00e12290 | [T-329-0x32290-FUN_00e12290.md](T-329-0x32290-FUN_00e12290.md) |
| `0x20938b` | `0x15749` | FUN_00df5749 | [T-273-0x15749-FUN_00df5749.md](T-273-0x15749-FUN_00df5749.md) |

Referenced strings (exact):

- `Addon active mod : ` at `0x11bbe7c`
- `Sun May  5 18:51:57 2019` at `0x11bbea0`
- `e:\bigboat\bz2\source\steam\workshop.cpp` at `0x11bbebc`
- `addon mod from launch.ini not found in parsed workshop list, removing %s` at `0x11bbee8`

#### `0x20ab8c` — download_mods_entry (238 bytes)

Inventory name `FUN_00feab8c`; body SHA-256 `af3ea7f2813a2bb28d67769d8563d530822093108f8abce2147241d4bca585df`;
68 decoded instructions over 238 bytes;
9 direct and 1 indirect call sites.

Direct callers: `0x1211e9`, `0x1cd3f3` (inside `0x1cce1e`), `0x1ce0dc` (inside `0x1ce0c3`), `0x1d405e` (inside `0x1d3a62`).

The `downloadMods :` entry point. It allocates a 40-byte (`0x28`) frame, walks the pending
list through `0x16338` and `0x229fa`, and forwards to the dialog at `0x208f96`.
`ret 4` cleans one argument and four call sites reach it, inside `0x1cce1e`, `0x1ce0c3` and
`0x1d3a62`.

Direct call edges:

| site | target | inventory name | already documented by |
|---|---|---|---|
| `0x20ab93` | `0x73a29` | __EH_prolog3_GS | — |
| `0x20aba5` | `0x16406` | FUN_00df6406 | [T-165-0x16406-FUN_00df6406.md](T-165-0x16406-FUN_00df6406.md) |
| `0x20abd0` | `0x16338` | FUN_00df6338 | [T-467-0x16338-FUN_00df6338.md](T-467-0x16338-FUN_00df6338.md) |
| `0x20abea` | `0x16338` | FUN_00df6338 | [T-467-0x16338-FUN_00df6338.md](T-467-0x16338-FUN_00df6338.md) |
| `0x20abf2` | `0x229fa` | FUN_00e029fa | [T-335-0x229fa-FUN_00e029fa.md](T-335-0x229fa-FUN_00e029fa.md) |
| `0x20ac57` | `0x32d6a8` | FUN_0110d6a8 | [LOG-LINE-SINK-0x32d6a8.md](LOG-LINE-SINK-0x32d6a8.md) |
| `0x20ac61` | `0x208f96` | FUN_00fe8f96 | — |
| `0x20ac6b` | `0x120ed` | FUN_00df20ed | [STRING-STORAGE-RESET-0x120ed.md](STRING-STORAGE-RESET-0x120ed.md) |
| `0x20ac72` | `0x739d3` | FUN_00e539d3 | [T-375-0x739d3-FUN_00e539d3.md](T-375-0x739d3-FUN_00e539d3.md) |

Referenced strings (exact):

- `Sun May  5 18:51:57 2019` at `0x11bbea0`
- `e:\bigboat\bz2\source\steam\workshop.cpp` at `0x11bbebc`
- `downloadMods :` at `0x11bbff0`

#### `0x20acfd` — multi_download_dialog_parent (103 bytes)

Inventory name `FUN_00feacfd`; body SHA-256 `3aa370cf93a311cccf719368e5bf9cddba8b202b38cde69bb9290b7e22999819`;
23 decoded instructions over 103 bytes;
4 direct and 0 indirect call sites.

Direct callers: `0x1205fe`.

A small dialog helper: it loads the `|MultiDownloadDialog` control, passes the parent at
`[esi + 0x50]`, and calls `0xe029d5` with `0x178c0` for the page object. Line `0x420` tags the
log record and `ret` closes it.

Direct call edges:

| site | target | inventory name | already documented by |
|---|---|---|---|
| `0x20ad03` | `0x229d5` | FUN_00e029d5 | [T-331-0x229d5-FUN_00e029d5.md](T-331-0x229d5-FUN_00e029d5.md) |
| `0x20ad13` | `0x178c0` | operator= | — |
| `0x20ad1d` | `0x31698b` | FUN_010f698b | [T-172-0x31698b-FUN_010f698b.md](T-172-0x31698b-FUN_010f698b.md) |
| `0x20ad5b` | `0x32d6a8` | FUN_0110d6a8 | [LOG-LINE-SINK-0x32d6a8.md](LOG-LINE-SINK-0x32d6a8.md) |

Referenced strings (exact):

- `Sun May  5 18:51:57 2019` at `0x11bbea0`
- `e:\bigboat\bz2\source\steam\workshop.cpp` at `0x11bbebc`
- `|MultiDownloadDialog` at `0x11bc098`

### workshopsteam.cpp

#### `0x20b80a` — workshop_download_path (709 bytes)

Inventory name `FUN_00feb80a`; body SHA-256 `db95c69b199108373f6e3e3773097ebf716c5eee1b6700d8a6b780b5b88b6381`;
172 decoded instructions over 709 bytes;
20 direct and 10 indirect call sites.

No direct `call` to this entry was found; its reach is not established.

The Steam Workshop download resolver. It reads `downloadWorkshopPath` and `config`, builds the
content root from a path literal that names the game's Steam app id `624970`, and returns with
`ret 4`.
The Steam interface pointer is `0x1133d5c`, and `0x11339e0`, `0x11339ec`, `0x1133a10` and
`0x113394c` are the four other interface slots it calls through. No direct caller is recorded.

Direct call edges:

| site | target | inventory name | already documented by |
|---|---|---|---|
| `0x20b820` | `0x74530` | __alloca_probe | — |
| `0x20b8e5` | `0x16406` | FUN_00df6406 | [T-165-0x16406-FUN_00df6406.md](T-165-0x16406-FUN_00df6406.md) |
| `0x20b8fa` | `0x15f85` | FUN_00df5f85 | [T-540-0x15f85-FUN_00df5f85.md](T-540-0x15f85-FUN_00df5f85.md) |
| `0x20b905` | `0x120ed` | FUN_00df20ed | [STRING-STORAGE-RESET-0x120ed.md](STRING-STORAGE-RESET-0x120ed.md) |
| `0x20b964` | `0x25c2a` | FUN_00e05c2a | [T-311-0x25c2a-FUN_00e05c2a.md](T-311-0x25c2a-FUN_00e05c2a.md) |
| `0x20b97b` | `0x18738` | FUN_00df8738 | [T-482-0x18738-FUN_00df8738.md](T-482-0x18738-FUN_00df8738.md) |
| `0x20b999` | `0x274df` | FUN_00e074df | [T-333-0x274df-FUN_00e074df.md](T-333-0x274df-FUN_00e074df.md) |
| `0x20b9b9` | `0x25d10` | FUN_00e05d10 | [T-328-0x25d10-FUN_00e05d10.md](T-328-0x25d10-FUN_00e05d10.md) |
| `0x20b9d5` | `0x324bb` | FUN_00e124bb | [T-244-0x324bb-FUN_00e124bb.md](T-244-0x324bb-FUN_00e124bb.md) |
| `0x20b9e1` | `0x16406` | FUN_00df6406 | [T-165-0x16406-FUN_00df6406.md](T-165-0x16406-FUN_00df6406.md) |
| `0x20b9f1` | `0x18a7d` | FUN_00df8a7d | [T-338-0x18a7d-FUN_00df8a7d.md](T-338-0x18a7d-FUN_00df8a7d.md) |
| `0x20ba03` | `0x1201c` | basic_string<char,std::char_traits<char>,std::allocator<char>_> | [T-335-0x1201c-basic_string_char_std__char_traits_char__std__allocator_char___.md](T-335-0x1201c-basic_string_char_std__char_traits_char__std__allocator_char___.md) |
| `0x20ba18` | `0x16406` | FUN_00df6406 | [T-165-0x16406-FUN_00df6406.md](T-165-0x16406-FUN_00df6406.md) |
| `0x20ba6f` | `0x32d6a8` | FUN_0110d6a8 | [LOG-LINE-SINK-0x32d6a8.md](LOG-LINE-SINK-0x32d6a8.md) |
| `0x20ba80` | `0x1201c` | basic_string<char,std::char_traits<char>,std::allocator<char>_> | [T-335-0x1201c-basic_string_char_std__char_traits_char__std__allocator_char___.md](T-335-0x1201c-basic_string_char_std__char_traits_char__std__allocator_char___.md) |
| `0x20ba8b` | `0x120ed` | FUN_00df20ed | [STRING-STORAGE-RESET-0x120ed.md](STRING-STORAGE-RESET-0x120ed.md) |
| `0x20ba96` | `0x120ed` | FUN_00df20ed | [STRING-STORAGE-RESET-0x120ed.md](STRING-STORAGE-RESET-0x120ed.md) |
| `0x20baa1` | `0xb2b8` | FID_conflict:_Tidy_deallocate | [CONTAINER-STRING16-TIDY-0xb2b8.md](CONTAINER-STRING16-TIDY-0xb2b8.md) |
| `0x20baac` | `0x25c82` | FUN_00e05c82 | [T-208-0x25c82-FUN_00e05c82.md](T-208-0x25c82-FUN_00e05c82.md) |
| `0x20bac6` | `0x72e4c` | __security_check_cookie | [SECURITY-CHECK-COOKIE-0x72e4c.md](SECURITY-CHECK-COOKIE-0x72e4c.md) |

Referenced strings (exact):

- `config` at `0x11bbe04`
- `e:\bigboat\bz2\source\steam\workshopsteam.cpp` at `0x11bc2d4`
- `Sun May  5 20:20:55 2019` at `0x11bc328`
- `downloadWorkshopPath` at `0x11bc344`
- `..\..\workshop\content\624970\` at `0x11bc5c0`

## Limits

- Module binding is a lower bound: platform code without a steam __FILE__ reference is outside this scope.
- The module closes at fourteen procedures; Steamworks call identities are read from interface slots, not from named imports.
- GOG is contracted here because its files live under the steam module path; the two platforms share the invite flow.
- No body was executed; the invite command line, authorisation byte and Workshop path are static readings.

<!-- procedure-contracts:0x206925 0x2069a9 0x207792 0x207b0a 0x20849d 0x208555 0x208a43 0x208aa9 0x208b31 0x208f96 0x209174 0x20ab8c 0x20acfd 0x20b80a -->
