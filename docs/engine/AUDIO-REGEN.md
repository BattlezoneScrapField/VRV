# Asset regeneration contracts: the two audio-bound drivers

The coverage ledger binds these two procedures to `audio` because their bytes reference
`oggmanager.cpp`. Their own literals name asset regeneration, not the Ogg manager. This page
contracts them as measured loader drivers: **2 procedures /
15,416 bytes**, which closes the audio module at
`29/29` bound procedures cited.

Capture SHA-256 `b3f07e6ca3d6a53f2dcdb2b2b2d9875d75cc3c30e25a36e921e78d23d06ee2c7`. Inventory SHA-256 `c494a0813354b9ce6f395b547fa3330c2934e6f5eb6dea7059c7a2e2e7e5023e`.
Byte map SHA-256 `d6e8475c546e207458f0dbdf36df7f037be94717225837121b3c3bd7ad919a42`.

Both bodies are decoded in full and hashed; the page lists their strings, direct call edges, callers
and branch budget. The readings stay on the measured surface: a loader sequence of this size is not
fully interpreted here, and the page says so instead of guessing.

## Contracts

## `0x2f48d0` — regen_assets_driver (10,108 bytes)

Inventory name `FUN_010d48d0`; body SHA-256 `f93161aee6f2c8ba310a5b129f2e65fbaf815f18002958313e5703f4e9b0672b`;
2504 decoded instructions over 10,108 bytes;
241 direct and 76 indirect call sites.

Direct callers: `0x193574`.

The asset-regeneration driver. Its literals name the whole bake: models from `missions.odf` and `*.odf`,
terrain (`*.trn`), water (`*.wat`), AI plans (`*.aip`), sky (`*.sky`), and the generated texture
families (`techGeom%d`, `TileTexture%d`, `WaterTexture%d`, `BumpTexture%d`), with `RegenAssets done` on
the completing path.
While it rebuilds, it stops and releases Ogg slots through the documented `0xf5a61` and the helpers
`0xf36c4`, `0xf3723` and `0xef294`. The 2,504-instruction loader sequence (including `0x54b80`,
`0x55400`, `0x56030` and `0x57110`) is not interpreted here; the full control flow remains unrecovered.

Direct call edges:

| site | target | inventory name | already documented by |
|---|---|---|---|
| `0x2f496a` | `0xf36c4` | FUN_00ed36c4 | [T-245-0xf36c4-FUN_00ed36c4.md](T-245-0xf36c4-FUN_00ed36c4.md) |
| `0x2f4980` | `0xef294` | FUN_00ecf294 | [T-331-0xef294-FUN_00ecf294.md](T-331-0xef294-FUN_00ecf294.md) |
| `0x2f49a5` | `0xf5a61` | FUN_00ed5a61 | [AUDIO-OGGMANAGER.md](AUDIO-OGGMANAGER.md) |
| `0x2f49d5` | `0xf5a61` | FUN_00ed5a61 | [AUDIO-OGGMANAGER.md](AUDIO-OGGMANAGER.md) |
| `0x2f4a32` | `0xf36c4` | FUN_00ed36c4 | [T-245-0xf36c4-FUN_00ed36c4.md](T-245-0xf36c4-FUN_00ed36c4.md) |
| `0x2f4a48` | `0xef294` | FUN_00ecf294 | [T-331-0xef294-FUN_00ecf294.md](T-331-0xef294-FUN_00ecf294.md) |
| `0x2f4b18` | `0xf5a61` | FUN_00ed5a61 | [AUDIO-OGGMANAGER.md](AUDIO-OGGMANAGER.md) |
| `0x2f4b89` | `0xf36c4` | FUN_00ed36c4 | [T-245-0xf36c4-FUN_00ed36c4.md](T-245-0xf36c4-FUN_00ed36c4.md) |
| `0x2f4b9a` | `0xf3723` | FUN_00ed3723 | [T-245-0xf3723-FUN_00ed3723.md](T-245-0xf3723-FUN_00ed3723.md) |
| `0x2f4c01` | `0xf5a61` | FUN_00ed5a61 | [AUDIO-OGGMANAGER.md](AUDIO-OGGMANAGER.md) |
| `0x2f4cda` | `0xf5a61` | FUN_00ed5a61 | [AUDIO-OGGMANAGER.md](AUDIO-OGGMANAGER.md) |
| `0x2f4d3a` | `0x32d6a8` | FUN_0110d6a8 | [LOG-LINE-SINK-0x32d6a8.md](LOG-LINE-SINK-0x32d6a8.md) |
| `0x2f4db6` | `0x7458d` | memset | — |
| `0x2f4dc4` | `0x126df` | FUN_00df26df | [T-428-0x126df-FUN_00df26df.md](T-428-0x126df-FUN_00df26df.md) |
| `0x2f4e08` | `0x32d6a8` | FUN_0110d6a8 | [LOG-LINE-SINK-0x32d6a8.md](LOG-LINE-SINK-0x32d6a8.md) |
| `0x2f4e62` | `0x7458d` | memset | — |
| `0x2f4e70` | `0x126df` | FUN_00df26df | [T-428-0x126df-FUN_00df26df.md](T-428-0x126df-FUN_00df26df.md) |
| `0x2f4e8f` | `0x72ea4` | free | — |
| `0x2f5148` | `0xedc21` | FUN_00ecdc21 | [T-319-0xedc21-FUN_00ecdc21.md](T-319-0xedc21-FUN_00ecdc21.md) |
| `0x2f514f` | `0xf1a4d` | FUN_00ed1a4d | [T-158-0xf1a4d-FUN_00ed1a4d.md](T-158-0xf1a4d-FUN_00ed1a4d.md) |
| `0x2f5173` | `0x391e8` | FUN_00e191e8 | [T-337-0x391e8-FUN_00e191e8.md](T-337-0x391e8-FUN_00e191e8.md) |
| `0x2f51a6` | `0x72e5d` | FUN_00e52e5d | [OPERATOR-NEW-0x72e5d.md](OPERATOR-NEW-0x72e5d.md) |
| `0x2f51e7` | `0x72e5d` | FUN_00e52e5d | [OPERATOR-NEW-0x72e5d.md](OPERATOR-NEW-0x72e5d.md) |
| `0x2f5237` | `0x54b80` | FUN_00e34b80 | [T-333-0x54b80-FUN_00e34b80.md](T-333-0x54b80-FUN_00e34b80.md) |
| `0x2f5242` | `0xf1a4d` | FUN_00ed1a4d | [T-158-0xf1a4d-FUN_00ed1a4d.md](T-158-0xf1a4d-FUN_00ed1a4d.md) |
| `0x2f5254` | `0x55a90` | FUN_00e35a90 | [T-333-0x55a90-FUN_00e35a90.md](T-333-0x55a90-FUN_00e35a90.md) |
| `0x2f526c` | `0x56030` | FUN_00e36030 | [T-491-0x56030-FUN_00e36030.md](T-491-0x56030-FUN_00e36030.md) |
| `0x2f52d4` | `0x32d6a8` | FUN_0110d6a8 | [LOG-LINE-SINK-0x32d6a8.md](LOG-LINE-SINK-0x32d6a8.md) |
| `0x2f52ef` | `0xb2b8` | FID_conflict:_Tidy_deallocate | [CONTAINER-STRING16-TIDY-0xb2b8.md](CONTAINER-STRING16-TIDY-0xb2b8.md) |
| `0x2f5301` | `0xb2b8` | FID_conflict:_Tidy_deallocate | [CONTAINER-STRING16-TIDY-0xb2b8.md](CONTAINER-STRING16-TIDY-0xb2b8.md) |
| `0x2f531a` | `0x55400` | FUN_00e35400 | [T-333-0x55400-FUN_00e35400.md](T-333-0x55400-FUN_00e35400.md) |
| `0x2f5358` | `0x32d6a8` | FUN_0110d6a8 | [LOG-LINE-SINK-0x32d6a8.md](LOG-LINE-SINK-0x32d6a8.md) |
| `0x2f539f` | `0x55450` | FUN_00e35450 | [T-300-0x55450-FUN_00e35450.md](T-300-0x55450-FUN_00e35450.md) |
| `0x2f53c5` | `0x72e5d` | FUN_00e52e5d | [OPERATOR-NEW-0x72e5d.md](OPERATOR-NEW-0x72e5d.md) |
| `0x2f5542` | `0xf1a4d` | FUN_00ed1a4d | [T-158-0xf1a4d-FUN_00ed1a4d.md](T-158-0xf1a4d-FUN_00ed1a4d.md) |
| `0x2f558a` | `0x32db2c` | FUN_0110db2c | [T-523-0x32db2c-FUN_0110db2c.md](T-523-0x32db2c-FUN_0110db2c.md) |
| `0x2f55cd` | `0xb19f` | FUN_00deb19f | [T-489-0xb19f-FUN_00deb19f.md](T-489-0xb19f-FUN_00deb19f.md) |
| `0x2f575d` | `0xb2b8` | FID_conflict:_Tidy_deallocate | [CONTAINER-STRING16-TIDY-0xb2b8.md](CONTAINER-STRING16-TIDY-0xb2b8.md) |
| `0x2f577b` | `0x72e5d` | FUN_00e52e5d | [OPERATOR-NEW-0x72e5d.md](OPERATOR-NEW-0x72e5d.md) |
| `0x2f57b1` | `0x57110` | FUN_00e37110 | [T-332-0x57110-FUN_00e37110.md](T-332-0x57110-FUN_00e37110.md) |
| `0x2f57c6` | `0x56030` | FUN_00e36030 | [T-491-0x56030-FUN_00e36030.md](T-491-0x56030-FUN_00e36030.md) |
| `0x2f582d` | `0x53800` | operator++ | — |
| `0x2f584e` | `0x54320` | FUN_00e34320 | [T-329-0x54320-FUN_00e34320.md](T-329-0x54320-FUN_00e34320.md) |
| `0x2f5881` | `0x72e5d` | FUN_00e52e5d | [OPERATOR-NEW-0x72e5d.md](OPERATOR-NEW-0x72e5d.md) |
| `0x2f5aeb` | `0x121d8` | FUN_00df21d8 | [T-335-0x121d8-FUN_00df21d8.md](T-335-0x121d8-FUN_00df21d8.md) |
| `0x2f5b19` | `0x24ca6` | FUN_00e04ca6 | [T-323-0x24ca6-FUN_00e04ca6.md](T-323-0x24ca6-FUN_00e04ca6.md) |
| `0x2f5b50` | `0x24ca6` | FUN_00e04ca6 | [T-323-0x24ca6-FUN_00e04ca6.md](T-323-0x24ca6-FUN_00e04ca6.md) |
| `0x2f5b7c` | `0xb26e` | FUN_00deb26e | [CONTAINER-SIZED-DEALLOCATE-0xb26e.md](CONTAINER-SIZED-DEALLOCATE-0xb26e.md) |
| `0x2f5bc7` | `0x121d8` | FUN_00df21d8 | [T-335-0x121d8-FUN_00df21d8.md](T-335-0x121d8-FUN_00df21d8.md) |
| `0x2f5beb` | `0x555f0` | FUN_00e355f0 | [T-330-0x555f0-FUN_00e355f0.md](T-330-0x555f0-FUN_00e355f0.md) |
| `0x2f5c07` | `0xb26e` | FUN_00deb26e | [CONTAINER-SIZED-DEALLOCATE-0xb26e.md](CONTAINER-SIZED-DEALLOCATE-0xb26e.md) |
| `0x2f5c4e` | `0x1f1b34` | FUN_00fd1b34 | [T-607-0x1f1b34-FUN_00fd1b34.md](T-607-0x1f1b34-FUN_00fd1b34.md) |
| `0x2f5c59` | `0xf1a4d` | FUN_00ed1a4d | [T-158-0xf1a4d-FUN_00ed1a4d.md](T-158-0xf1a4d-FUN_00ed1a4d.md) |
| `0x2f5c70` | `0x1f1b34` | FUN_00fd1b34 | [T-607-0x1f1b34-FUN_00fd1b34.md](T-607-0x1f1b34-FUN_00fd1b34.md) |
| `0x2f5c7b` | `0xf1a4d` | FUN_00ed1a4d | [T-158-0xf1a4d-FUN_00ed1a4d.md](T-158-0xf1a4d-FUN_00ed1a4d.md) |
| `0x2f5c92` | `0x1f1b34` | FUN_00fd1b34 | [T-607-0x1f1b34-FUN_00fd1b34.md](T-607-0x1f1b34-FUN_00fd1b34.md) |
| `0x2f5c9d` | `0xf1a4d` | FUN_00ed1a4d | [T-158-0xf1a4d-FUN_00ed1a4d.md](T-158-0xf1a4d-FUN_00ed1a4d.md) |
| `0x2f5cad` | `0x1f2733` | FUN_00fd2733 | [CORE-OBJ76.md](CORE-OBJ76.md) |
| `0x2f5d55` | `0x121d8` | FUN_00df21d8 | [T-335-0x121d8-FUN_00df21d8.md](T-335-0x121d8-FUN_00df21d8.md) |
| `0x2f5d7a` | `0x24ca6` | FUN_00e04ca6 | [T-323-0x24ca6-FUN_00e04ca6.md](T-323-0x24ca6-FUN_00e04ca6.md) |
| `0x2f5db1` | `0x24ca6` | FUN_00e04ca6 | [T-323-0x24ca6-FUN_00e04ca6.md](T-323-0x24ca6-FUN_00e04ca6.md) |
| `0x2f5dd0` | `0x120ed` | FUN_00df20ed | [STRING-STORAGE-RESET-0x120ed.md](STRING-STORAGE-RESET-0x120ed.md) |
| `0x2f5e18` | `0x121d8` | FUN_00df21d8 | [T-335-0x121d8-FUN_00df21d8.md](T-335-0x121d8-FUN_00df21d8.md) |
| `0x2f5e3c` | `0x555f0` | FUN_00e355f0 | [T-330-0x555f0-FUN_00e355f0.md](T-330-0x555f0-FUN_00e355f0.md) |
| `0x2f5e4b` | `0x120ed` | FUN_00df20ed | [STRING-STORAGE-RESET-0x120ed.md](STRING-STORAGE-RESET-0x120ed.md) |
| `0x2f5e6d` | `0xf1a4d` | FUN_00ed1a4d | [T-158-0xf1a4d-FUN_00ed1a4d.md](T-158-0xf1a4d-FUN_00ed1a4d.md) |
| `0x2f5e79` | `0xfaa99` | FUN_00edaa99 | [T-305-0xfaa99-FUN_00edaa99.md](T-305-0xfaa99-FUN_00edaa99.md) |
| `0x2f5f43` | `0x121d8` | FUN_00df21d8 | [T-335-0x121d8-FUN_00df21d8.md](T-335-0x121d8-FUN_00df21d8.md) |
| `0x2f5f81` | `0x121d8` | FUN_00df21d8 | [T-335-0x121d8-FUN_00df21d8.md](T-335-0x121d8-FUN_00df21d8.md) |
| `0x2f5f9e` | `0x55740` | FUN_00e35740 | [T-330-0x55740-FUN_00e35740.md](T-330-0x55740-FUN_00e35740.md) |
| `0x2f5fcc` | `0x55a50` | FUN_00e35a50 | [T-330-0x55a50-FUN_00e35a50.md](T-330-0x55a50-FUN_00e35a50.md) |
| `0x2f5fe4` | `0x24ca6` | FUN_00e04ca6 | [T-323-0x24ca6-FUN_00e04ca6.md](T-323-0x24ca6-FUN_00e04ca6.md) |
| `0x2f5ff3` | `0xb0d9` | _Allocate<8,std::_Default_allocate_traits,0> | — |
| `0x2f605b` | `0x57b90` | FUN_00e37b90 | [T-333-0x57b90-FUN_00e37b90.md](T-333-0x57b90-FUN_00e37b90.md) |
| `0x2f6075` | `0x56ed0` | FUN_00e36ed0 | [T-300-0x56ed0-FUN_00e36ed0.md](T-300-0x56ed0-FUN_00e36ed0.md) |
| `0x2f6087` | `0x6502c` | FUN_00e4502c | [T-178-0x6502c-FUN_00e4502c.md](T-178-0x6502c-FUN_00e4502c.md) |
| `0x2f6098` | `0x120ed` | FUN_00df20ed | [STRING-STORAGE-RESET-0x120ed.md](STRING-STORAGE-RESET-0x120ed.md) |
| `0x2f60a7` | `0x120ed` | FUN_00df20ed | [STRING-STORAGE-RESET-0x120ed.md](STRING-STORAGE-RESET-0x120ed.md) |
| `0x2f60b9` | `0x16406` | FUN_00df6406 | [T-165-0x16406-FUN_00df6406.md](T-165-0x16406-FUN_00df6406.md) |
| `0x2f60cf` | `0x16406` | FUN_00df6406 | [T-165-0x16406-FUN_00df6406.md](T-165-0x16406-FUN_00df6406.md) |
| `0x2f60e5` | `0x16406` | FUN_00df6406 | [T-165-0x16406-FUN_00df6406.md](T-165-0x16406-FUN_00df6406.md) |
| `0x2f610b` | `0x54cf0` | FUN_00e34cf0 | [T-519-0x54cf0-FUN_00e34cf0.md](T-519-0x54cf0-FUN_00e34cf0.md) |
| `0x2f6115` | `0x54f00` | FUN_00e34f00 | [T-330-0x54f00-FUN_00e34f00.md](T-330-0x54f00-FUN_00e34f00.md) |
| `0x2f6120` | `0x55120` | FUN_00e35120 | [T-333-0x55120-FUN_00e35120.md](T-333-0x55120-FUN_00e35120.md) |
| `0x2f612b` | `0x120ed` | FUN_00df20ed | [STRING-STORAGE-RESET-0x120ed.md](STRING-STORAGE-RESET-0x120ed.md) |
| `0x2f6136` | `0x120ed` | FUN_00df20ed | [STRING-STORAGE-RESET-0x120ed.md](STRING-STORAGE-RESET-0x120ed.md) |
| `0x2f6145` | `0x120ed` | FUN_00df20ed | [STRING-STORAGE-RESET-0x120ed.md](STRING-STORAGE-RESET-0x120ed.md) |
| `0x2f6156` | `0x32f39a` | FUN_0110f39a | [T-499-0x32f39a-FUN_0110f39a.md](T-499-0x32f39a-FUN_0110f39a.md) |
| `0x2f6182` | `0x32f34f` | FUN_0110f34f | [T-181-0x32f34f-FUN_0110f34f.md](T-181-0x32f34f-FUN_0110f34f.md) |
| `0x2f61b5` | `0x16406` | FUN_00df6406 | [T-165-0x16406-FUN_00df6406.md](T-165-0x16406-FUN_00df6406.md) |
| `0x2f61d4` | `0x24ad0` | FUN_00e04ad0 | [T-323-0x24ad0-FUN_00e04ad0.md](T-323-0x24ad0-FUN_00e04ad0.md) |
| `0x2f61e1` | `0x120ed` | FUN_00df20ed | [STRING-STORAGE-RESET-0x120ed.md](STRING-STORAGE-RESET-0x120ed.md) |
| `0x2f6206` | `0x32d683` | FUN_0110d683 | [T-465-0x32d683-FUN_0110d683.md](T-465-0x32d683-FUN_0110d683.md) |
| `0x2f621c` | `0x32d6a8` | FUN_0110d6a8 | [LOG-LINE-SINK-0x32d6a8.md](LOG-LINE-SINK-0x32d6a8.md) |
| `0x2f622d` | `0x32dd81` | FUN_0110dd81 | [ODF-PARAM-BLOCK-CTORS.md](ODF-PARAM-BLOCK-CTORS.md) |
| `0x2f623f` | `0x16a8b3` | FUN_00f4a8b3 | [FUN3D-PARAMETERDB.md](FUN3D-PARAMETERDB.md) |
| `0x2f6250` | `0xc1e0` | FUN_00dec1e0 | [T-160-0xc1e0-FUN_00dec1e0.md](T-160-0xc1e0-FUN_00dec1e0.md) |
| `0x2f6278` | `0x18cb8` | FUN_00df8cb8 | [T-335-0x18cb8-FUN_00df8cb8.md](T-335-0x18cb8-FUN_00df8cb8.md) |
| `0x2f6292` | `0x2c19d0` | FUN_010a19d0 | [T-169-0x2c19d0-FUN_010a19d0.md](T-169-0x2c19d0-FUN_010a19d0.md) |
| `0x2f62ba` | `0xc1e0` | FUN_00dec1e0 | [T-160-0xc1e0-FUN_00dec1e0.md](T-160-0xc1e0-FUN_00dec1e0.md) |
| `0x2f62e2` | `0x18cb8` | FUN_00df8cb8 | [T-335-0x18cb8-FUN_00df8cb8.md](T-335-0x18cb8-FUN_00df8cb8.md) |
| `0x2f62fc` | `0x2c19d0` | FUN_010a19d0 | [T-169-0x2c19d0-FUN_010a19d0.md](T-169-0x2c19d0-FUN_010a19d0.md) |
| `0x2f630e` | `0xc1e0` | FUN_00dec1e0 | [T-160-0xc1e0-FUN_00dec1e0.md](T-160-0xc1e0-FUN_00dec1e0.md) |
| `0x2f6336` | `0x18cb8` | FUN_00df8cb8 | [T-335-0x18cb8-FUN_00df8cb8.md](T-335-0x18cb8-FUN_00df8cb8.md) |
| `0x2f6350` | `0x2c19d0` | FUN_010a19d0 | [T-169-0x2c19d0-FUN_010a19d0.md](T-169-0x2c19d0-FUN_010a19d0.md) |
| `0x2f636c` | `0x16a9f8` | FUN_00f4a9f8 | [T-206-0x16a9f8-FUN_00f4a9f8.md](T-206-0x16a9f8-FUN_00f4a9f8.md) |
| `0x2f637e` | `0x16406` | FUN_00df6406 | [T-165-0x16406-FUN_00df6406.md](T-165-0x16406-FUN_00df6406.md) |
| `0x2f639b` | `0x555d0` | FUN_00e355d0 | [T-515-0x555d0-FUN_00e355d0.md](T-515-0x555d0-FUN_00e355d0.md) |
| `0x2f63aa` | `0x120ed` | FUN_00df20ed | [STRING-STORAGE-RESET-0x120ed.md](STRING-STORAGE-RESET-0x120ed.md) |
| `0x2f63b1` | `0xf1a4d` | FUN_00ed1a4d | [T-158-0xf1a4d-FUN_00ed1a4d.md](T-158-0xf1a4d-FUN_00ed1a4d.md) |
| `0x2f63bc` | `0x32f39a` | FUN_0110f39a | [T-499-0x32f39a-FUN_0110f39a.md](T-499-0x32f39a-FUN_0110f39a.md) |
| `0x2f63e7` | `0x32f34f` | FUN_0110f34f | [T-181-0x32f34f-FUN_0110f34f.md](T-181-0x32f34f-FUN_0110f34f.md) |
| `0x2f6423` | `0x16406` | FUN_00df6406 | [T-165-0x16406-FUN_00df6406.md](T-165-0x16406-FUN_00df6406.md) |
| `0x2f6442` | `0x24ad0` | FUN_00e04ad0 | [T-323-0x24ad0-FUN_00e04ad0.md](T-323-0x24ad0-FUN_00e04ad0.md) |
| `0x2f644f` | `0x120ed` | FUN_00df20ed | [STRING-STORAGE-RESET-0x120ed.md](STRING-STORAGE-RESET-0x120ed.md) |
| `0x2f6474` | `0x32d683` | FUN_0110d683 | [T-465-0x32d683-FUN_0110d683.md](T-465-0x32d683-FUN_0110d683.md) |
| `0x2f648a` | `0x32d6a8` | FUN_0110d6a8 | [LOG-LINE-SINK-0x32d6a8.md](LOG-LINE-SINK-0x32d6a8.md) |
| `0x2f6498` | `0x277a22` | FUN_01057a22 | [T-476-0x277a22-FUN_01057a22.md](T-476-0x277a22-FUN_01057a22.md) |
| `0x2f64aa` | `0x16406` | FUN_00df6406 | [T-165-0x16406-FUN_00df6406.md](T-165-0x16406-FUN_00df6406.md) |
| `0x2f64c7` | `0x555d0` | FUN_00e355d0 | [T-515-0x555d0-FUN_00e355d0.md](T-515-0x555d0-FUN_00e355d0.md) |
| `0x2f64d6` | `0x120ed` | FUN_00df20ed | [STRING-STORAGE-RESET-0x120ed.md](STRING-STORAGE-RESET-0x120ed.md) |
| `0x2f64dd` | `0xf1a4d` | FUN_00ed1a4d | [T-158-0xf1a4d-FUN_00ed1a4d.md](T-158-0xf1a4d-FUN_00ed1a4d.md) |
| `0x2f64e8` | `0x32f39a` | FUN_0110f39a | [T-499-0x32f39a-FUN_0110f39a.md](T-499-0x32f39a-FUN_0110f39a.md) |
| `0x2f6513` | `0x32f34f` | FUN_0110f34f | [T-181-0x32f34f-FUN_0110f34f.md](T-181-0x32f34f-FUN_0110f34f.md) |
| `0x2f6553` | `0x16406` | FUN_00df6406 | [T-165-0x16406-FUN_00df6406.md](T-165-0x16406-FUN_00df6406.md) |
| `0x2f6572` | `0x24ad0` | FUN_00e04ad0 | [T-323-0x24ad0-FUN_00e04ad0.md](T-323-0x24ad0-FUN_00e04ad0.md) |
| `0x2f657f` | `0x120ed` | FUN_00df20ed | [STRING-STORAGE-RESET-0x120ed.md](STRING-STORAGE-RESET-0x120ed.md) |
| `0x2f65a4` | `0x32d683` | FUN_0110d683 | [T-465-0x32d683-FUN_0110d683.md](T-465-0x32d683-FUN_0110d683.md) |
| `0x2f65ba` | `0x32d6a8` | FUN_0110d6a8 | [LOG-LINE-SINK-0x32d6a8.md](LOG-LINE-SINK-0x32d6a8.md) |
| `0x2f65c8` | `0x3820d` | FUN_00e1820d | — |
| `0x2f65cd` | `0x382b2` | FUN_00e182b2 | [T-337-0x382b2-FUN_00e182b2.md](T-337-0x382b2-FUN_00e182b2.md) |
| `0x2f65df` | `0x32dd81` | FUN_0110dd81 | [ODF-PARAM-BLOCK-CTORS.md](ODF-PARAM-BLOCK-CTORS.md) |
| `0x2f65f7` | `0x16a8b3` | FUN_00f4a8b3 | [FUN3D-PARAMETERDB.md](FUN3D-PARAMETERDB.md) |
| `0x2f660b` | `0xc1e0` | FUN_00dec1e0 | [T-160-0xc1e0-FUN_00dec1e0.md](T-160-0xc1e0-FUN_00dec1e0.md) |
| `0x2f6633` | `0x18cb8` | FUN_00df8cb8 | [T-335-0x18cb8-FUN_00df8cb8.md](T-335-0x18cb8-FUN_00df8cb8.md) |
| `0x2f6677` | `0x16406` | FUN_00df6406 | [T-165-0x16406-FUN_00df6406.md](T-165-0x16406-FUN_00df6406.md) |
| `0x2f6691` | `0x555d0` | FUN_00e355d0 | [T-515-0x555d0-FUN_00e355d0.md](T-515-0x555d0-FUN_00e355d0.md) |
| `0x2f66a0` | `0x120ed` | FUN_00df20ed | [STRING-STORAGE-RESET-0x120ed.md](STRING-STORAGE-RESET-0x120ed.md) |
| `0x2f66e2` | `0xac68` | FUN_00deac68 | [T-379-0xac68-FUN_00deac68.md](T-379-0xac68-FUN_00deac68.md) |
| `0x2f66f7` | `0x16406` | FUN_00df6406 | [T-165-0x16406-FUN_00df6406.md](T-165-0x16406-FUN_00df6406.md) |
| `0x2f6714` | `0x555d0` | FUN_00e355d0 | [T-515-0x555d0-FUN_00e355d0.md](T-515-0x555d0-FUN_00e355d0.md) |
| `0x2f6723` | `0x120ed` | FUN_00df20ed | [STRING-STORAGE-RESET-0x120ed.md](STRING-STORAGE-RESET-0x120ed.md) |
| `0x2f6768` | `0xc1e0` | FUN_00dec1e0 | [T-160-0xc1e0-FUN_00dec1e0.md](T-160-0xc1e0-FUN_00dec1e0.md) |
| `0x2f6786` | `0xb23e` | FUN_00deb23e | [T-481-0xb23e-FUN_00deb23e.md](T-481-0xb23e-FUN_00deb23e.md) |
| `0x2f678c` | `0x32dd81` | FUN_0110dd81 | [ODF-PARAM-BLOCK-CTORS.md](ODF-PARAM-BLOCK-CTORS.md) |
| `0x2f679c` | `0x18cb8` | FUN_00df8cb8 | [T-335-0x18cb8-FUN_00df8cb8.md](T-335-0x18cb8-FUN_00df8cb8.md) |
| `0x2f67cb` | `0x1f2733` | FUN_00fd2733 | [CORE-OBJ76.md](CORE-OBJ76.md) |
| `0x2f67e7` | `0xc1e0` | FUN_00dec1e0 | [T-160-0xc1e0-FUN_00dec1e0.md](T-160-0xc1e0-FUN_00dec1e0.md) |
| `0x2f6805` | `0xb23e` | FUN_00deb23e | [T-481-0xb23e-FUN_00deb23e.md](T-481-0xb23e-FUN_00deb23e.md) |
| `0x2f680b` | `0x32dd81` | FUN_0110dd81 | [ODF-PARAM-BLOCK-CTORS.md](ODF-PARAM-BLOCK-CTORS.md) |
| `0x2f6817` | `0x18cb8` | FUN_00df8cb8 | [T-335-0x18cb8-FUN_00df8cb8.md](T-335-0x18cb8-FUN_00df8cb8.md) |
| `0x2f683e` | `0xc1e0` | FUN_00dec1e0 | [T-160-0xc1e0-FUN_00dec1e0.md](T-160-0xc1e0-FUN_00dec1e0.md) |
| `0x2f685c` | `0xb23e` | FUN_00deb23e | [T-481-0xb23e-FUN_00deb23e.md](T-481-0xb23e-FUN_00deb23e.md) |
| `0x2f6862` | `0x32dd81` | FUN_0110dd81 | [ODF-PARAM-BLOCK-CTORS.md](ODF-PARAM-BLOCK-CTORS.md) |
| `0x2f6872` | `0x18cb8` | FUN_00df8cb8 | [T-335-0x18cb8-FUN_00df8cb8.md](T-335-0x18cb8-FUN_00df8cb8.md) |
| `0x2f689b` | `0x1f2733` | FUN_00fd2733 | [CORE-OBJ76.md](CORE-OBJ76.md) |
| `0x2f68b7` | `0xc1e0` | FUN_00dec1e0 | [T-160-0xc1e0-FUN_00dec1e0.md](T-160-0xc1e0-FUN_00dec1e0.md) |
| `0x2f68d5` | `0xb23e` | FUN_00deb23e | [T-481-0xb23e-FUN_00deb23e.md](T-481-0xb23e-FUN_00deb23e.md) |
| `0x2f68db` | `0x32dd81` | FUN_0110dd81 | [ODF-PARAM-BLOCK-CTORS.md](ODF-PARAM-BLOCK-CTORS.md) |
| `0x2f68e7` | `0x18cb8` | FUN_00df8cb8 | [T-335-0x18cb8-FUN_00df8cb8.md](T-335-0x18cb8-FUN_00df8cb8.md) |
| `0x2f690e` | `0xc1e0` | FUN_00dec1e0 | [T-160-0xc1e0-FUN_00dec1e0.md](T-160-0xc1e0-FUN_00dec1e0.md) |
| `0x2f692c` | `0xb23e` | FUN_00deb23e | [T-481-0xb23e-FUN_00deb23e.md](T-481-0xb23e-FUN_00deb23e.md) |
| `0x2f6932` | `0x32dd81` | FUN_0110dd81 | [ODF-PARAM-BLOCK-CTORS.md](ODF-PARAM-BLOCK-CTORS.md) |
| `0x2f6942` | `0x18cb8` | FUN_00df8cb8 | [T-335-0x18cb8-FUN_00df8cb8.md](T-335-0x18cb8-FUN_00df8cb8.md) |
| `0x2f696b` | `0x1f2733` | FUN_00fd2733 | [CORE-OBJ76.md](CORE-OBJ76.md) |
| `0x2f6987` | `0xc1e0` | FUN_00dec1e0 | [T-160-0xc1e0-FUN_00dec1e0.md](T-160-0xc1e0-FUN_00dec1e0.md) |
| `0x2f69a5` | `0xb23e` | FUN_00deb23e | [T-481-0xb23e-FUN_00deb23e.md](T-481-0xb23e-FUN_00deb23e.md) |
| `0x2f69ab` | `0x32dd81` | FUN_0110dd81 | [ODF-PARAM-BLOCK-CTORS.md](ODF-PARAM-BLOCK-CTORS.md) |
| `0x2f69b7` | `0x18cb8` | FUN_00df8cb8 | [T-335-0x18cb8-FUN_00df8cb8.md](T-335-0x18cb8-FUN_00df8cb8.md) |
| `0x2f69d2` | `0xc1e0` | FUN_00dec1e0 | [T-160-0xc1e0-FUN_00dec1e0.md](T-160-0xc1e0-FUN_00dec1e0.md) |
| `0x2f69f0` | `0xb23e` | FUN_00deb23e | [T-481-0xb23e-FUN_00deb23e.md](T-481-0xb23e-FUN_00deb23e.md) |
| `0x2f69f6` | `0x32dd81` | FUN_0110dd81 | [ODF-PARAM-BLOCK-CTORS.md](ODF-PARAM-BLOCK-CTORS.md) |
| `0x2f6a06` | `0x18cb8` | FUN_00df8cb8 | [T-335-0x18cb8-FUN_00df8cb8.md](T-335-0x18cb8-FUN_00df8cb8.md) |
| `0x2f6a1d` | `0x1f2733` | FUN_00fd2733 | [CORE-OBJ76.md](CORE-OBJ76.md) |
| `0x2f6a2b` | `0xc1e0` | FUN_00dec1e0 | [T-160-0xc1e0-FUN_00dec1e0.md](T-160-0xc1e0-FUN_00dec1e0.md) |
| `0x2f6a49` | `0xb23e` | FUN_00deb23e | [T-481-0xb23e-FUN_00deb23e.md](T-481-0xb23e-FUN_00deb23e.md) |
| `0x2f6a4f` | `0x32dd81` | FUN_0110dd81 | [ODF-PARAM-BLOCK-CTORS.md](ODF-PARAM-BLOCK-CTORS.md) |
| `0x2f6a5f` | `0x18cb8` | FUN_00df8cb8 | [T-335-0x18cb8-FUN_00df8cb8.md](T-335-0x18cb8-FUN_00df8cb8.md) |
| `0x2f6a76` | `0x1f2733` | FUN_00fd2733 | [CORE-OBJ76.md](CORE-OBJ76.md) |
| `0x2f6a81` | `0x1650f` | FUN_00df650f | [T-489-0x1650f-FUN_00df650f.md](T-489-0x1650f-FUN_00df650f.md) |
| `0x2f6a9a` | `0x16a9f8` | FUN_00f4a9f8 | [T-206-0x16a9f8-FUN_00f4a9f8.md](T-206-0x16a9f8-FUN_00f4a9f8.md) |
| `0x2f6aac` | `0x16406` | FUN_00df6406 | [T-165-0x16406-FUN_00df6406.md](T-165-0x16406-FUN_00df6406.md) |
| `0x2f6ac9` | `0x555d0` | FUN_00e355d0 | [T-515-0x555d0-FUN_00e355d0.md](T-515-0x555d0-FUN_00e355d0.md) |
| `0x2f6ad8` | `0x120ed` | FUN_00df20ed | [STRING-STORAGE-RESET-0x120ed.md](STRING-STORAGE-RESET-0x120ed.md) |
| `0x2f6adf` | `0xf1a4d` | FUN_00ed1a4d | [T-158-0xf1a4d-FUN_00ed1a4d.md](T-158-0xf1a4d-FUN_00ed1a4d.md) |
| `0x2f6aee` | `0x38252` | FUN_00e18252 | [T-333-0x38252-FUN_00e18252.md](T-333-0x38252-FUN_00e18252.md) |
| `0x2f6af9` | `0x32f39a` | FUN_0110f39a | [T-499-0x32f39a-FUN_0110f39a.md](T-499-0x32f39a-FUN_0110f39a.md) |
| `0x2f6b1e` | `0x53800` | operator++ | — |
| `0x2f6b3c` | `0x3820d` | FUN_00e1820d | — |
| `0x2f6b41` | `0x382b2` | FUN_00e182b2 | [T-337-0x382b2-FUN_00e182b2.md](T-337-0x382b2-FUN_00e182b2.md) |
| `0x2f6b62` | `0x32d683` | FUN_0110d683 | [T-465-0x32d683-FUN_0110d683.md](T-465-0x32d683-FUN_0110d683.md) |
| `0x2f6b71` | `0x32d6a8` | FUN_0110d6a8 | [LOG-LINE-SINK-0x32d6a8.md](LOG-LINE-SINK-0x32d6a8.md) |
| `0x2f6b7d` | `0x32dd81` | FUN_0110dd81 | [ODF-PARAM-BLOCK-CTORS.md](ODF-PARAM-BLOCK-CTORS.md) |
| `0x2f6b91` | `0x16a8b3` | FUN_00f4a8b3 | [FUN3D-PARAMETERDB.md](FUN3D-PARAMETERDB.md) |
| `0x2f6bbf` | `0x16aad6` | FUN_00f4aad6 | [ODF-ATOI-0x16aad6.md](ODF-ATOI-0x16aad6.md) |
| `0x2f6bdc` | `0x16aad6` | FUN_00f4aad6 | [ODF-ATOI-0x16aad6.md](ODF-ATOI-0x16aad6.md) |
| `0x2f6c36` | `0xac68` | FUN_00deac68 | [T-379-0xac68-FUN_00deac68.md](T-379-0xac68-FUN_00deac68.md) |
| `0x2f6c44` | `0x32dd81` | FUN_0110dd81 | [ODF-PARAM-BLOCK-CTORS.md](ODF-PARAM-BLOCK-CTORS.md) |
| `0x2f6c69` | `0x16ac31` | FUN_00f4ac31 | [ODF-STRINGCOPY-0x16ac31.md](ODF-STRINGCOPY-0x16ac31.md) |
| `0x2f6c9c` | `0x16ac31` | FUN_00f4ac31 | [ODF-STRINGCOPY-0x16ac31.md](ODF-STRINGCOPY-0x16ac31.md) |
| `0x2f6cba` | `0x16406` | FUN_00df6406 | [T-165-0x16406-FUN_00df6406.md](T-165-0x16406-FUN_00df6406.md) |
| `0x2f6cd7` | `0x555d0` | FUN_00e355d0 | [T-515-0x555d0-FUN_00e355d0.md](T-515-0x555d0-FUN_00e355d0.md) |
| `0x2f6ce6` | `0x120ed` | FUN_00df20ed | [STRING-STORAGE-RESET-0x120ed.md](STRING-STORAGE-RESET-0x120ed.md) |
| `0x2f6d07` | `0x16aad6` | FUN_00f4aad6 | [ODF-ATOI-0x16aad6.md](ODF-ATOI-0x16aad6.md) |
| `0x2f6d34` | `0xac68` | FUN_00deac68 | [T-379-0xac68-FUN_00deac68.md](T-379-0xac68-FUN_00deac68.md) |
| `0x2f6d53` | `0x32dd81` | FUN_0110dd81 | [ODF-PARAM-BLOCK-CTORS.md](ODF-PARAM-BLOCK-CTORS.md) |
| `0x2f6d64` | `0x16ac31` | FUN_00f4ac31 | [ODF-STRINGCOPY-0x16ac31.md](ODF-STRINGCOPY-0x16ac31.md) |
| `0x2f6d82` | `0x16406` | FUN_00df6406 | [T-165-0x16406-FUN_00df6406.md](T-165-0x16406-FUN_00df6406.md) |
| `0x2f6d9f` | `0x555d0` | FUN_00e355d0 | [T-515-0x555d0-FUN_00e355d0.md](T-515-0x555d0-FUN_00e355d0.md) |
| `0x2f6dae` | `0x120ed` | FUN_00df20ed | [STRING-STORAGE-RESET-0x120ed.md](STRING-STORAGE-RESET-0x120ed.md) |
| `0x2f6df9` | `0x16a9f8` | FUN_00f4a9f8 | [T-206-0x16a9f8-FUN_00f4a9f8.md](T-206-0x16a9f8-FUN_00f4a9f8.md) |
| `0x2f6e1e` | `0x120b8` | basic_string<> | [T-335-0x120b8-basic_string__.md](T-335-0x120b8-basic_string__.md) |
| `0x2f6e2d` | `0xb23e` | FUN_00deb23e | [T-481-0xb23e-FUN_00deb23e.md](T-481-0xb23e-FUN_00deb23e.md) |
| `0x2f6e8f` | `0xb23e` | FUN_00deb23e | [T-481-0xb23e-FUN_00deb23e.md](T-481-0xb23e-FUN_00deb23e.md) |
| `0x2f6e99` | `0x2eaca0` | FUN_010caca0 | [CORE-MESH-OPEN.md](CORE-MESH-OPEN.md) |
| `0x2f6eae` | `0x16406` | FUN_00df6406 | [T-165-0x16406-FUN_00df6406.md](T-165-0x16406-FUN_00df6406.md) |
| `0x2f6ecc` | `0x54cf0` | FUN_00e34cf0 | [T-519-0x54cf0-FUN_00e34cf0.md](T-519-0x54cf0-FUN_00e34cf0.md) |
| `0x2f6ed6` | `0x54e70` | FUN_00e34e70 | [T-330-0x54e70-FUN_00e34e70.md](T-330-0x54e70-FUN_00e34e70.md) |
| `0x2f6ee3` | `0xb23e` | FUN_00deb23e | [T-481-0xb23e-FUN_00deb23e.md](T-481-0xb23e-FUN_00deb23e.md) |
| `0x2f6ee9` | `0x6502c` | FUN_00e4502c | [T-178-0x6502c-FUN_00e4502c.md](T-178-0x6502c-FUN_00e4502c.md) |
| `0x2f6efd` | `0x120ed` | FUN_00df20ed | [STRING-STORAGE-RESET-0x120ed.md](STRING-STORAGE-RESET-0x120ed.md) |
| `0x2f6f0d` | `0x16406` | FUN_00df6406 | [T-165-0x16406-FUN_00df6406.md](T-165-0x16406-FUN_00df6406.md) |
| `0x2f6f23` | `0x16406` | FUN_00df6406 | [T-165-0x16406-FUN_00df6406.md](T-165-0x16406-FUN_00df6406.md) |
| `0x2f6f49` | `0x54cf0` | FUN_00e34cf0 | [T-519-0x54cf0-FUN_00e34cf0.md](T-519-0x54cf0-FUN_00e34cf0.md) |
| `0x2f6f53` | `0x54e70` | FUN_00e34e70 | [T-330-0x54e70-FUN_00e34e70.md](T-330-0x54e70-FUN_00e34e70.md) |
| `0x2f6f5e` | `0x55120` | FUN_00e35120 | [T-333-0x55120-FUN_00e35120.md](T-333-0x55120-FUN_00e35120.md) |
| `0x2f6f69` | `0x120ed` | FUN_00df20ed | [STRING-STORAGE-RESET-0x120ed.md](STRING-STORAGE-RESET-0x120ed.md) |
| `0x2f6f74` | `0x120ed` | FUN_00df20ed | [STRING-STORAGE-RESET-0x120ed.md](STRING-STORAGE-RESET-0x120ed.md) |
| `0x2f6f83` | `0x120ed` | FUN_00df20ed | [STRING-STORAGE-RESET-0x120ed.md](STRING-STORAGE-RESET-0x120ed.md) |
| `0x2f6f8e` | `0x1650f` | FUN_00df650f | [T-489-0x1650f-FUN_00df650f.md](T-489-0x1650f-FUN_00df650f.md) |
| `0x2f6fa7` | `0x2f2c30` | FUN_010d2c30 | — |
| `0x2f6fac` | `0x217b63` | FUN_00ff7b63 | [T-321-0x217b63-FUN_00ff7b63.md](T-321-0x217b63-FUN_00ff7b63.md) |
| `0x2f6fc3` | `0xed3eb` | FUN_00ecd3eb | [T-319-0xed3eb-FUN_00ecd3eb.md](T-319-0xed3eb-FUN_00ecd3eb.md) |
| `0x2f6fe0` | `0x32d683` | FUN_0110d683 | [T-465-0x32d683-FUN_0110d683.md](T-465-0x32d683-FUN_0110d683.md) |
| `0x2f6fef` | `0x32d6a8` | FUN_0110d6a8 | [LOG-LINE-SINK-0x32d6a8.md](LOG-LINE-SINK-0x32d6a8.md) |
| `0x2f6ffd` | `0x38252` | FUN_00e18252 | [T-333-0x38252-FUN_00e18252.md](T-333-0x38252-FUN_00e18252.md) |
| `0x2f7008` | `0x54c80` | FUN_00e34c80 | [T-329-0x54c80-FUN_00e34c80.md](T-329-0x54c80-FUN_00e34c80.md) |
| `0x2f7013` | `0x54320` | FUN_00e34320 | [T-329-0x54320-FUN_00e34320.md](T-329-0x54320-FUN_00e34320.md) |
| `0x2f701e` | `0x54320` | FUN_00e34320 | [T-329-0x54320-FUN_00e34320.md](T-329-0x54320-FUN_00e34320.md) |
| `0x2f7029` | `0x38252` | FUN_00e18252 | [T-333-0x38252-FUN_00e18252.md](T-333-0x38252-FUN_00e18252.md) |
| `0x2f7040` | `0x72e4c` | __security_check_cookie | [SECURITY-CHECK-COOKIE-0x72e4c.md](SECURITY-CHECK-COOKIE-0x72e4c.md) |

