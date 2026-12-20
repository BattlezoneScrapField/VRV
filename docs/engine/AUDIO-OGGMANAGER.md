# OggManager contracts: setup, play, stop and slot helpers

The [audio support page](AUDIO-CONTRACTS.md) contracts 18 of the module's 29 bound procedures. This page
adds the **9 OggManager bodies / 3,153 bytes** in
`oggmanager.cpp`: the two Setup paths, Play, Stop, Release, the slot allocator, the seek callback and
`GetDSBuffer`.

Audio now has `29` of
`29` bound procedures cited; `0` remain.
The two asset drivers (their own literals name `missions.odf`, textures and terrain) are contracted in
[asset regeneration](AUDIO-REGEN.md) and are not claimed as OggManager semantics here.

Capture SHA-256 `b3f07e6ca3d6a53f2dcdb2b2b2d9875d75cc3c30e25a36e921e78d23d06ee2c7`. Inventory SHA-256 `c494a0813354b9ce6f395b547fa3330c2934e6f5eb6dea7059c7a2e2e7e5023e`.
Byte map SHA-256 `d6e8475c546e207458f0dbdf36df7f037be94717225837121b3c3bd7ad919a42`.

Each entry is one inventory procedure, decoded in full and hashed; the page lists the strings it
references, its direct call edges with the page that documents the callee where one exists, its direct
callers and its branch budget. Nothing is executed.

## Contracts

### `0xf4f84` — create_stream_buffer (742 bytes)

Inventory name `FUN_00ed4f84`; body SHA-256 `47893759c340e04379f0a8d87f1891d55053e7eecf74c4f6a5af70fe762f6860`;
225 decoded instructions over 742 bytes;
11 direct and 10 indirect call sites.

Direct callers: `0xf539c` (inside `0xf526a`), `0xf5832` (inside `0xf56d3`).

Creates the streaming DirectSound buffer. The three API names `CreateSoundBuffer`, `QueryInterface` and
`SetNotificationPositions` are stored as literals; the descriptor is built before the call to `0xf60de`.
When the creation path fails the body returns `0x80070057`. Its two callers are the Setup paths at
`0xf526a` and `0xf56d3`.

Direct call edges:

| site | target | inventory name | already documented by |
|---|---|---|---|
| `0xf4f8b` | `0x73a29` | __EH_prolog3_GS | — |
| `0xf50f6` | `0x32d6a8` | FUN_0110d6a8 | [LOG-LINE-SINK-0x32d6a8.md](LOG-LINE-SINK-0x32d6a8.md) |
| `0xf5154` | `0x32d6a8` | FUN_0110d6a8 | [LOG-LINE-SINK-0x32d6a8.md](LOG-LINE-SINK-0x32d6a8.md) |
| `0xf5161` | `0x72e9b` | FUN_00e52e9b | [T-375-0x72e9b-FUN_00e52e9b.md](T-375-0x72e9b-FUN_00e52e9b.md) |
| `0xf51b3` | `0x72ea4` | free | — |
| `0xf51f3` | `0x32d6a8` | FUN_0110d6a8 | [LOG-LINE-SINK-0x32d6a8.md](LOG-LINE-SINK-0x32d6a8.md) |
| `0xf5211` | `0x72ea4` | free | — |
| `0xf5219` | `0x72e5d` | FUN_00e52e5d | [OPERATOR-NEW-0x72e5d.md](OPERATOR-NEW-0x72e5d.md) |
| `0xf522d` | `0x7458d` | memset | — |
| `0xf5241` | `0xf60de` | FUN_00ed60de | [T-337-0xf60de-FUN_00ed60de.md](T-337-0xf60de-FUN_00ed60de.md) |
| `0xf5264` | `0x739d3` | FUN_00e539d3 | [T-375-0x739d3-FUN_00e539d3.md](T-375-0x739d3-FUN_00e539d3.md) |

Referenced strings (exact):

- `Sun Feb 25 13:10:45 2018` at `0x1190d44`
- `e:\bigboat\bz2\source\audio\oggmanager.cpp` at `0x1191c54`
- `CreateSoundBuffer` at `0x1191d00`
- `QueryInterface` at `0x1191d14`
- `SetNotificationPositions` at `0x1191d24`

### `0xf5a61` — stop_slot (467 bytes)