Referenced strings (exact):

- `targetType` at `0x1186084`
- `Sun Feb 25 22:01:34 2018` at `0x118b598`
- `Sun Feb 25 13:10:45 2018` at `0x1190d44`
- `e:\bigboat\bz2\source\audio\oggmanager.cpp` at `0x1191c54`
- `OggManager::Release index %d is not playing` at `0x1191f5c`
- `OggManager::Release index %d has NO pStreamingSound but is playing. Attempting to fix` at `0x1191f88`
- `missions.odf` at `0x119764c`
- `ISDF %d` at `0x1198f68`
- `techGeom%d` at `0x1199078`
- `TileTexture%d` at `0x11c4fd8`
- `WaterTexture%d` at `0x11c5a58`
- `BumpTexture%d` at `0x11c5aa0`
- `attackType%d` at `0x11c5ed8`
- `buildType%d` at `0x11c6430`
- `unitType%d` at `0x11c8d00`
- `Plan%d, ` at `0x11c9a58`
- `plans%d` at `0x11c9a64`
- `planConditionClass` at `0x11c9cf8`
- `e:\bigboat\bz2\source\core\graphics\regenassets.cpp` at `0x11d12ec`
- `*.odf` at `0x11d1334`
- `recurse` at `0x11d15a4`
- `game.bakeassets: Loading objects from limited directories including %ls (%s)` at `0x11d15c0`
- `single` at `0x11d1610`
- `*.sky` at `0x11d1618`
- `game.bakeassets: Loading objects from all asset directories` at `0x11d1620`
- `Loading Terrain File %s` at `0x11d165c`
- `*.trn` at `0x11d1674`
- `Loading Water File %s` at `0x11d167c`
- `*.wat` at `0x11d1694`
- `Loading AI Plan File %s` at `0x11d169c`
- `*.aip` at `0x11d16b4`
- `SCION %d` at `0x11d16bc`
- `Loading models from missions.odf` at `0x11d16c8`
- `RegenAssets done` at `0x11d1718`

## `0x2f7050` — texture_load_driver (5,308 bytes)

Inventory name `FUN_010d7050`; body SHA-256 `cb971876c2717ed16fd96fa17f9d6c6800a5533e594a2c55ac4366c596ddd9df`;
1330 decoded instructions over 5,308 bytes;
59 direct and 58 indirect call sites.

Direct callers: `0x19357b`, `0x193668`.

The texture-loading driver. It logs `Loading textures from all asset directories`, selects `.dds` files,
and shares the `game.bakeassets: Loading objects from limited directories including %ls (%s)` path with
the other driver.
It stops Ogg slots through the documented `0xf5a61` and the helpers `0xf36c4` and `0xf3723`, then ends in
the `__security_check_cookie` call. Its 1,330 instructions are a loading sequence whose individual
helpers are not interpreted here.

Direct call edges:

| site | target | inventory name | already documented by |
|---|---|---|---|
| `0x2f7066` | `0x74530` | __alloca_probe | — |
| `0x2f70d6` | `0xf36c4` | FUN_00ed36c4 | [T-245-0xf36c4-FUN_00ed36c4.md](T-245-0xf36c4-FUN_00ed36c4.md) |
| `0x2f70ec` | `0xef294` | FUN_00ecf294 | [T-331-0xef294-FUN_00ecf294.md](T-331-0xef294-FUN_00ecf294.md) |
| `0x2f7111` | `0xf5a61` | FUN_00ed5a61 | [AUDIO-OGGMANAGER.md](AUDIO-OGGMANAGER.md) |
| `0x2f7141` | `0xf5a61` | FUN_00ed5a61 | [AUDIO-OGGMANAGER.md](AUDIO-OGGMANAGER.md) |
| `0x2f719e` | `0xf36c4` | FUN_00ed36c4 | [T-245-0xf36c4-FUN_00ed36c4.md](T-245-0xf36c4-FUN_00ed36c4.md) |
| `0x2f71b4` | `0xef294` | FUN_00ecf294 | [T-331-0xef294-FUN_00ecf294.md](T-331-0xef294-FUN_00ecf294.md) |
| `0x2f7284` | `0xf5a61` | FUN_00ed5a61 | [AUDIO-OGGMANAGER.md](AUDIO-OGGMANAGER.md) |
| `0x2f72f5` | `0xf36c4` | FUN_00ed36c4 | [T-245-0xf36c4-FUN_00ed36c4.md](T-245-0xf36c4-FUN_00ed36c4.md) |
| `0x2f7306` | `0xf3723` | FUN_00ed3723 | [T-245-0xf3723-FUN_00ed3723.md](T-245-0xf3723-FUN_00ed3723.md) |
| `0x2f736d` | `0xf5a61` | FUN_00ed5a61 | [AUDIO-OGGMANAGER.md](AUDIO-OGGMANAGER.md) |
| `0x2f743e` | `0xf5a61` | FUN_00ed5a61 | [AUDIO-OGGMANAGER.md](AUDIO-OGGMANAGER.md) |
| `0x2f7498` | `0x32d6a8` | FUN_0110d6a8 | [LOG-LINE-SINK-0x32d6a8.md](LOG-LINE-SINK-0x32d6a8.md) |
| `0x2f7514` | `0x7458d` | memset | — |
| `0x2f755a` | `0x32d6a8` | FUN_0110d6a8 | [LOG-LINE-SINK-0x32d6a8.md](LOG-LINE-SINK-0x32d6a8.md) |
| `0x2f75a8` | `0x7458d` | memset | — |
| `0x2f75b6` | `0x126df` | FUN_00df26df | [T-428-0x126df-FUN_00df26df.md](T-428-0x126df-FUN_00df26df.md) |
| `0x2f75cf` | `0x72ea4` | free | — |
| `0x2f789c` | `0xedc21` | FUN_00ecdc21 | [T-319-0xedc21-FUN_00ecdc21.md](T-319-0xedc21-FUN_00ecdc21.md) |
| `0x2f78c0` | `0x391e8` | FUN_00e191e8 | [T-337-0x391e8-FUN_00e191e8.md](T-337-0x391e8-FUN_00e191e8.md) |
| `0x2f78f3` | `0x72e5d` | FUN_00e52e5d | [OPERATOR-NEW-0x72e5d.md](OPERATOR-NEW-0x72e5d.md) |
| `0x2f793a` | `0x72e5d` | FUN_00e52e5d | [OPERATOR-NEW-0x72e5d.md](OPERATOR-NEW-0x72e5d.md) |
| `0x2f7987` | `0x54b80` | FUN_00e34b80 | [T-333-0x54b80-FUN_00e34b80.md](T-333-0x54b80-FUN_00e34b80.md) |
| `0x2f799d` | `0x55a90` | FUN_00e35a90 | [T-333-0x55a90-FUN_00e35a90.md](T-333-0x55a90-FUN_00e35a90.md) |
| `0x2f79b5` | `0x56030` | FUN_00e36030 | [T-491-0x56030-FUN_00e36030.md](T-491-0x56030-FUN_00e36030.md) |
| `0x2f7a1d` | `0x32d6a8` | FUN_0110d6a8 | [LOG-LINE-SINK-0x32d6a8.md](LOG-LINE-SINK-0x32d6a8.md) |
| `0x2f7a34` | `0xb2b8` | FID_conflict:_Tidy_deallocate | [CONTAINER-STRING16-TIDY-0xb2b8.md](CONTAINER-STRING16-TIDY-0xb2b8.md) |
| `0x2f7a46` | `0xb2b8` | FID_conflict:_Tidy_deallocate | [CONTAINER-STRING16-TIDY-0xb2b8.md](CONTAINER-STRING16-TIDY-0xb2b8.md) |
| `0x2f7a6c` | `0x55400` | FUN_00e35400 | [T-333-0x55400-FUN_00e35400.md](T-333-0x55400-FUN_00e35400.md) |
| `0x2f7aaa` | `0x32d6a8` | FUN_0110d6a8 | [LOG-LINE-SINK-0x32d6a8.md](LOG-LINE-SINK-0x32d6a8.md) |
| `0x2f7afc` | `0x55450` | FUN_00e35450 | [T-300-0x55450-FUN_00e35450.md](T-300-0x55450-FUN_00e35450.md) |
| `0x2f7b22` | `0x72e5d` | FUN_00e52e5d | [OPERATOR-NEW-0x72e5d.md](OPERATOR-NEW-0x72e5d.md) |
| `0x2f7c82` | `0xf1a4d` | FUN_00ed1a4d | [T-158-0xf1a4d-FUN_00ed1a4d.md](T-158-0xf1a4d-FUN_00ed1a4d.md) |
| `0x2f7cf3` | `0x32db2c` | FUN_0110db2c | [T-523-0x32db2c-FUN_0110db2c.md](T-523-0x32db2c-FUN_0110db2c.md) |
| `0x2f7d36` | `0xb19f` | FUN_00deb19f | [T-489-0xb19f-FUN_00deb19f.md](T-489-0xb19f-FUN_00deb19f.md) |
| `0x2f7edd` | `0xb2b8` | FID_conflict:_Tidy_deallocate | [CONTAINER-STRING16-TIDY-0xb2b8.md](CONTAINER-STRING16-TIDY-0xb2b8.md) |
| `0x2f7f02` | `0x72e5d` | FUN_00e52e5d | [OPERATOR-NEW-0x72e5d.md](OPERATOR-NEW-0x72e5d.md) |
| `0x2f7f38` | `0x57110` | FUN_00e37110 | [T-332-0x57110-FUN_00e37110.md](T-332-0x57110-FUN_00e37110.md) |
| `0x2f7f4d` | `0x56030` | FUN_00e36030 | [T-491-0x56030-FUN_00e36030.md](T-491-0x56030-FUN_00e36030.md) |
| `0x2f7fae` | `0x53800` | operator++ | — |
| `0x2f7fd7` | `0x54320` | FUN_00e34320 | [T-329-0x54320-FUN_00e34320.md](T-329-0x54320-FUN_00e34320.md) |
| `0x2f8157` | `0x121d8` | FUN_00df21d8 | [T-335-0x121d8-FUN_00df21d8.md](T-335-0x121d8-FUN_00df21d8.md) |
| `0x2f8189` | `0x24ca6` | FUN_00e04ca6 | [T-323-0x24ca6-FUN_00e04ca6.md](T-323-0x24ca6-FUN_00e04ca6.md) |
| `0x2f81ba` | `0x24ca6` | FUN_00e04ca6 | [T-323-0x24ca6-FUN_00e04ca6.md](T-323-0x24ca6-FUN_00e04ca6.md) |
| `0x2f81ec` | `0xb26e` | FUN_00deb26e | [CONTAINER-SIZED-DEALLOCATE-0xb26e.md](CONTAINER-SIZED-DEALLOCATE-0xb26e.md) |
| `0x2f8252` | `0x121d8` | FUN_00df21d8 | [T-335-0x121d8-FUN_00df21d8.md](T-335-0x121d8-FUN_00df21d8.md) |
| `0x2f8276` | `0x555f0` | FUN_00e355f0 | [T-330-0x555f0-FUN_00e355f0.md](T-330-0x555f0-FUN_00e355f0.md) |
| `0x2f8292` | `0xb26e` | FUN_00deb26e | [CONTAINER-SIZED-DEALLOCATE-0xb26e.md](CONTAINER-SIZED-DEALLOCATE-0xb26e.md) |
| `0x2f82d9` | `0x2c2100` | FUN_010a2100 | [T-169-0x2c2100-FUN_010a2100.md](T-169-0x2c2100-FUN_010a2100.md) |
| `0x2f82e8` | `0xf1a4d` | FUN_00ed1a4d | [T-158-0xf1a4d-FUN_00ed1a4d.md](T-158-0xf1a4d-FUN_00ed1a4d.md) |
| `0x2f83b8` | `0x2c2310` | FUN_010a2310 | [T-169-0x2c2310-FUN_010a2310.md](T-169-0x2c2310-FUN_010a2310.md) |
| `0x2f841d` | `0x217b63` | FUN_00ff7b63 | [T-321-0x217b63-FUN_00ff7b63.md](T-321-0x217b63-FUN_00ff7b63.md) |
| `0x2f8434` | `0x53800` | operator++ | — |
| `0x2f84be` | `0xf3769` | FUN_00ed3769 | [T-335-0xf3769-FUN_00ed3769.md](T-335-0xf3769-FUN_00ed3769.md) |
| `0x2f84ce` | `0xedc8a` | FUN_00ecdc8a | [T-319-0xedc8a-FUN_00ecdc8a.md](T-319-0xedc8a-FUN_00ecdc8a.md) |
| `0x2f84d9` | `0x54320` | FUN_00e34320 | [T-329-0x54320-FUN_00e34320.md](T-329-0x54320-FUN_00e34320.md) |
| `0x2f84e4` | `0x54320` | FUN_00e34320 | [T-329-0x54320-FUN_00e34320.md](T-329-0x54320-FUN_00e34320.md) |
| `0x2f84ef` | `0x38252` | FUN_00e18252 | [T-333-0x38252-FUN_00e18252.md](T-333-0x38252-FUN_00e18252.md) |
| `0x2f8507` | `0x72e4c` | __security_check_cookie | [SECURITY-CHECK-COOKIE-0x72e4c.md](SECURITY-CHECK-COOKIE-0x72e4c.md) |