Inventory name `FUN_00ed5a61`; body SHA-256 `92cb026458d20de11eb0abb3d457f30d1cb48944dbbae9f3ac9d2c5099f0e188`;
117 decoded instructions over 467 bytes;
10 direct and 4 indirect call sites.

Direct callers: `0xef12a` (inside `0xef0f9`), `0xef317` (inside `0xef2ed`), `0x2f49a5` (inside `0x2f48d0`), `0x2f49d5` (inside `0x2f48d0`), `0x2f4b18` (inside `0x2f48d0`), `0x2f4c01` (inside `0x2f48d0`), `0x2f4cda` (inside `0x2f48d0`), `0x2f7111` (inside `0x2f7050`), `0x2f7141` (inside `0x2f7050`), `0x2f7284` (inside `0x2f7050`), `0x2f736d` (inside `0x2f7050`), `0x2f743e` (inside `0x2f7050`).

`OggManager::Stop`. It checks the slot through `0x126f9`, warns with `OggManager::Stop index %d has NO
pStreamingSound but is playing. Attempting to fix` or `OggManager::Stop index %d is not playing`, stops
the buffer through `0xf4cf6`, refills through `0xf6148`, and clears the slot's playing byte at
`+0x14b5022`. It returns `1`.

Direct call edges:

| site | target | inventory name | already documented by |
|---|---|---|---|
| `0xf5af2` | `0x32d6a8` | FUN_0110d6a8 | [LOG-LINE-SINK-0x32d6a8.md](LOG-LINE-SINK-0x32d6a8.md) |
| `0xf5b12` | `0x126f9` | FUN_00df26f9 | [T-495-0x126f9-FUN_00df26f9.md](T-495-0x126f9-FUN_00df26f9.md) |
| `0xf5b1d` | `0xf4cf6` | FUN_00ed4cf6 | [T-618-0xf4cf6-FUN_00ed4cf6.md](T-618-0xf4cf6-FUN_00ed4cf6.md) |
| `0xf5b28` | `0xf6148` | FUN_00ed6148 | [AUDIO-CONTRACTS.md](AUDIO-CONTRACTS.md) |
| `0xf5b6b` | `0x7458d` | memset | — |
| `0xf5bb3` | `0x32d6a8` | FUN_0110d6a8 | [LOG-LINE-SINK-0x32d6a8.md](LOG-LINE-SINK-0x32d6a8.md) |
| `0xf5bc7` | `0x126f9` | FUN_00df26f9 | [T-495-0x126f9-FUN_00df26f9.md](T-495-0x126f9-FUN_00df26f9.md) |
| `0xf5bf0` | `0x7458d` | memset | — |
| `0xf5bfa` | `0x126df` | FUN_00df26df | [T-428-0x126df-FUN_00df26df.md](T-428-0x126df-FUN_00df26df.md) |
| `0xf5c19` | `0x72ea4` | free | — |

Referenced strings (exact):

- `Sun Feb 25 13:10:45 2018` at `0x1190d44`
- `e:\bigboat\bz2\source\audio\oggmanager.cpp` at `0x1191c54`
- `OggManager::Stop index %d is not playing` at `0x1191edc`
- `OggManager::Stop index %d has NO pStreamingSound but is playing. Attempting to fix` at `0x1191f08`

### `0xf526a` — setup_stream (407 bytes)

Inventory name `FUN_00ed526a`; body SHA-256 `8406d3ab7ea8c84223fa9e143a7e41701048968b9eb4568173cf1845cfc291e7`;
149 decoded instructions over 407 bytes;
9 direct and 5 indirect call sites.

No direct `call` to this entry was found; its reach is not established.

The first `OggManager::Setup` path. It allocates an `OggDecoder`, opens the stream with
`ov_open_callbacks`, creates its buffer through `0xf4f84`, checks the slot through `0x126f9` and fills it
through `0xf5ee3`. A failed open logs `OggManager::Setup - ov_open_callbacks failed. Requested audio will
not play :(`. No direct call site was found; the two Setup entries are reached from the manager object.

Direct call edges:

| site | target | inventory name | already documented by |
|---|---|---|---|
| `0xf527c` | `0x32dc3c` | FUN_0110dc3c | — |
| `0xf52d1` | `0x6515d` | FUN_00e4515d | [T-335-0x6515d-FUN_00e4515d.md](T-335-0x6515d-FUN_00e4515d.md) |
| `0xf52ef` | `0x72e9b` | FUN_00e52e9b | [T-375-0x72e9b-FUN_00e52e9b.md](T-375-0x72e9b-FUN_00e52e9b.md) |
| `0xf5304` | `0x651f3` | FUN_00e451f3 | [T-476-0x651f3-FUN_00e451f3.md](T-476-0x651f3-FUN_00e451f3.md) |
| `0xf535f` | `0x32d6a8` | FUN_0110d6a8 | [LOG-LINE-SINK-0x32d6a8.md](LOG-LINE-SINK-0x32d6a8.md) |
| `0xf539c` | `0xf4f84` | FUN_00ed4f84 | — |
| `0xf53bb` | `0x126f9` | FUN_00df26f9 | [T-495-0x126f9-FUN_00df26f9.md](T-495-0x126f9-FUN_00df26f9.md) |
| `0xf53d6` | `0xf5ee3` | FUN_00ed5ee3 | [AUDIO-CONTRACTS.md](AUDIO-CONTRACTS.md) |
| `0xf53e8` | `0x126df` | FUN_00df26df | [T-428-0x126df-FUN_00df26df.md](T-428-0x126df-FUN_00df26df.md) |

Referenced strings (exact):

- `Sun Feb 25 13:10:45 2018` at `0x1190d44`
- `e:\bigboat\bz2\source\audio\oggmanager.cpp` at `0x1191c54`
- `OggDecoder` at `0x1191ca4`
- `OggManager::Setup - ov_open_callbacks failed. Requested audio will not play :(` at `0x1191cb0`

### `0xf56d3` — setup_reject_overflow (382 bytes)

Inventory name `FUN_00ed56d3`; body SHA-256 `66c337a42fb96c45f7450337a3537e2674e397b0564d0443e858b9f1bc69aeec`;
102 decoded instructions over 382 bytes;
3 direct and 2 indirect call sites.

Direct callers: `0xf0c6b` (inside `0xf0b43`).

The second `OggManager::Setup` path. It rejects the request with `Max ogg stream count of %d exceeded,
requested sound will not play :(` when the slot table is full, otherwise creates the buffer through
`0xf4f84` and sets the slot byte at `+0x14b5021`. One caller, at `0xf0c6b`.

Direct call edges:

| site | target | inventory name | already documented by |
|---|---|---|---|
| `0xf5737` | `0x32d6a8` | FUN_0110d6a8 | [LOG-LINE-SINK-0x32d6a8.md](LOG-LINE-SINK-0x32d6a8.md) |
| `0xf57e5` | `0x32d6a8` | FUN_0110d6a8 | [LOG-LINE-SINK-0x32d6a8.md](LOG-LINE-SINK-0x32d6a8.md) |
| `0xf5832` | `0xf4f84` | FUN_00ed4f84 | — |

Referenced strings (exact):

- `Sun Feb 25 13:10:45 2018` at `0x1190d44`
- `e:\bigboat\bz2\source\audio\oggmanager.cpp` at `0x1191c54`
- `OggManager::Setup - ov_open_callbacks failed. Requested audio will not play :(` at `0x1191cb0`
- `Max ogg stream count of %d exceeded, requested sound will not play :(` at `0x1191d40`

### `0xf5c34` — release_slot (332 bytes)

Inventory name `FUN_00ed5c34`; body SHA-256 `e74832d13d2659f4d766d487e2d7f9b352ffb2dfa67ee449cb697bd0b3cfc010`;
80 decoded instructions over 332 bytes;
7 direct and 3 indirect call sites.

Direct callers: `0xef132` (inside `0xef0f9`).

`OggManager::Release`. It checks the slot twice through `0x126f9`, warns `OggManager::Release index %d
has NO pStreamingSound but is playing. Attempting to fix` or `OggManager::Release index %d is not playing`,
releases the decoder through `0x126df` and returns `1`.

Direct call edges:

| site | target | inventory name | already documented by |
|---|---|---|---|
| `0xf5c83` | `0x32d6a8` | FUN_0110d6a8 | [LOG-LINE-SINK-0x32d6a8.md](LOG-LINE-SINK-0x32d6a8.md) |
| `0xf5ca8` | `0x126f9` | FUN_00df26f9 | [T-495-0x126f9-FUN_00df26f9.md](T-495-0x126f9-FUN_00df26f9.md) |
| `0xf5d14` | `0x32d6a8` | FUN_0110d6a8 | [LOG-LINE-SINK-0x32d6a8.md](LOG-LINE-SINK-0x32d6a8.md) |
| `0xf5d1e` | `0x126f9` | FUN_00df26f9 | [T-495-0x126f9-FUN_00df26f9.md](T-495-0x126f9-FUN_00df26f9.md) |
| `0xf5d41` | `0x7458d` | memset | — |
| `0xf5d4f` | `0x126df` | FUN_00df26df | [T-428-0x126df-FUN_00df26df.md](T-428-0x126df-FUN_00df26df.md) |
| `0xf5d68` | `0x72ea4` | free | — |

Referenced strings (exact):

- `Sun Feb 25 13:10:45 2018` at `0x1190d44`
- `e:\bigboat\bz2\source\audio\oggmanager.cpp` at `0x1191c54`
- `OggManager::Release index %d is not playing` at `0x1191f5c`
- `OggManager::Release index %d has NO pStreamingSound but is playing. Attempting to fix` at `0x1191f88`

### `0xf5931` — play_slot (304 bytes)

Inventory name `FUN_00ed5931`; body SHA-256 `f649046de7e686082a92ec4fcf925ffb3a4cd2c00bd5d2617277d33095073a5b`;
76 decoded instructions over 304 bytes;
9 direct and 0 indirect call sites.

Direct callers: `0xef3c3` (inside `0xef38e`), `0xef49c` (inside `0xef38e`).

`OggManager::Play`. It checks the slot through `0x126f9` and names each failure with its own literal:
`has no pStreamingSound`, `is not playing`, `Reset() failed`, `FillBufferWithSound() failed` and
`Play() failed`. It calls `0xf40ea` and the refill helpers `0xf62ab` and `0xf3fe0`; two direct callers
sit in `0xef38e`.

Direct call edges:

| site | target | inventory name | already documented by |
|---|---|---|---|
| `0xf5999` | `0x126f9` | FUN_00df26f9 | [T-495-0x126f9-FUN_00df26f9.md](T-495-0x126f9-FUN_00df26f9.md) |
| `0xf59a4` | `0xf6148` | FUN_00ed6148 | [AUDIO-CONTRACTS.md](AUDIO-CONTRACTS.md) |
| `0xf59af` | `0x126df` | FUN_00df26df | [T-428-0x126df-FUN_00df26df.md](T-428-0x126df-FUN_00df26df.md) |
| `0xf59d3` | `0xf40ea` | FUN_00ed40ea | — |
| `0xf59dd` | `0xf62ab` | FUN_00ed62ab | [AUDIO-CONTRACTS.md](AUDIO-CONTRACTS.md) |
| `0xf59ee` | `0xf3fe0` | FUN_00ed3fe0 | [AUDIO-CONTRACTS.md](AUDIO-CONTRACTS.md) |
| `0xf59f7` | `0x126df` | FUN_00df26df | [T-428-0x126df-FUN_00df26df.md](T-428-0x126df-FUN_00df26df.md) |
| `0xf5a14` | `0x126df` | FUN_00df26df | [T-428-0x126df-FUN_00df26df.md](T-428-0x126df-FUN_00df26df.md) |
| `0xf5a53` | `0x32d6a8` | FUN_0110d6a8 | [LOG-LINE-SINK-0x32d6a8.md](LOG-LINE-SINK-0x32d6a8.md) |

Referenced strings (exact):

- `Sun Feb 25 13:10:45 2018` at `0x1190d44`
- `e:\bigboat\bz2\source\audio\oggmanager.cpp` at `0x1191c54`
- `OggManager::Play index %d is not playing` at `0x1191df0`
- `OggManager::Play index %d has no pStreamingSound` at `0x1191e1c`
- `OggManager::Play index %d Reset() failed` at `0x1191e50`
- `OggManager::Play index %d FillBufferWithSound() failed` at `0x1191e7c`
- `OggManager::Play index %d Play() failed` at `0x1191eb4`

### `0xf5851` — allocate_slot (224 bytes)

Inventory name `FUN_00ed5851`; body SHA-256 `1eacfc3e7a97de79da0a0bf26029819c1dcf9b979f6374be92b060d5d1e133a2`;
58 decoded instructions over 224 bytes;
2 direct and 2 indirect call sites.