Referenced strings (exact):

- `Sun Feb 25 22:01:34 2018` at `0x118b598`
- `Sun Feb 25 13:10:45 2018` at `0x1190d44`
- `e:\bigboat\bz2\source\audio\oggmanager.cpp` at `0x1191c54`
- `OggManager::Release index %d is not playing` at `0x1191f5c`
- `OggManager::Release index %d has NO pStreamingSound but is playing. Attempting to fix` at `0x1191f88`
- `.dds` at `0x1198fd4`
- `e:\bigboat\bz2\source\core\graphics\regenassets.cpp` at `0x11d12ec`
- `recurse` at `0x11d15a4`
- `game.bakeassets: Loading objects from limited directories including %ls (%s)` at `0x11d15c0`
- `single` at `0x11d1610`
- `Loading textures from all asset directories` at `0x11d16ec`

## Limits

- These bodies are bound to oggmanager.cpp by a __FILE__ reference, but their literals name asset regeneration; they are not claimed as OggManager semantics.
- The pages contract the measured surface, not the full control flow of 2,504 and 1,330 instructions.
- Helper contracts (0x54b80, 0x55400, 0x56030, 0x57110, 0xb2b8 and the release helpers) are not established here.

<!-- procedure-contracts:0x2f48d0 0x2f7050 -->