Direct callers: `0xf0b1c` (inside `0xf0a79`).

The stream-slot allocator. When the table is full it logs `Max ogg stream count of %d exceeded, requested
sound will not play :(`; otherwise it calls `0x121d8` and returns the new index in `edi`. One caller, at
`0xf0b1c`.

Direct call edges:

| site | target | inventory name | already documented by |
|---|---|---|---|
| `0xf58b1` | `0x32d6a8` | FUN_0110d6a8 | [LOG-LINE-SINK-0x32d6a8.md](LOG-LINE-SINK-0x32d6a8.md) |
| `0xf590b` | `0x121d8` | FUN_00df21d8 | [T-335-0x121d8-FUN_00df21d8.md](T-335-0x121d8-FUN_00df21d8.md) |

Referenced strings (exact):

- `Sun Feb 25 13:10:45 2018` at `0x1190d44`
- `e:\bigboat\bz2\source\audio\oggmanager.cpp` at `0x1191c54`
- `Max ogg stream count of %d exceeded, requested sound will not play :(` at `0x1191d40`

### `0xf540f` — ogg_seek_callback (160 bytes)

Inventory name `FUN_00ed540f`; body SHA-256 `f7a1538f07e0d7bc8ef6e8fcc260a68032039645d63ab167c8a9637558435b8e`;
41 decoded instructions over 160 bytes;
1 direct and 0 indirect call sites.

No direct `call` to this entry was found; its reach is not established.

The `ov_callbacks` seek callback. It rejects an unsupported `whence` with
`Ogg_seek_func has invalid whence %d` and returns `-1`; the accepted values seek the stream directly.
No direct call site exists, which is consistent with the address being stored as a callback rather than
called through `e8`; that storage is not resolved here.

Direct call edges:

| site | target | inventory name | already documented by |
|---|---|---|---|
| `0xf54a2` | `0x32d6a8` | FUN_0110d6a8 | [LOG-LINE-SINK-0x32d6a8.md](LOG-LINE-SINK-0x32d6a8.md) |

Referenced strings (exact):

- `Sun Feb 25 13:10:45 2018` at `0x1190d44`
- `e:\bigboat\bz2\source\audio\oggmanager.cpp` at `0x1191c54`
- `Ogg_seek_func has invalid whence %d` at `0x1191c80`

### `0xf564c` — get_ds_buffer (135 bytes)

Inventory name `FUN_00ed564c`; body SHA-256 `8f962e187900269a2514dd08038599bd5ce8354f073b7652e99cb7033b41c962`;
31 decoded instructions over 135 bytes;
1 direct and 0 indirect call sites.

Direct callers: `0xf0b2b` (inside `0xf0a79`), `0xf0c7a` (inside `0xf0b43`), `0xf3785` (inside `0xf3769`).

`OggManager::GetDSBuffer`. It returns the slot's buffer pointer when the slot has a `pStreamingSound` and
is playing, and otherwise warns with `OggManager::GetDSBuffer index %d has no pStreamingSound` or
`OggManager::GetDSBuffer index %d is not playing`. Three direct callers reach it.

Direct call edges:

| site | target | inventory name | already documented by |
|---|---|---|---|
| `0xf56be` | `0x32d6a8` | FUN_0110d6a8 | [LOG-LINE-SINK-0x32d6a8.md](LOG-LINE-SINK-0x32d6a8.md) |

Referenced strings (exact):

- `Sun Feb 25 13:10:45 2018` at `0x1190d44`
- `e:\bigboat\bz2\source\audio\oggmanager.cpp` at `0x1191c54`
- `OggManager::GetDSBuffer index %d is not playing` at `0x1191d88`
- `OggManager::GetDSBuffer index %d has no pStreamingSound` at `0x1191db8`

## Limits

- The two large bodies at 0x2f48d0 and 0x2f7050 remain uncontracted; their literals name asset regeneration, not only audio.
- Readings keep the literals and direct edges the body touches; recovered C++ names are labels only.
- Indirect calls and callback storage are named only where a literal supports them.

<!-- procedure-contracts:0xf4f84 0xf5a61 0xf526a 0xf56d3 0xf5c34 0xf5931 0xf5851 0xf540f 0xf564c -->
