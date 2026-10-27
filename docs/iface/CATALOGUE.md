# Engine 2.0.185 command and variable catalogue

Reviewed 2026-10-27. [Reading guide and provenance](SOURCES.md). [Console usage](CONSOLE.md).

This is a static inventory of registrations and CFG uses, not a dump from a running registry. A listed command can still be unavailable in the current game state. A CFG-only name may be a variable, a dynamic command, a mod extension, or an invalid invocation.

Machine-readable records, all call sites, CFG invocations and source hashes: [catalogue.json](catalogue.json).

Coverage: **447 registered command names**, **326 registered typed variables**, **651 additional CFG-only names**, from 203 CFG files and 14,117 indexed engine functions.

## Registered commands

### ?

| Name | Kind / evidence | Location |
| --- | --- | --- |
| `?` | command | RVA `0x6b62a` |

### ai

| Name | Kind / evidence | Location |
| --- | --- | --- |
| `ai.addscrap` | command | RVA `0xa1d1e` |
| `ai.autopilot` | command | RVA `0xa1d29` |
| `ai.calccliffs` | command | RVA `0xa1cfd` |
| `ai.controltest` | command | RVA `0xa1d08` |
| `ai.setplan` | command | RVA `0xa1d13` |

### audio

| Name | Kind / evidence | Location |
| --- | --- | --- |
| `audio.list` | command | RVA `0xefd00` |
| `audio.purge` | command | RVA `0xefd0c` |

### bind

| Name | Kind / evidence | Location |
| --- | --- | --- |
| `bind` | command | RVA `0x6b635` |

### bump

| Name | Kind / evidence | Location |
| --- | --- | --- |
| `bump.toggle` | command | RVA `0x6bd41` |

### chrome

| Name | Kind / evidence | Location |
| --- | --- | --- |
| `chrome.color` | command | RVA `0x6bd62` |
| `chrome.texture` | command | RVA `0x6bd57` |
| `chrome.toggle` | command | RVA `0x6bd4c` |

### console

| Name | Kind / evidence | Location |
| --- | --- | --- |
| `console.dump` | command | RVA `0x33749a` |

### control

| Name | Kind / evidence | Location |
| --- | --- | --- |
| `control.base.nav` | command | RVA `0x1969a6`; `stock/config/game/bzgame_base.cfg:87` |
| `control.base.none` | command | RVA `0x19699b` |
| `control.base.set1` | command | RVA `0x1969b1`; `stock/config/game/bzgame_base.cfg:144` |
| `control.base.set2` | command | RVA `0x1969bc`; `stock/config/game/bzgame_base.cfg:201` |
| `control.base.set3` | command | RVA `0x1969c7`; `stock/config/game/bzgame_base.cfg:258` |
| `control.base.set4` | command | RVA `0x1969d2` |
| `control.base.set5` | command | RVA `0x1969dd` |
| `control.base.set6` | command | RVA `0x1969eb` |
| `control.base.set7` | command | RVA `0x1969f6` |
| `control.base.set8` | command | RVA `0x196a01` |
| `control.base.set9` | command | RVA `0x196a0c` |
| `control.command.action.trigger` | command | RVA `0x19e2a1`; `stock/config/game/bzgame_command.cfg:368` |
| `control.command.cancel` | command | RVA `0x19e37c`; `stock/config/game/bzgame_command.cfg:408` |
| `control.command.delete` | command | RVA `0x19e544` |
| `control.command.teamswitchrole` | command | RVA `0x19e52a`; `stock/config/escape/bznopause_game.cfg:607` |
| `control.factory.exit` | command | RVA `0x1a04f5`; `stock/config/game/bzgame_factory.cfg:287` |
| `control.factory.reset` | command | RVA `0x1a0500`; `stock/config/game/bzgame_factory.cfg:292` |
| `control.group.dump` | command | RVA `0x1a3eb7` |
| `control.satellite.exit` | command | RVA `0x1b24c7`; `stock/config/game/bzgame_satellite.cfg:67` |

### debug

| Name | Kind / evidence | Location |
| --- | --- | --- |
| `debug.assetcrcs` | command | RVA `0x6b67a` |
| `debug.boundingbox` | command | RVA `0x6b6a6` |
| `debug.bump` | command | RVA `0x6b69b` |
| `debug.collisions` | command | RVA `0x6b685` |
| `debug.playerinfo` | command | RVA `0x6b690` |

### dome

| Name | Kind / evidence | Location |
| --- | --- | --- |
| `dome.ambient` | command | RVA `0x6ba74` |
| `dome.azim` | command | RVA `0x6bac4` |
| `dome.distance` | command | RVA `0x6bacf` |
| `dome.height` | command | RVA `0x6bab6` |
| `dome.light.description` | command | RVA `0x6bae5` |
| `dome.light.position` | command | RVA `0x6baf0` |
| `dome.light.select` | command | RVA `0x6bada` |
| `dome.name` | command | RVA `0x6ba7f`; `stock/config/editor/bzeditor_sky.cfg:5882` |
| `dome.radius` | command | RVA `0x6baa0` |
| `dome.type` | command | RVA `0x6baab` |
| `dome.uv` | command | RVA `0x6ba8a` |
| `dome.uvspeed` | command | RVA `0x6ba95` |

### editor

| Name | Kind / evidence | Location |
| --- | --- | --- |
| `editor.accept` | command | RVA `0x108908` |
| `editor.color.fill` | command | RVA `0x10724a`; `stock/config/editor/bzeditor_color.cfg:434` |
| `editor.color.mode.blend` | command | RVA `0x107319`; `stock/config/editor/bzeditor_color.cfg:410` |
| `editor.color.mode.eyedrop` | command | RVA `0x107324`; `stock/config/editor/bzeditor_color.cfg:415` |
| `editor.color.mode.paint` | command | RVA `0x1072f8`; `stock/config/editor/bzeditor_color.cfg:395` |
| `editor.color.mode.raise` | command | RVA `0x10730e`; `stock/config/editor/bzeditor_color.cfg:405` |
| `editor.color.mode.spray` | command | RVA `0x107303`; `stock/config/editor/bzeditor_color.cfg:400` |
| `editor.color.shape.bell` | command | RVA `0x1072de`; `stock/config/editor/bzeditor_color.cfg:390` |
| `editor.color.shape.circle` | command | RVA `0x1072c8`; `stock/config/editor/bzeditor_color.cfg:380` |
| `editor.color.shape.cone` | command | RVA `0x1072d3`; `stock/config/editor/bzeditor_color.cfg:385` |
| `editor.color.shape.square` | command | RVA `0x1072bd`; `stock/config/editor/bzeditor_color.cfg:375` |
| `editor.environ.export` | command | RVA `0x1084ea`; `stock/config/editor/bzeditor_environ.cfg:242` |
| `editor.environ.mode.erase` | command | RVA `0x108521`; `stock/config/editor/bzeditor_environ.cfg:257` |
| `editor.environ.mode.eyedrop` | command | RVA `0x10852c`; `stock/config/editor/bzeditor_environ.cfg:262` |
| `editor.environ.mode.place` | command | RVA `0x108516`; `stock/config/editor/bzeditor_environ.cfg:252` |
| `editor.environ.mode.select` | command | RVA `0x108537`; `stock/config/editor/bzeditor_environ.cfg:267` |
| `editor.height.fill` | command | RVA `0x10a7f3`; `stock/config/editor/bzeditor_height.cfg:366` |
| `editor.height.mode.blend` | command | RVA `0x10a8c2`; `stock/config/editor/bzeditor_height.cfg:410` |
| `editor.height.mode.eyedrop` | command | RVA `0x10a8cd`; `stock/config/editor/bzeditor_height.cfg:415` |
| `editor.height.mode.paint` | command | RVA `0x10a8a1`; `stock/config/editor/bzeditor_height.cfg:395` |
| `editor.height.mode.raise` | command | RVA `0x10a8b7`; `stock/config/editor/bzeditor_height.cfg:405` |
| `editor.height.mode.spray` | command | RVA `0x10a8ac`; `stock/config/editor/bzeditor_height.cfg:400` |
| `editor.height.shape.bell` | command | RVA `0x10a887`; `stock/config/editor/bzeditor_height.cfg:390` |
| `editor.height.shape.circle` | command | RVA `0x10a871`; `stock/config/editor/bzeditor_height.cfg:380` |
| `editor.height.shape.cone` | command | RVA `0x10a87c`; `stock/config/editor/bzeditor_height.cfg:385` |
| `editor.height.shape.square` | command | RVA `0x10a866`; `stock/config/editor/bzeditor_height.cfg:375` |
| `editor.object.mode.erase` | command | RVA `0x10ca58`; `stock/config/editor/bzeditor_object.cfg:482` |
| `editor.object.mode.eyedrop` | command | RVA `0x10ca6e`; `stock/config/editor/bzeditor_object.cfg:487` |
| `editor.object.mode.move` | command | RVA `0x10ca63`; `stock/config/editor/bzeditor_object.cfg:492` |
| `editor.object.mode.place` | command | RVA `0x10ca4d`; `stock/config/editor/bzeditor_object.cfg:477` |
| `editor.redo` | command | RVA `0x108929`; `stock/config/editor/bzeditor.cfg:306` |
| `editor.reject` | command | RVA `0x108913` |
| `editor.texture.fill` | command | RVA `0x10f19d`; `stock/config/editor/bzeditor_texture.cfg:839` |
| `editor.texture.mode.blend` | command | RVA `0x10f267`; `stock/config/editor/bzeditor_texture.cfg:829` |
| `editor.texture.mode.eyedrop` | command | RVA `0x10f272`; `stock/config/editor/bzeditor_texture.cfg:834` |
| `editor.texture.mode.paint` | command | RVA `0x10f246`; `stock/config/editor/bzeditor_texture.cfg:814` |
| `editor.texture.mode.raise` | command | RVA `0x10f25c`; `stock/config/editor/bzeditor_texture.cfg:824` |
| `editor.texture.mode.spray` | command | RVA `0x10f251`; `stock/config/editor/bzeditor_texture.cfg:819` |
| `editor.texture.shape.bell` | command | RVA `0x10f22c`; `stock/config/editor/bzeditor_texture.cfg:809` |
| `editor.texture.shape.circle` | command | RVA `0x10f216`; `stock/config/editor/bzeditor_texture.cfg:799` |
| `editor.texture.shape.cone` | command | RVA `0x10f221`; `stock/config/editor/bzeditor_texture.cfg:804` |
| `editor.texture.shape.square` | command | RVA `0x10f20b`; `stock/config/editor/bzeditor_texture.cfg:794` |
| `editor.undo` | command | RVA `0x10891e`; `stock/config/editor/bzeditor.cfg:284` |
| `editor.water.diffusecolor` | command | RVA `0x11034f` |
| `editor.water.emissivecolor` | command | RVA `0x110370` |
| `editor.water.reflectioncolor` | command | RVA `0x11037b` |
| `editor.water.specularcolor` | command | RVA `0x11035a` |
| `editor.water.specularpower` | command | RVA `0x110365` |

### exec

| Name | Kind / evidence | Location |
| --- | --- | --- |
| `exec` | command | RVA `0x6b64b` |

### fog

| Name | Kind / evidence | Location |
| --- | --- | --- |
| `fog.current` | command | RVA `0x6bb11` |
| `fog.density` | command | RVA `0x6bb35` |
| `fog.height` | command | RVA `0x6bb4b`; `stock/config/editor/bzeditor_fog.cfg:310` |
| `fog.new` | command | RVA `0x6bafb` |
| `fog.position` | command | RVA `0x6bb1f` |
| `fog.radius` | command | RVA `0x6bb2a` |
| `fog.select` | command | RVA `0x6bb06` |
| `fog.toggle` | command | RVA `0x6bb40` |
| `fog.userPosition` | command | RVA `0x6bb85` |
| `fog.water.color` | command | RVA `0x6bb56`; `stock/config/editor/bzeditor_water.cfg:9103` |
| `fog.water.depth` | command | RVA `0x6bb6c`; `stock/config/editor/bzeditor_water.cfg:9016` |
| `fog.water.enable` | command | RVA `0x6bb7a` |
| `fog.water.visibility` | command | RVA `0x6bb61`; `stock/config/editor/bzeditor_water.cfg:8972` |

### game

| Name | Kind / evidence | Location |
| --- | --- | --- |
| `game.altremotepredict` | command | RVA `0x193a68` |
| `game.asciisave` | command | RVA `0x1939be` |
| `game.badturnhack` | command | RVA `0x193a73` |
| `game.bakeassets` | command | RVA `0x193958` |
| `game.bakeshaders` | command | RVA `0x193963` |
| `game.baketextures` | command | RVA `0x193971` |
| `game.binsave` | command | RVA `0x1939cc` |
| `game.cheat` | command | RVA `0x19394d` |
| `game.clearobjectives` | command | RVA `0x193a5d`; `stock/config/game/bzgame_keys.cfg:85` |
| `game.debugaip` | command | RVA `0x193992` |
| `game.framerate` | command | RVA `0x19392c` |
| `game.gofast` | command | RVA `0x193a26` |
| `game.histogram` | command | RVA `0x193a3c` |
| `game.load` | command | RVA `0x193916`; `stock/config/editor/bzeditor.cfg:240` |
| `game.memstats` | command | RVA `0x19399d` |
| `game.multiworld` | command | RVA `0x193987` |
| `game.oldordpath` | command | RVA `0x193a81` |
| `game.pause` | command | RVA `0x193937` |
| `game.playsound` | command | RVA `0x193a52` |
| `game.quicksave` | command | RVA `0x193a8c`; `stock/config/game/bzgame_keys.cfg:121` |
| `game.repeataudio` | command | RVA `0x193942` |
| `game.save` | command | RVA `0x193921`; `stock/config/editor/bzeditor.cfg:847` |
| `game.setdefaultcolors` | command | RVA `0x193a97` |
| `game.setgameprefscolors` | command | RVA `0x193aa2` |
| `game.setservercolors` | command | RVA `0x193aad` |
| `game.shellmap` | command | RVA `0x19397c` |
| `game.swapteamcolors` | command | RVA `0x193ab8` |
| `game.teamcolors` | command | RVA `0x193a47` |
| `game.threadingmode` | command | RVA `0x193ac3` |
| `game.threadtiming` | command | RVA `0x193ace` |
| `game.tps` | command | RVA `0x1939b3` |
| `game.whatTime` | command | RVA `0x193a31` |
| `game.worldCount` | command | RVA `0x1939a8` |

### help

| Name | Kind / evidence | Location |
| --- | --- | --- |
| `help` | command | RVA `0x6b61f` |

### iam

| Name | Kind / evidence | Location |
| --- | --- | --- |
| `iam.gsutty` | command | RVA `0x6b847` |

### iface

| Name | Kind / evidence | Location |
| --- | --- | --- |
| `iface.activate` | command | RVA `0x314f84`; `stock/config/editor/bzeditor_enter.cfg:4` |
| `iface.closedialog` | command | RVA `0x314fa5` |
| `iface.deactivate` | command | RVA `0x314f8f`; `stock/config/editor/bzeditor_exit.cfg:4` |
| `iface.fadein` | command | RVA `0x314f6e`; `stock/config/shell/bzshell_init.cfg:12` |
| `iface.fadeout` | command | RVA `0x314f79` |
| `iface.listclasses` | command | RVA `0x314fb0` |
| `iface.listcontrols` | command | RVA `0x314fbb` |
| `iface.screenshot` | command | RVA `0x314fc9`; `stock/config/game/bzgame_keys.cfg:117` |
| `iface.setlocale` | command | RVA `0x314fd4` |
| `iface.setnativeres` | command | RVA `0x314fdf` |
| `iface.toggleactive` | command | RVA `0x314f9a` |

### inputbind

| Name | Kind / evidence | Location |
| --- | --- | --- |
| `inputbind.load` | command | RVA `0x195a99`; `stock/config/escape/bzescape_input_default.cfg:53` |

### keybind

| Name | Kind / evidence | Location |
| --- | --- | --- |
| `keybind.dump` | command | RVA `0x322a5a` |
| `keybind.hold` | command | RVA `0x322a70` |
| `keybind.names` | command | RVA `0x322a65` |
| `keybind.press` | command | RVA `0x322a7b` |

### ls

| Name | Kind / evidence | Location |
| --- | --- | --- |
| `ls` | command | RVA `0x6b614` |

### mission

| Name | Kind / evidence | Location |
| --- | --- | --- |
| `mission.abort` | command | RVA `0x11c2e3`; `stock/config/escape/bzescape.cfg:278` |
| `mission.delete` | command | RVA `0x11c31d`; `stock/config/escape/bzescape_load.cfg:145` |
| `mission.edit` | command | RVA `0x11c2b7`; `stock/config/game/bzgame_keys.cfg:55` |
| `mission.escape` | command | RVA `0x11c2cd`; `stock/config/escape/bznopause.cfg:265` |
| `mission.exit` | command | RVA `0x11c2fc`; `stock/config/game/bzgame_keys.cfg:81` |
| `mission.load` | command | RVA `0x11c312`; `stock/config/escape/bzescape_load.cfg:140` |
| `mission.pause` | command | RVA `0x11c2c2`; `stock/config/game/bzgame_keys.cfg:79` |
| `mission.reset` | command | RVA `0x11c2a1` |
| `mission.restart` | command | RVA `0x11c2ee`; `stock/config/escape/bzescape.cfg:284` |
| `mission.resume` | command | RVA `0x11c2d8`; `stock/config/escape/bzescape.cfg:290` |
| `mission.run` | command | RVA `0x11c2ac` |
| `mission.save` | command | RVA `0x11c307`; `stock/config/escape/bzescape_load.cfg:135` |

### network

| Name | Kind / evidence | Location |
| --- | --- | --- |
| `network.chatline.activate2` | command | RVA `0x1cefd2`; `stock/config/game/bzgame_keys.cfg:60` |
| `network.chatline.entered` | command | RVA `0x1cefa6`; `stock/config/escape/bznopause_game.cfg:387` |
| `network.chatline.entered_all` | command | RVA `0x1cefb1` |
| `network.chatline.entered_team` | command | RVA `0x1cefbc` |
| `network.chatline.ircentered` | command | RVA `0x1cefc7`; `stock/config/shell/bzshell_multi_irc.cfg:84` |
| `network.chattoggle` | command | RVA `0x1cef1d`; `stock/config/shell/bzshell_multi_join.cfg:483` |
| `network.downloadmap` | command | RVA `0x1cef57`; `stock/config/shell/bzshell_multi_warn_downloadmap.cfg:93` |
| `network.downloadpatch` | command | RVA `0x1cef28` |
| `network.enumsessions` | command | RVA `0x1ceecd`; `stock/config/shell/bzshell_multi_join.cfg:352` |
| `network.launch` | command | RVA `0x1ceeb7`; `stock/config/shell/bzshell_multi_clientoption.cfg:114` |
| `network.MapFilterStringEntered` | command | RVA `0x1cf027`; `stock/config/shell/bzshell_multi_option.cfg:745` |
| `network.masterserver` | command | RVA `0x1cef4c` |
| `network.nogamespyhelp` | command | RVA `0x1cef3e` |
| `network.openforums` | command | RVA `0x1cef33`; `stock/config/shell/bzshell_warn_crashlogged.cfg:83` |
| `network.quittomainmenu` | command | RVA `0x1ceec2`; `stock/config/shell/bzshell_multi.cfg:68` |
| `network.session.autorefreshoff` | command | RVA `0x1cf36b`; `stock/config/shell/bzshell_multi_join.cfg:393` |
| `network.session.autorefreshon` | command | RVA `0x1cf360`; `stock/config/shell/bzshell_multi_join.cfg:388` |
| `network.session.cancelpassword` | command | RVA `0x1cf38c`; `stock/config/shell/bzshell_multi_password.cfg:119` |
| `network.session.cancelscanning` | command | RVA `0x1cf355`; `stock/config/shell/bzshell_multi_scanning.cfg:64` |
| `network.session.changelockdown` | command | RVA `0x1cf32a`; `stock/config/escape/bznopause_game.cfg:674` |
| `network.session.clearautobans` | command | RVA `0x1cf3e7` |
| `network.session.closeextras` | command | RVA `0x1cf437`; `stock/config/shell/bzshell_multi_client_ctf.cfg:390` |
| `network.session.create` | command | RVA `0x1cf2f0`; `stock/config/shell/bzshell_multi_name.cfg:204` |
| `network.session.crunchteams` | command | RVA `0x1cf442`; `stock/config/shell/bzshell_multi_client_ffa2.cfg:832` |
| `network.session.endnext` | command | RVA `0x1cf2fb`; `stock/config/shell/bzshell_multi_end.cfg:60` |
| `network.session.gsoff` | command | RVA `0x1cf3f2` |
| `network.session.gson` | command | RVA `0x1cf3fd` |
| `network.session.guiban` | command | RVA `0x1cf3b0`; `stock/config/escape/bznopause_game.cfg:551` |
| `network.session.guihostmigrate` | command | RVA `0x1cf416`; `stock/config/escape/bznopause_game.cfg:678` |
| `network.session.guiignore` | command | RVA `0x1cf3bb`; `stock/config/escape/bznopause_game.cfg:472` |
| `network.session.guikick` | command | RVA `0x1cf3a2`; `stock/config/escape/bznopause_game.cfg:531` |
| `network.session.guimute` | command | RVA `0x1cf3d1`; `stock/config/escape/bznopause_game.cfg:349` |
| `network.session.guiunignore` | command | RVA `0x1cf3c6`; `stock/config/escape/bznopause_game.cfg:491` |
| `network.session.guiunmute` | command | RVA `0x1cf3dc`; `stock/config/escape/bznopause_game.cfg:368` |
| `network.session.join` | command | RVA `0x1cf309`; `stock/config/shell/bzshell_multi_join.cfg:472` |
| `network.session.joinip` | command | RVA `0x1cf314`; `stock/config/shell/bzshell_multi_joinip.cfg:167` |
| `network.session.leave` | command | RVA `0x1cf31f`; `stock/config/shell/bzshell_multi_clientoption.cfg:120` |
| `network.session.listoff` | command | RVA `0x1cf381`; `stock/config/shell/bzshell_multi_joinip.cfg:148` |
| `network.session.liston` | command | RVA `0x1cf376`; `stock/config/shell/bzshell_multi_joinip.cfg:153` |
| `network.session.mymodchanged` | command | RVA `0x1cf113`; `stock/config/shell/bzshell_multi.cfg:84` |
| `network.session.openextras` | command | RVA `0x1cf421`; `stock/config/shell/bzshell_multi_clientoption.cfg:191` |
| `network.session.opengameopts` | command | RVA `0x1cf42c`; `stock/config/shell/bzshell_multi_clientoption.cfg:170` |
| `network.session.showteamnames` | command | RVA `0x1cf40b`; `stock/config/shell/bzshell_multi_gameopts_client.cfg:218` |
| `network.session.switchcommandrole` | command | RVA `0x1cf397`; `stock/config/shell/bzshell_multi_team.cfg:358` |
| `network.session.togglescores` | command | RVA `0x1cf44d`; `stock/config/game/bzgame_keys.cfg:61` |
| `network.setoff` | command | RVA `0x1ceeac`; `stock/config/shell/bzshell_multi_clientoption.cfg:131` |
| `network.seton` | command | RVA `0x1ceea1`; `stock/config/shell/bzshell_multi.cfg:83` |
| `network.shell.joinA` | command | RVA `0x1cf03e` |
| `network.shell.joinB` | command | RVA `0x1cf049` |
| `network.shell.takedefense` | command | RVA `0x1cf054` |
| `network.sortmap` | command | RVA `0x1cef07`; `stock/config/shell/bzshell_multi_join.cfg:377` |
| `network.sortname` | command | RVA `0x1ceed8`; `stock/config/shell/bzshell_multi_join.cfg:357` |
| `network.sortping` | command | RVA `0x1ceef1`; `stock/config/shell/bzshell_multi_join.cfg:367` |
| `network.sortplayers` | command | RVA `0x1ceefc`; `stock/config/shell/bzshell_multi_join.cfg:372` |
| `network.sortpwd` | command | RVA `0x1ceee3`; `stock/config/shell/bzshell_multi_join.cfg:362` |
| `network.sorttype` | command | RVA `0x1cef12`; `stock/config/shell/bzshell_multi_join.cfg:382` |

### options

| Name | Kind / evidence | Location |
| --- | --- | --- |
| `options.graphics.pageactivate` | command | RVA `0x101c80`; `stock/config/escape/bzescape.cfg:235` |
| `options.graphics.resolution` | command | RVA `0x10218d` |
| `options.pauseentered` | command | RVA `0x1013e0`; `stock/config/escape/bzescape.cfg:189` |
| `options.play.saves` | command | RVA `0x1017be`; `stock/config/demo01_intro.cfg:223` |
| `options.playactive` | command | RVA `0x1013ee`; `stock/config/escape/bzescape_play.cfg:1135` |
| `options.save` | command | RVA `0x1013d5`; `stock/config/escape/bzescape.cfg:203` |

### quit

| Name | Kind / evidence | Location |
| --- | --- | --- |
| `quit` | command | RVA `0x6b609` |

### rain

| Name | Kind / evidence | Location |
| --- | --- | --- |
| `rain.blockSize` | command | RVA `0x6bbb1`; `stock/config/editor/bzeditor_rain.cfg:479` |
| `rain.color` | command | RVA `0x6bbeb`; `stock/config/editor/bzeditor_rain.cfg:2744` |
| `rain.count` | command | RVA `0x6bbd5`; `stock/config/editor/bzeditor_rain.cfg:555` |
| `rain.cutDist` | command | RVA `0x6bc17` |
| `rain.direction` | command | RVA `0x6bc01`; `stock/config/editor/bzeditor_rain.cfg:673` |
| `rain.domeColor` | command | RVA `0x6bc51` |
| `rain.enable` | command | RVA `0x6bb9b`; `stock/config/editor/bzeditor_rain.cfg:63` |
| `rain.info` | command | RVA `0x6bb90` |
| `rain.minDist` | command | RVA `0x6bc0c` |
| `rain.modulate` | command | RVA `0x6bbc7` |
| `rain.offPeriod` | command | RVA `0x6bc30`; `stock/config/editor/bzeditor_rain.cfg:846` |
| `rain.onPeriod` | command | RVA `0x6bc22`; `stock/config/editor/bzeditor_rain.cfg:771` |
| `rain.scaleFactor` | command | RVA `0x6bc46` |
| `rain.size` | command | RVA `0x6bbe0`; `stock/config/editor/bzeditor_rain.cfg:272` |
| `rain.speed` | command | RVA `0x6bbf6`; `stock/config/editor/bzeditor_rain.cfg:176` |
| `rain.texture` | command | RVA `0x6bbbc`; `stock/config/editor/bzeditor_rain.cfg:3620` |
| `rain.toggle` | command | RVA `0x6bba6`; `stock/config/editor/bzeditor_rain.cfg:99` |
| `rain.tranPeriod` | command | RVA `0x6bc3b`; `stock/config/editor/bzeditor_rain.cfg:922` |

### shell

| Name | Kind / evidence | Location |
| --- | --- | --- |
| `shell.addonmod.activate` | command | RVA `0x122dba`; `stock/config/shell/bzshell_addons.cfg:79` |
| `shell.addonmod.deactivate` | command | RVA `0x122dc6`; `stock/config/shell/bzshell_addons.cfg:145` |
| `shell.addonmod.Down` | command | RVA `0x122dde`; `stock/config/shell/bzshell_addons.cfg:180` |
| `shell.addonmod.getaddons` | command | RVA `0x122e7a`; `stock/config/shell/bzshell_addons.cfg:232` |
| `shell.addonmod.restartForAddons` | command | RVA `0x122e88`; `stock/config/shell/bzshell_addons.cfg:227` |
| `shell.addonmod.showmod` | command | RVA `0x122ded`; `stock/config/shell/bzshell_addons.cfg:98` |
| `shell.addonmod.up` | command | RVA `0x122dd2`; `stock/config/shell/bzshell_addons.cfg:163` |
| `shell.background` | command | RVA `0x122bcc`, `0x1938f8`; `stock/config/escape/bzescape_graphic.cfg:1134` |
| `shell.backgroundSound` | command | RVA `0x122bed`; `stock/config/escape/bzescape_play.cfg:1252` |
| `shell.configmod.activate` | command | RVA `0x122d5b`; `stock/config/shell/bzshell_mods.cfg:90` |
| `shell.configmod.deactivate` | command | RVA `0x122d67`; `stock/config/shell/bzshell_mods.cfg:181` |
| `shell.configmod.getconfigmods` | command | RVA `0x122e6f`; `stock/config/shell/bzshell_mods.cfg:241` |
| `shell.configmod.showactivemod` | command | RVA `0x122e9e`; `stock/config/shell/bzshell_mods.cfg:109` |
| `shell.configmod.showinactivemod` | command | RVA `0x122ea9`; `stock/config/shell/bzshell_mods.cfg:200` |
| `shell.configmod.testWorkshopButtons` | command | RVA `0x122e93`; `stock/config/shell/bzshell_addons.cfg:243` |
| `shell.credits` | command | RVA `0x122c3c`; `stock/config/escape/bzescape_play.cfg:1251` |
| `shell.download.cancel` | command | RVA `0x122ec8`; `stock/config/shell/bzshell_multi_downloaddiag.cfg:73` |
| `shell.graphicsoptions.apply` | command | RVA `0x122e09`; `stock/config/escape/bzescape_graphic2.cfg:633` |
| `shell.graphicsoptions.revert` | command | RVA `0x122e15`; `stock/config/escape/bzescape_graphic2.cfg:614` |
| `shell.instant.activate` | command | RVA `0x1233d2` |
| `shell.instant.closeextras` | command | RVA `0x1233fe`; `stock/config/shell/bzshell_instant_xo_Blank.cfg:76` |
| `shell.instant.closeextras_2main` | command | RVA `0x123409`; `stock/config/shell/bzshell_instant_xo_Blank.cfg:122` |
| `shell.instant.launch` | command | RVA `0x1233bc`; `stock/config/shell/bzshell_instant.cfg:526` |
| `shell.instant.load` | command | RVA `0x1233c7`; `stock/config/shell/bzshell_instant.cfg:538` |
| `shell.instant.loadData` | command | RVA `0x1233dd`; `stock/config/shell/bzshell_instant.cfg:539` |
| `shell.instant.loadDataSelChanged` | command | RVA `0x1233e8`; `stock/config/shell/bzshell_instant.cfg:45` |
| `shell.instant.openextras` | command | RVA `0x1233f3`; `stock/config/shell/bzshell_instant.cfg:486` |
| `shell.introMovie` | command | RVA `0x122c31`; `stock/config/escape/bzescape_play.cfg:1258` |
| `shell.invitefriend.activate` | command | RVA `0x122e43`; `stock/config/shell/bzshell_multi_clientoption.cfg:86` |
| `shell.invitefriend.close` | command | RVA `0x122e59`; `stock/config/shell/bzshell_multi_invite_friend.cfg:67` |
| `shell.invitefriend.hideshowbuttons` | command | RVA `0x122e64`; `stock/config/shell/bzshell_multi_clientoption.cfg:16` |
| `shell.invitefriend.invite` | command | RVA `0x122e4e`; `stock/config/shell/bzshell_multi_invite_friend.cfg:73` |
| `shell.loadgame.delete` | command | RVA `0x1232f0`; `stock/config/shell/bzshell_load.cfg:144` |
| `shell.loadgame.now` | command | RVA `0x1232e5`; `stock/config/shell/bzshell_load.cfg:135` |
| `shell.login.enter` | command | RVA `0x122c82`; `stock/config/shell/bzshell_login.cfg:136` |
| `shell.login.retire` | command | RVA `0x122c77`; `stock/config/shell/bzshell_login.cfg:128` |
| `shell.movie` | command | RVA `0x122c26`; `stock/config/shell/bzshell.cfg:204` |
| `shell.multi.activate` | command | RVA `0x12308f`; `stock/config/shell/bzshell_multi.cfg:80` |
| `shell.multi.connect.start` | command | RVA `0x123079` |
| `shell.multi.connect.stop` | command | RVA `0x123084` |
| `shell.multi.createGame` | command | RVA `0x12306e`; `stock/config/shell/bzshell_multi_name.cfg:205` |
| `shell.multi.enter` | command | RVA `0x12304d`; `stock/config/shell/bzshell.cfg:253` |
| `shell.multi.launch` | command | RVA `0x123058`; `stock/config/shell/bzshell_multi_clientoption.cfg:113` |
| `shell.multi.missionInfo` | command | RVA `0x123063`; `stock/config/shell/bzshell_multi_clientoption.cfg:585` |
| `shell.multi.session.create` | command | RVA `0x1231d9` |
| `shell.multi.session.join` | command | RVA `0x1231e5` |
| `shell.options.deactivate` | command | RVA `0x122ee2`; `stock/config/escape/bzescape_input.cfg:161` |
| `shell.showloaderror` | command | RVA `0x122be2`; `stock/config/shell/bzshellmp.cfg:216` |
| `shell.showversion` | command | RVA `0x122bd7`; `stock/config/shell/bzshell.cfg:201` |
| `shell.single.activateTech` | command | RVA `0x122f6d`; `stock/config/shell/bzshell_single.cfg:363` |
| `shell.single.archenter` | command | RVA `0x122f12`; `stock/config/shell/bzshell_single.cfg:107` |
| `shell.single.archreturn` | command | RVA `0x122f1d`; `stock/config/shell/bzshell_single_archive.cfg:92` |
| `shell.single.enter` | command | RVA `0x122f07`; `stock/config/shell/bzshell.cfg:222` |
| `shell.single.launch` | command | RVA `0x122efc`; `stock/config/shell/bzshell_single.cfg:102` |
| `shell.single.next` | command | RVA `0x122f28`; `stock/config/shell/bzshell_single.cfg:283` |
| `shell.single.nextTech` | command | RVA `0x122f57`; `stock/config/shell/bzshell_single.cfg:496` |
| `shell.single.previous` | command | RVA `0x122f33`; `stock/config/shell/bzshell_single.cfg:293` |
| `shell.single.previousTech` | command | RVA `0x122f62`; `stock/config/shell/bzshell_single.cfg:501` |
| `shell.single.same` | command | RVA `0x122f3e`; `stock/config/shell/bzshell_single.cfg:288` |
| `shell.single.stopMail` | command | RVA `0x122f49`; `stock/config/shell/bzshell_single.cfg:140` |
| `shell.start` | command | RVA `0x122bc1` |
| `shell.statcheat.CheatConstructBuilding` | command | RVA `0x122cfe`; `stock/config/shell/bzshell_stats.cfg:205` |
| `shell.statcheat.CheatConstructCraft` | command | RVA `0x122d14`; `stock/config/shell/bzshell_stats.cfg:207` |
| `shell.statcheat.CheatDestructBuilding` | command | RVA `0x122d09`; `stock/config/shell/bzshell_stats.cfg:206` |
| `shell.statcheat.CheatDestructCraft` | command | RVA `0x122d1f`; `stock/config/shell/bzshell_stats.cfg:208` |
| `shell.statcheat.CheatScrap` | command | RVA `0x122cf3`; `stock/config/shell/bzshell_stats.cfg:204` |
| `shell.statcheat.CheatSnipe` | command | RVA `0x122d2a`; `stock/config/shell/bzshell_stats.cfg:209` |
| `shell.stats.activate` | command | RVA `0x12332c`; `stock/config/shell/bzshell_stats.cfg:230` |
| `shell.stats.shown` | command | RVA `0x123337`; `stock/config/shell/bzshell_stats.cfg:231` |
| `shell.stopSound` | command | RVA `0x122bf8`; `stock/config/escape/bzescape_play.cfg:1250` |
| `shell.viewachievements` | command | RVA `0x122c47`; `stock/config/escape/bzescape_play.cfg:1233` |
| `shell.viewresetachievements` | command | RVA `0x122c52`; `stock/config/escape/bzescape_play.cfg:1238` |
| `shell.viewstats` | command | RVA `0x122c5d` |

### sky

| Name | Kind / evidence | Location |
| --- | --- | --- |
| `sky.ambientColor` | command | RVA `0x6b929`; `stock/config/editor/bzeditor_sky.cfg:2480` |
| `sky.bolt.bolts` | command | RVA `0x6b85d` |
| `sky.bolt.distance` | command | RVA `0x6b894` |
| `sky.bolt.duration` | command | RVA `0x6b889` |
| `sky.bolt.enable` | command | RVA `0x6b852` |
| `sky.bolt.maxDelay` | command | RVA `0x6b87e` |
| `sky.bolt.minDelay` | command | RVA `0x6b873` |
| `sky.bolt.sound1` | command | RVA `0x6b8a2` |
| `sky.bolt.sound2` | command | RVA `0x6b8ad` |
| `sky.bolt.startWidth` | command | RVA `0x6b868` |
| `sky.bolt.texture` | command | RVA `0x6b8b8` |
| `sky.color` | command | RVA `0x6b94a`; `stock/config/editor/bzeditor_sky.cfg:4995` |
| `sky.fogBreak` | command | RVA `0x6b913` |
| `sky.fogColor` | command | RVA `0x6b8e4`; `stock/config/editor/bzeditor_fog.cfg:2452` |
| `sky.fogExponentDensity` | command | RVA `0x6b8fd` |
| `sky.fogMode` | command | RVA `0x6b8ef` |
| `sky.fogRange` | command | RVA `0x6b908`; `stock/config/editor/bzeditor.cfg:582` |
| `sky.load` | command | RVA `0x6b8ce`; `stock/config/editor/bzeditor_sky.cfg:289` |
| `sky.save` | command | RVA `0x6b8c3` |
| `sky.textureName` | command | RVA `0x6b93f` |
| `sky.tileSize` | command | RVA `0x6b963` |
| `sky.toggle` | command | RVA `0x6b8d9` |
| `sky.type` | command | RVA `0x6b934` |
| `sky.uvspeed` | command | RVA `0x6b958` |
| `sky.visibilityRange` | command | RVA `0x6b91e`; `stock/config/editor/bzeditor.cfg:581` |

### splat

| Name | Kind / evidence | Location |
| --- | --- | --- |
| `splat.blocksize` | command | RVA `0x6bc67` |
| `splat.ground.color` | command | RVA `0x6bc7d` |
| `splat.ground.count` | command | RVA `0x6bc72` |
| `splat.ground.lifetime` | command | RVA `0x6bc8b` |
| `splat.ground.modulate` | command | RVA `0x6bcac` |
| `splat.ground.size` | command | RVA `0x6bc96` |
| `splat.ground.texture` | command | RVA `0x6bca1` |
| `splat.toggle` | command | RVA `0x6bc5c` |
| `splat.water.color` | command | RVA `0x6bcc2` |
| `splat.water.count` | command | RVA `0x6bcb7` |
| `splat.water.lifetime` | command | RVA `0x6bccd` |
| `splat.water.modulate` | command | RVA `0x6bcf1` |
| `splat.water.size` | command | RVA `0x6bcd8` |
| `splat.water.texture` | command | RVA `0x6bce6` |
| `splat.windshield.color` | command | RVA `0x6bd07` |
| `splat.windshield.count` | command | RVA `0x6bcfc` |
| `splat.windshield.lifetime` | command | RVA `0x6bd12` |
| `splat.windshield.modulate` | command | RVA `0x6bd33` |
| `splat.windshield.size` | command | RVA `0x6bd1d` |
| `splat.windshield.texture` | command | RVA `0x6bd28` |

### sprites

| Name | Kind / evidence | Location |
| --- | --- | --- |
| `sprites.azim` | command | RVA `0x6ba3a` |
| `sprites.color` | command | RVA `0x6ba24` |
| `sprites.distance` | command | RVA `0x6ba69` |
| `sprites.elev` | command | RVA `0x6ba45` |
| `sprites.height` | command | RVA `0x6ba5b` |
| `sprites.modulate` | command | RVA `0x6ba19` |
| `sprites.roll` | command | RVA `0x6ba50` |
| `sprites.select` | command | RVA `0x6ba00` |
| `sprites.size` | command | RVA `0x6ba2f` |
| `sprites.textureName` | command | RVA `0x6ba0e` |

### stars

| Name | Kind / evidence | Location |
| --- | --- | --- |
| `stars.color` | command | RVA `0x6b9b3`; `stock/config/editor/bzeditor_stars.cfg:2516` |
| `stars.count` | command | RVA `0x6b9be`; `stock/config/editor/bzeditor_stars.cfg:160` |
| `stars.distance` | command | RVA `0x6b9ea` |
| `stars.height` | command | RVA `0x6b9c9`; `stock/config/editor/bzeditor_stars.cfg:655` |
| `stars.size` | command | RVA `0x6b9d4`; `stock/config/editor/bzeditor_stars.cfg:387` |
| `stars.speed` | command | RVA `0x6b9f5` |
| `stars.texture` | command | RVA `0x6b9df`; `stock/config/editor/bzeditor_stars.cfg:3435` |

### sun

| Name | Kind / evidence | Location |
| --- | --- | --- |
| `sun.ambientcolor` | command | RVA `0x6b98f` |
| `sun.angle` | command | RVA `0x6b979` |
| `sun.color` | command | RVA `0x6b984` |
| `sun.period` | command | RVA `0x6b96e` |
| `sun.size` | command | RVA `0x6b9a5` |
| `sun.textureName` | command | RVA `0x6b99a` |

### sys

| Name | Kind / evidence | Location |
| --- | --- | --- |
| `sys.info` | command | RVA `0x6b656` |
| `sys.runcode` | command | RVA `0x6b66f`; `stock/config/shell/bzshell_login.cfg:144` |
| `sys.ver` | command | RVA `0x6b664` |

### terrain

| Name | Kind / evidence | Location |
| --- | --- | --- |
| `terrain.diffusecolor` | command | RVA `0x272bb8` |
| `terrain.emissivecolor` | command | RVA `0x272bd9` |
| `terrain.recomputevalues` | command | RVA `0x272bad` |
| `terrain.specularcolor` | command | RVA `0x272bc3` |
| `terrain.specularpower` | command | RVA `0x272bce` |

### unbind

| Name | Kind / evidence | Location |
| --- | --- | --- |
| `unbind` | command | RVA `0x6b640` |

### vid

| Name | Kind / evidence | Location |
| --- | --- | --- |
| `vid.antialias` | command | RVA `0x6bd78` |
| `vid.backcull` | command | RVA `0x6bda7` |
| `vid.cache` | command | RVA `0x6bd6d` |
| `vid.dither` | command | RVA `0x6bdb2` |
| `vid.framerate` | command | RVA `0x6bd83`; `stock/config/game/bzgame_keys.cfg:84` |
| `vid.fullscreen` | command | RVA `0x6be73` |
| `vid.listdriver` | command | RVA `0x6be39` |
| `vid.listmodes` | command | RVA `0x6be68` |
| `vid.mode` | command | RVA `0x6bdd3` |
| `vid.nextdriver` | command | RVA `0x6be18` |
| `vid.nextmode` | command | RVA `0x6be44` |
| `vid.prevdriver` | command | RVA `0x6be23` |
| `vid.prevmode` | command | RVA `0x6be52` |
| `vid.render.dome` | command | RVA `0x6b6bf` |
| `vid.render.lighting` | command | RVA `0x6b6b1` |
| `vid.render.terrainreduce` | command | RVA `0x6b6d5` |
| `vid.render.wireterrain` | command | RVA `0x6b6ca` |
| `vid.setdriver` | command | RVA `0x6be2e` |
| `vid.setmode` | command | RVA `0x6be5d` |
| `vid.specular` | command | RVA `0x6bd9c` |
| `vid.surflist` | command | RVA `0x6be02` |
| `vid.texmem` | command | RVA `0x6bde9` |
| `vid.textframe` | command | RVA `0x6be0d` |
| `vid.textlist` | command | RVA `0x6bdf7` |
| `vid.transort` | command | RVA `0x6bdc8` |
| `vid.vidmem` | command | RVA `0x6bdde` |
| `vid.waitretrace` | command | RVA `0x6bd8e` |
| `vid.xmm` | command | RVA `0x6bdbd` |

### view

| Name | Kind / evidence | Location |
| --- | --- | --- |
| `view.cockpit` | command | RVA `0x117420`; `stock/config/game/bzgame_keys.cfg:12` |
| `view.interface` | command | RVA `0x11742b`; `stock/config/game/bzgame_keys.cfg:13` |
| `view.occlusion` | command | RVA `0x117436` |
| `view.set.chase` | command | RVA `0x1173c1`; `stock/config/game/bzgame_keys.cfg:11` |
| `view.set.cineractive` | command | RVA `0x1173ed` |
| `view.set.cockpit` | command | RVA `0x1173ab`; `stock/config/game/bzgame_keys.cfg:9` |
| `view.set.editor` | command | RVA `0x1173e2` |
| `view.set.forward` | command | RVA `0x1173b6`; `stock/config/game/bzgame_keys.cfg:10` |
| `view.set.freeeye` | command | RVA `0x1173f8`; `stock/config/game/bzgame_keys.cfg:16` |
| `view.set.nopause` | command | RVA `0x117406` |
| `view.set.satellite` | command | RVA `0x1173cc`; `stock/config/game/bzgame_keys.cfg:15` |
| `view.set.schematic` | command | RVA `0x1173d7`; `stock/config/game/bzgame_keys.cfg:14` |

## Registered variables

### console

| Name | Kind / evidence | Location |
| --- | --- | --- |
| `console.clrcmd` | integer | RVA `0x33750f` |
| `console.clrerr` | integer | RVA `0x3374d0` |
| `console.clrmsg` | integer | RVA `0x3374b0` |
| `console.clrscope` | integer | RVA `0x33752c` |
| `console.clrvar` | integer | RVA `0x3374f2` |
| `console.log` | integer | RVA `0x33748f` |

### control

| Name | Kind / evidence | Location |
| --- | --- | --- |
| `control.base.power` | integer | RVA `0x196a3e` |
| `control.base.select` | integer | RVA `0x196a20` |
| `control.command.action.ammo` | float | RVA `0x19e321` |
| `control.command.action.cost` | string | RVA `0x19e370` |
| `control.command.action.hull` | float | RVA `0x19e2e9` |
| `control.command.action.text` | string | RVA `0x19e35a` |
| `control.factory.config` | string | RVA `0x1a051a` |
| `control.factory.hardpoint0` | string | RVA `0x1a0585` |
| `control.factory.hardpoint1` | string | RVA `0x1a0597` |
| `control.factory.hardpoint2` | string | RVA `0x1a05a9` |
| `control.factory.hardpoint3` | string | RVA `0x1a05bb` |
| `control.factory.name` | string | RVA `0x1a052c` |
| `control.factory.weapon0` | integer | RVA `0x1a053d` |
| `control.factory.weapon1` | integer | RVA `0x1a054e` |
| `control.factory.weapon2` | integer | RVA `0x1a0562` |
| `control.factory.weapon3` | integer | RVA `0x1a0573` |
| `control.satellite.name` | string | RVA `0x1b24e1` |

### editor

| Name | Kind / evidence | Location |
| --- | --- | --- |
| `editor.camera.wireframe` | integer | RVA `0x115374`; `vrv/mod/Data/Config/Editor/vrv_editor_keys.cfg:42` |
| `editor.color.background.blue` | integer | RVA `0x107426`; `stock/config/editor/bzeditor_color.cfg:5134` |
| `editor.color.background.green` | integer | RVA `0x107407`; `stock/config/editor/bzeditor_color.cfg:5133` |
| `editor.color.background.red` | integer | RVA `0x1073e8`; `stock/config/editor/bzeditor_color.cfg:5132` |
| `editor.color.foreground.blue` | integer | RVA `0x1073b6`; `stock/config/editor/bzeditor_color.cfg:2330` |
| `editor.color.foreground.green` | integer | RVA `0x107397`; `stock/config/editor/bzeditor_color.cfg:2329` |
| `editor.color.foreground.red` | integer | RVA `0x107378`; `stock/config/editor/bzeditor_color.cfg:2328` |
| `editor.color.pressure` | integer | RVA `0x107342` |
| `editor.color.size.depth` | integer | RVA `0x10728e` |
| `editor.color.size.width` | integer | RVA `0x10726d` |
| `editor.environ.config` | string | RVA `0x108479` |
| `editor.environ.exportname` | string | RVA `0x1084fc` |
| `editor.environ.label` | string | RVA `0x10848b` |
| `editor.environ.name` | string | RVA `0x10849d` |
| `editor.environ.team` | integer | RVA `0x1084af` |
| `editor.height.background` | float | RVA `0x10a923` |
| `editor.height.foreground` | float | RVA `0x10a90d` |
| `editor.height.pressure` | integer | RVA `0x10a8eb`; `vrv/mod/Data/Config/Editor/vrv_editor_keys.cfg:32` |
| `editor.height.size.depth` | integer | RVA `0x10a837`; `vrv/mod/Data/Config/Editor/vrv_editor_keys.cfg:9` |
| `editor.height.size.width` | integer | RVA `0x10a816`; `vrv/mod/Data/Config/Editor/vrv_editor_keys.cfg:9` |
| `editor.object.align` | integer | RVA `0x10ca21` |
| `editor.object.config` | string | RVA `0x10c931` |
| `editor.object.ground` | integer | RVA `0x10ca01` |
| `editor.object.group` | integer | RVA `0x10c987` |
| `editor.object.height` | float | RVA `0x10c9cb` |
| `editor.object.label` | string | RVA `0x10c943` |
| `editor.object.name` | string | RVA `0x10c955` |
| `editor.object.skill` | integer | RVA `0x10c9a7` |
| `editor.object.team` | integer | RVA `0x10c967` |
| `editor.path.max_x` | integer | RVA `0x10d0e0` |
| `editor.path.max_z` | integer | RVA `0x10d10e` |
| `editor.path.min_x` | integer | RVA `0x10d0c9` |
| `editor.path.min_z` | integer | RVA `0x10d0f7` |
| `editor.texture.background` | integer | RVA `0x10f2ed` |
| `editor.texture.foreground` | integer | RVA `0x10f2cc` |
| `editor.texture.index` | integer | RVA `0x10f284`; `stock/config/editor/bzeditor_texture.cfg:846` |
| `editor.texture.layer` | integer | RVA `0x10f30d`; `stock/config/editor/bzeditor_texture.cfg:853` |
| `editor.texture.pressure` | integer | RVA `0x10f2a6`; `vrv/mod/Data/Config/Editor/vrv_editor_keys.cfg:32` |
| `editor.texture.size.depth` | integer | RVA `0x10f1e1`; `vrv/mod/Data/Config/Editor/vrv_editor_keys.cfg:9` |
| `editor.texture.size.width` | integer | RVA `0x10f1c0`; `vrv/mod/Data/Config/Editor/vrv_editor_keys.cfg:9` |
| `editor.texture.solo` | integer | RVA `0x10f32e` |
| `editor.water.bump.alpha` | integer | RVA `0x11057f` |
| `editor.water.bump.blue` | integer | RVA `0x11055f`; `stock/config/editor/bzeditor_water.cfg:5906` |
| `editor.water.bump.dir` | integer | RVA `0x1104db` |
| `editor.water.bump.green` | integer | RVA `0x11053f`; `stock/config/editor/bzeditor_water.cfg:5905` |
| `editor.water.bump.red` | integer | RVA `0x11051f`; `stock/config/editor/bzeditor_water.cfg:5904` |
| `editor.water.bump.repeats` | integer | RVA `0x1104fd` |
| `editor.water.bump.texture` | string | RVA `0x11059f`; `stock/config/editor/bzeditor_water.cfg:1153` |
| `editor.water.bump.vel` | float | RVA `0x1104c5` |
| `editor.water.damage` | float | RVA `0x110343` |
| `editor.water.depth` | integer | RVA `0x110307` |
| `editor.water.height` | float | RVA `0x11032d` |
| `editor.water.layer` | integer | RVA `0x1102c3` |
| `editor.water.reflect` | integer | RVA `0x11048e` |
| `editor.water.water.alpha` | integer | RVA `0x110456` |
| `editor.water.water.blue` | integer | RVA `0x110437`; `stock/config/editor/bzeditor_water.cfg:3097` |
| `editor.water.water.dir` | integer | RVA `0x1103b2` |
| `editor.water.water.green` | integer | RVA `0x110418`; `stock/config/editor/bzeditor_water.cfg:3096` |
| `editor.water.water.red` | integer | RVA `0x1103f9`; `stock/config/editor/bzeditor_water.cfg:3095` |
| `editor.water.water.repeats` | integer | RVA `0x1103d3` |
| `editor.water.water.texture` | string | RVA `0x11047a`; `stock/config/editor/bzeditor_water.cfg:932` |
| `editor.water.water.vel` | float | RVA `0x11039e` |
| `editor.water.width` | integer | RVA `0x1102e5` |

### game

| Name | Kind / evidence | Location |
| --- | --- | --- |
| `game.aipdebugteam` | integer | RVA `0x193aff` |
| `game.autosaveturns` | integer | RVA `0x193b1c` |
| `game.binarysave` | integer | RVA `0x1939e8` |
| `game.noaipdebug` | integer | RVA `0x193adf` |
| `game.terrainsave` | integer | RVA `0x193a0e` |

### gameprefs

| Name | Kind / evidence | Location |
| --- | --- | --- |
| `gameprefs.AIPDebug_PosX` | integer | RVA `0x103410` |
| `gameprefs.AIPDebug_PosY` | integer | RVA `0x103426` |
| `gameprefs.Edit_MapRadarHeight` | integer | RVA `0x10350d`; `stock/config/game/bzgame_init.cfg:655` |
| `gameprefs.Edit_MapRadarWidth` | integer | RVA `0x103523`; `stock/config/game/bzgame_init.cfg:656` |
| `gameprefs.Edit_MapRadarXDiff` | float | RVA `0x103558`; `stock/config/game/bzgame_init.cfg:657` |
| `gameprefs.Edit_MapRadarXMult` | float | RVA `0x10353c` |
| `gameprefs.Edit_MapRadarYDiff` | float | RVA `0x10358e`; `stock/config/game/bzgame_init.cfg:658` |
| `gameprefs.Edit_MapRadarYMult` | float | RVA `0x103573` |
| `gameprefs.HistogramPosX` | float | RVA `0x10374a` |
| `gameprefs.HistogramPosY` | float | RVA `0x103765` |
| `gameprefs.MaxFogRange` | float | RVA `0x1033c2` |
| `gameprefs.MaxVisibility` | float | RVA `0x1033a7` |
| `gameprefs.MinFogRange` | float | RVA `0x1033dd` |
| `gameprefs.Play_CockpitRadarColorB` | integer | RVA `0x1035d8` |
| `gameprefs.Play_CockpitRadarColorG` | integer | RVA `0x1035c0` |
| `gameprefs.Play_CockpitRadarColorR` | integer | RVA `0x1035a8` |
| `gameprefs.Play_CockpitRadarHeight` | integer | RVA `0x1035ee`; `stock/config/game/bzgame_init.cfg:660` |
| `gameprefs.Play_CockpitRadarWidth` | integer | RVA `0x103607`; `stock/config/game/bzgame_init.cfg:661` |
| `gameprefs.Play_CockpitRadarXDiff` | float | RVA `0x10363c`; `stock/config/game/bzgame_init.cfg:662` |
| `gameprefs.Play_CockpitRadarXMult` | float | RVA `0x103620` |
| `gameprefs.Play_CockpitRadarXSIScale` | float | RVA `0x10368d` |
| `gameprefs.Play_CockpitRadarYDiff` | float | RVA `0x103672` |
| `gameprefs.Play_CockpitRadarYMult` | float | RVA `0x103657` |
| `gameprefs.Play_CockpitTimerPosX` | float | RVA `0x1034da` |
| `gameprefs.Play_CockpitTimerPosY` | float | RVA `0x1034f5` |
| `gameprefs.Play_MapRadarHeight` | integer | RVA `0x10343c`; `stock/config/game/bzgame_init.cfg:650` |
| `gameprefs.Play_MapRadarWidth` | integer | RVA `0x103452`; `stock/config/game/bzgame_init.cfg:651` |
| `gameprefs.Play_MapRadarXDiff` | float | RVA `0x103489`; `stock/config/game/bzgame_init.cfg:652` |
| `gameprefs.Play_MapRadarXMult` | float | RVA `0x10346e` |
| `gameprefs.Play_MapRadarYDiff` | float | RVA `0x1034bf`; `stock/config/game/bzgame_init.cfg:653` |
| `gameprefs.Play_MapRadarYMult` | float | RVA `0x1034a4` |
| `gameprefs.TargetViewHeightMult` | float | RVA `0x1036c3`; `stock/config/game/bzgame_init.cfg:666` |
| `gameprefs.TargetViewWidthMult` | float | RVA `0x1036a8`; `stock/config/game/bzgame_init.cfg:665` |
| `gameprefs.TargetViewXDiff` | float | RVA `0x1036f9`; `stock/config/game/bzgame_init.cfg:668` |
| `gameprefs.TargetViewXMult` | float | RVA `0x1036de`; `stock/config/game/bzgame_init.cfg:667` |
| `gameprefs.TargetViewYDiff` | float | RVA `0x10372f`; `stock/config/game/bzgame_init.cfg:670` |
| `gameprefs.TargetViewYMult` | float | RVA `0x103714`; `stock/config/game/bzgame_init.cfg:669` |
| `gameprefs.VisibilityMult` | float | RVA `0x1033f8` |

### iface

| Name | Kind / evidence | Location |
| --- | --- | --- |
| `iface.consolelines` | integer | RVA `0x31502e` |
| `iface.consolemsgtime` | integer | RVA `0x315052` |
| `iface.consolespeed` | integer | RVA `0x315009` |
| `iface.drawiface` | integer | RVA `0x314ff3` |
| `iface.shellexpandfont` | integer | RVA `0x315099` |
| `iface.shellresx` | integer | RVA `0x315077` |
| `iface.shellresy` | integer | RVA `0x315088` |

### inputbind

| Name | Kind / evidence | Location |
| --- | --- | --- |
| `inputbind.file` | string | RVA `0x195a8d` |

### mission

| Name | Kind / evidence | Location |
| --- | --- | --- |
| `mission.fileedit` | string | RVA `0x11c348` |
| `mission.filename` | string | RVA `0x11c335` |

### network

| Name | Kind / evidence | Location |
| --- | --- | --- |
| `network.chateditline` | string | RVA `0x1cefe3`; `stock/config/escape/bznopause_game.cfg:387` |
| `network.clientvehiclemodel` | string | RVA `0x1cf4bb` |
| `network.clientvehiclename` | string | RVA `0x1cf4ad` |
| `network.download.percentage` | integer | RVA `0x1cef8c` |
| `network.irceditline` | string | RVA `0x1ceff4`; `stock/config/shell/bzshell_multi_join.cfg:469` |
| `network.lanonly` | integer | RVA `0x1cef73` |
| `network.mapfilterstring` | string | RVA `0x1cf00c`; `stock/config/shell/bzshell_multi_option.cfg:741` |
| `network.scoredisplay` | integer | RVA `0x1cf1b4` |
| `network.session.chattype` | integer | RVA `0x1cf2d8` |
| `network.session.filter` | integer | RVA `0x1cf464` |
| `network.session.highbandwidthserver` | integer | RVA `0x1cf17d` |
| `network.session.joinipstr` | string | RVA `0x1cf0aa` |
| `network.session.joinsonoff` | integer | RVA `0x1cf33a` |
| `network.session.maxping` | integer | RVA `0x1cf198` |
| `network.session.messagesappearforseconds` | integer | RVA `0x1cf15f` |
| `network.session.mpiopponent` | integer | RVA `0x1cf488` |
| `network.session.namebox` | string | RVA `0x1cf099`; `vrv/mod/Data/Config/Shell/vrv_mpinow_roll.cfg:17` |
| `network.session.namecrc` | integer | RVA `0x1cf088` |
| `network.session.password` | string | RVA `0x1cf0bd` |
| `network.session.playerlist` | integer | RVA `0x1cf0eb` |
| `network.session.randomizetype` | integer | RVA `0x1cf347` |
| `network.session.servermsg` | string | RVA `0x1cf0d7`; `vrv/mod/Data/Config/Shell/vrv_mpinow_roll.cfg:18` |
| `network.session.syncjoinwaitseconds` | integer | RVA `0x1cf126` |
| `network.session.team1list` | integer | RVA `0x1cf0fb` |
| `network.session.team2list` | integer | RVA `0x1cf108` |
| `network.session.voicechattype` | integer | RVA `0x1cf2e5` |
| `network.stats.messages` | string | RVA `0x1cf1d5` |
| `network.stats.messages_index` | integer | RVA `0x1cf1e5` |
| `network.stats.natnegstate` | string | RVA `0x1cf1f3` |
| `network.stats.team10player` | string | RVA `0x1cf282` |
| `network.stats.team11player` | string | RVA `0x1cf290` |
| `network.stats.team12player` | string | RVA `0x1cf29e` |
| `network.stats.team13player` | string | RVA `0x1cf2ac` |
| `network.stats.team14player` | string | RVA `0x1cf2bd` |
| `network.stats.team15player` | string | RVA `0x1cf2cb` |
| `network.stats.team1player` | string | RVA `0x1cf201` |
| `network.stats.team2player` | string | RVA `0x1cf20f` |
| `network.stats.team3player` | string | RVA `0x1cf21d` |
| `network.stats.team4player` | string | RVA `0x1cf22b` |
| `network.stats.team5player` | string | RVA `0x1cf239` |
| `network.stats.team6player` | string | RVA `0x1cf24a` |
| `network.stats.team7player` | string | RVA `0x1cf258` |
| `network.stats.team8player` | string | RVA `0x1cf266` |
| `network.stats.team9player` | string | RVA `0x1cf274` |
| `network.stats.timestring` | string | RVA `0x1cf1c7` |

### options

| Name | Kind / evidence | Location |
| --- | --- | --- |
| `options.audio.audioAmmoDepleted` | integer | RVA `0x101a2e` |
| `options.audio.audioChattyInMP` | integer | RVA `0x1019ff` |
| `options.audio.audioloc2d` | integer | RVA `0x101916` |
| `options.audio.audioloc3d` | integer | RVA `0x101934` |
| `options.audio.audioPanIsLog` | integer | RVA `0x10198c` |
| `options.audio.audioRandomTracks` | integer | RVA `0x101a58` |
| `options.audio.audioUse3D` | integer | RVA `0x1019d5` |
| `options.audio.audioUseEAX` | integer | RVA `0x1019ab` |
| `options.audio.audioVolumeIsLog` | integer | RVA `0x10195d` |
| `options.audio.cdmusic` | integer | RVA `0x101adc` |
| `options.audio.channels` | integer | RVA `0x101896` |
| `options.audio.channels3d` | integer | RVA `0x1018f3` |
| `options.audio.effects` | integer | RVA `0x101816` |
| `options.audio.juke` | integer | RVA `0x1018c4` |
| `options.audio.mix3d` | integer | RVA `0x101aab` |
| `options.audio.mpvoicecapturedevice` | integer | RVA `0x101c30` |
| `options.audio.mpvoicecapturethreshold` | integer | RVA `0x101bdf` |
| `options.audio.mpvoicecapturevolume` | integer | RVA `0x101c08` |
| `options.audio.mpvoicelevel` | integer | RVA `0x101bb6` |
| `options.audio.mpvoicelocalecho` | integer | RVA `0x101b5d` |
| `options.audio.mpvoiceplaybackdevice` | integer | RVA `0x101c49` |
| `options.audio.mpvoiceplaybackenabled` | integer | RVA `0x101b33` |
| `options.audio.mpvoicepushtotalk` | integer | RVA `0x101b8c` |
| `options.audio.mpvoicerecordenabled` | integer | RVA `0x101b09` |
| `options.audio.music` | integer | RVA `0x1017ea` |
| `options.audio.myengine` | integer | RVA `0x101a82` |
| `options.audio.shelleffects` | integer | RVA `0x101844` |
| `options.audio.voice` | integer | RVA `0x10186d` |
| `options.audio.voiceplaybackdevice` | integer | RVA `0x101c62` |
| `options.entered` | integer | RVA `0x1013a1`; `stock/config/escape/bzescape.cfg:188` |
| `options.graphics.adapter` | integer | RVA `0x101ed1` |
| `options.graphics.anisotropy` | integer | RVA `0x1020ba` |
| `options.graphics.cockpit` | integer | RVA `0x101cc7` |
| `options.graphics.colors` | integer | RVA `0x101e9e` |
| `options.graphics.coprocess` | integer | RVA `0x10200b` |
| `options.graphics.defaultFOV` | integer | RVA `0x102176` |
| `options.graphics.display` | integer | RVA `0x101ee4` |
| `options.graphics.embm` | integer | RVA `0x102096` |
| `options.graphics.fog` | integer | RVA `0x101d73`; `stock/config/editor/bzeditor_fog.cfg:48` |
| `options.graphics.gameuiscale` | integer | RVA `0x102158` |
| `options.graphics.gamma` | integer | RVA `0x10203a` |
| `options.graphics.lighting` | integer | RVA `0x101d49` |
| `options.graphics.mipmaps` | integer | RVA `0x102078` |
| `options.graphics.mirrorparticles` | integer | RVA `0x101df4` |
| `options.graphics.mirrors` | integer | RVA `0x101dcb` |
| `options.graphics.multisampletype` | integer | RVA `0x101ef6` |
| `options.graphics.objects` | integer | RVA `0x10205a` |
| `options.graphics.occlusion` | integer | RVA `0x101fe1` |
| `options.graphics.particles` | integer | RVA `0x101e4c` |
| `options.graphics.props` | integer | RVA `0x101e75` |
| `options.graphics.rain` | integer | RVA `0x101da2`; `stock/config/editor/bzeditor_rain.cfg:119` |
| `options.graphics.res` | integer | RVA `0x101ebc` |
| `options.graphics.shadows` | integer | RVA `0x101e1d` |
| `options.graphics.sky` | integer | RVA `0x101c9e`; `stock/config/editor/bzeditor.cfg:315` |
| `options.graphics.specular` | integer | RVA `0x1020f8` |
| `options.graphics.targetbackground` | integer | RVA `0x102116` |
| `options.graphics.terrain` | integer | RVA `0x101cf6` |
| `options.graphics.terrainlodding` | integer | RVA `0x101d1f` |
| `options.graphics.texFormat` | integer | RVA `0x101f61` |
| `options.graphics.texSize` | integer | RVA `0x101f8e` |
| `options.graphics.triplebuffer` | integer | RVA `0x1020d9` |
| `options.graphics.vsyncwait` | integer | RVA `0x101f09` |
| `options.graphics.windowed` | integer | RVA `0x10213a` |
| `options.graphics.xmm` | integer | RVA `0x101fb7` |
| `options.graphics.z` | integer | RVA `0x101f38` |
| `options.instant.awarev13` | integer | RVA `0x102237` |
| `options.instant.hisrace` | integer | RVA `0x102223`; `vrv/mod/Data/Config/Shell/vrv_playnow_roll.cfg:25` |
| `options.instant.hisraceidx` | integer | RVA `0x1021ff`; `vrv/mod/Data/Config/Shell/vrv_playnow_roll.cfg:24` |
| `options.instant.myrace` | integer | RVA `0x102211`; `vrv/mod/Data/Config/Shell/vrv_playnow_roll.cfg:23` |
| `options.instant.myraceidx` | integer | RVA `0x1021ee`; `vrv/mod/Data/Config/Shell/vrv_playnow_roll.cfg:22` |
| `options.play.absolute` | integer | RVA `0x101572` |
| `options.play.ammo` | integer | RVA `0x101473` |
| `options.play.buildpreview` | integer | RVA `0x101725` |
| `options.play.difficulty` | integer | RVA `0x101419` |
| `options.play.forcefeedback` | integer | RVA `0x1015f5` |
| `options.play.hoverview` | integer | RVA `0x101678` |
| `options.play.infohelp` | integer | RVA `0x101548` |
| `options.play.language` | integer | RVA `0x101449` |
| `options.play.lasersight` | integer | RVA `0x101778` |
| `options.play.leading` | integer | RVA `0x1014f4` |
| `options.play.leveling` | integer | RVA `0x1014c5` |
| `options.play.mouseaccel` | integer | RVA `0x1015cb` |
| `options.play.multiweapon` | integer | RVA `0x1017a7` |
| `options.play.netspeed` | integer | RVA `0x10161f` |
| `options.play.personview` | integer | RVA `0x1016a2` |
| `options.play.repair` | integer | RVA `0x10149c` |
| `options.play.reverse` | integer | RVA `0x10151e` |
| `options.play.smoothing` | integer | RVA `0x1015a1` |
| `options.play.taunts` | integer | RVA `0x10164e`; `vrv/mod/Data/Config/Shell/vrv_shell_options.cfg:1330` |
| `options.play.trackedview` | integer | RVA `0x1016cc` |
| `options.play.turretcompass` | integer | RVA `0x10174e` |
| `options.play.walkerview` | integer | RVA `0x1016fb` |
| `options.taunts` | integer | RVA `0x10219d` |
| `options.warnrestartchanges` | integer | RVA `0x1013bf`; `stock/config/escape/bzescape.cfg:192` |

### scrap

| Name | Kind / evidence | Location |
| --- | --- | --- |
| `scrap.max` | integer | RVA `0x1b281b` |
| `scrap.supply` | integer | RVA `0x1b27ff` |

### script

| Name | Kind / evidence | Location |
| --- | --- | --- |
| `script.mission.state` | integer | RVA `0xb12f6`; `stock/config/demo01_intro.cfg:222` |
| `script.setdll` | string | RVA `0x9fc46` |

### shell

| Name | Kind / evidence | Location |
| --- | --- | --- |
| `shell.addonmod.activeslot` | integer | RVA `0x122dae` |
| `shell.addonmod.inactiveslot` | integer | RVA `0x122d9d` |
| `shell.configmod.active.name` | string | RVA `0x122d7c` |
| `shell.configmod.slot` | integer | RVA `0x122d4f` |
| `shell.instant.computerforce` | integer | RVA `0x123362`; `vrv/mod/Data/Config/Shell/bzshell_instant.cfg:971` |
| `shell.instant.difficulty` | integer | RVA `0x12336f`; `vrv/mod/Data/Config/Shell/bzshell_instant.cfg:972` |
| `shell.instant.goaltype` | integer | RVA `0x12337c`; `vrv/mod/Data/Config/Shell/bzshell_instant.cfg:50` |
| `shell.instant.missiontype` | integer | RVA `0x12338c` |
| `shell.instant.playerforce` | integer | RVA `0x123355`; `vrv/mod/Data/Config/Shell/bzshell_instant.cfg:973` |
| `shell.invitefriend.activeslot` | integer | RVA `0x122e36` |
| `shell.login.name` | string | RVA `0x122cae` |
| `shell.login.slot` | integer | RVA `0x122c99` |
| `shell.multi.ready` | integer | RVA `0x123142` |
| `shell.multi.session.filter` | integer | RVA `0x1231bf` |
| `shell.single.archnum` | integer | RVA `0x122f7e` |
| `shell.single.launchBackground` | string | RVA `0x12302e` |
| `shell.single.launchMessage` | string | RVA `0x12301b` |
| `shell.single.mailname` | string | RVA `0x123008` |
| `shell.single.mailnum` | integer | RVA `0x122ff5` |
| `shell.single.mission` | string | RVA `0x122fa8` |
| `shell.single.planetname` | string | RVA `0x122fbb` |
| `shell.single.techname` | string | RVA `0x122fe3` |
| `shell.single.technum` | integer | RVA `0x122fd0` |
| `shell.single.title` | string | RVA `0x122f95` |
| `shell.statcheat.value` | string | RVA `0x122cd8` |

### sky

| Name | Kind / evidence | Location |
| --- | --- | --- |
| `sky.flags` | integer | RVA `0x6b7e8` |
| `sky.height` | integer | RVA `0x6b800` |
| `sky.modulate` | integer | RVA `0x6b827` |

### stars

| Name | Kind / evidence | Location |
| --- | --- | --- |
| `stars.modulate` | integer | RVA `0x6b839` |

### status

| Name | Kind / evidence | Location |
| --- | --- | --- |
| `status.ammo.ratio` | float | RVA `0x1b80f6` |
| `status.ammo.text` | string | RVA `0x1b8129` |
| `status.hull.ratio` | float | RVA `0x1b809a` |
| `status.hull.text` | string | RVA `0x1b80cd` |

### sun

| Name | Kind / evidence | Location |
| --- | --- | --- |
| `sun.distance` | integer | RVA `0x6b815` |

### terrain

| Name | Kind / evidence | Location |
| --- | --- | --- |
| `terrain.buildingreverbindex` | integer | RVA `0x272c8e` |
| `terrain.colorerrorlimit0` | float | RVA `0x272c2f` |
| `terrain.colorerrorlimit1` | float | RVA `0x272c45` |
| `terrain.colorerrorlimit2` | float | RVA `0x272c5b` |
| `terrain.heighterrorlimit0` | float | RVA `0x272bf0` |
| `terrain.heighterrorlimit1` | float | RVA `0x272c04` |
| `terrain.heighterrorlimit2` | float | RVA `0x272c18` |
| `terrain.outsidereverbindex` | integer | RVA `0x272c6e` |
| `terrain.underwaterreverbindex` | integer | RVA `0x272ca9` |
| `terrain.upsamplemode` | integer | RVA `0x272ccd` |

## Stock CFG-only names; type unresolved

### control

| Name | Kind / evidence | Location |
| --- | --- | --- |
| `control.command.item0.trigger` | CFG only | `stock/config/game/bzgame_command.cfg:926` |
| `control.command.item1.trigger` | CFG only | `stock/config/game/bzgame_command.cfg:502` |
| `control.command.item2.trigger` | CFG only | `stock/config/game/bzgame_command.cfg:549` |
| `control.command.item3.trigger` | CFG only | `stock/config/game/bzgame_command.cfg:596` |
| `control.command.item4.trigger` | CFG only | `stock/config/game/bzgame_command.cfg:643` |
| `control.command.item5.trigger` | CFG only | `stock/config/game/bzgame_command.cfg:690` |
| `control.command.item6.trigger` | CFG only | `stock/config/game/bzgame_command.cfg:738` |
| `control.command.item7.trigger` | CFG only | `stock/config/game/bzgame_command.cfg:785` |
| `control.command.item8.trigger` | CFG only | `stock/config/game/bzgame_command.cfg:832` |
| `control.command.item9.trigger` | CFG only | `stock/config/game/bzgame_command.cfg:879` |
| `control.group.move1` | CFG only | `stock/config/game/bzgame_keys.cfg:31` |
| `control.group.move10` | CFG only | `stock/config/game/bzgame_keys.cfg:40` |
| `control.group.move2` | CFG only | `stock/config/game/bzgame_keys.cfg:32` |
| `control.group.move3` | CFG only | `stock/config/game/bzgame_keys.cfg:33` |
| `control.group.move4` | CFG only | `stock/config/game/bzgame_keys.cfg:34` |
| `control.group.move5` | CFG only | `stock/config/game/bzgame_keys.cfg:35` |
| `control.group.move6` | CFG only | `stock/config/game/bzgame_keys.cfg:36` |
| `control.group.move7` | CFG only | `stock/config/game/bzgame_keys.cfg:37` |
| `control.group.move8` | CFG only | `stock/config/game/bzgame_keys.cfg:38` |
| `control.group.move9` | CFG only | `stock/config/game/bzgame_keys.cfg:39` |
| `control.group.toggle1` | CFG only | `stock/config/game/bzgame_group.cfg:167` |
| `control.group.toggle10` | CFG only | `stock/config/game/bzgame_group.cfg:455` |
| `control.group.toggle2` | CFG only | `stock/config/game/bzgame_group.cfg:199` |
| `control.group.toggle3` | CFG only | `stock/config/game/bzgame_group.cfg:231` |
| `control.group.toggle4` | CFG only | `stock/config/game/bzgame_group.cfg:263` |
| `control.group.toggle5` | CFG only | `stock/config/game/bzgame_group.cfg:295` |
| `control.group.toggle6` | CFG only | `stock/config/game/bzgame_group.cfg:327` |
| `control.group.toggle7` | CFG only | `stock/config/game/bzgame_group.cfg:359` |
| `control.group.toggle8` | CFG only | `stock/config/game/bzgame_group.cfg:391` |
| `control.group.toggle9` | CFG only | `stock/config/game/bzgame_group.cfg:423` |
| `control.team.moveto1` | CFG only | `stock/config/game/bzgame_keys.cfg:49` |
| `control.team.moveto2` | CFG only | `stock/config/game/bzgame_keys.cfg:50` |
| `control.team.moveto3` | CFG only | `stock/config/game/bzgame_keys.cfg:51` |
| `control.team.moveto4` | CFG only | `stock/config/game/bzgame_keys.cfg:52` |
| `control.team.toggle1` | CFG only | `stock/config/game/bzgame_keys.cfg:43` |
| `control.team.toggle2` | CFG only | `stock/config/game/bzgame_keys.cfg:44` |
| `control.team.toggle3` | CFG only | `stock/config/game/bzgame_keys.cfg:45` |
| `control.team.toggle4` | CFG only | `stock/config/game/bzgame_keys.cfg:46` |

### editor

| Name | Kind / evidence | Location |
| --- | --- | --- |
| `editor.color.mode.value` | CFG only | `stock/config/editor/bzeditor.cfg:373` |
| `editor.color.palette.button` | CFG only | `stock/config/editor/bzeditor_color.cfg:369` |
| `editor.fog.button` | CFG only | `stock/config/editor/bzeditor_fog.cfg:676` |
| `editor.mode.color` | CFG only | `stock/config/editor/bzeditor_color.cfg:362` |
| `editor.mode.environ` | CFG only | `stock/config/editor/bzeditor_environ.cfg:247` |
| `editor.mode.height` | CFG only | `stock/config/editor/bzeditor_height.cfg:370` |
| `editor.mode.object` | CFG only | `stock/config/editor/bzeditor_object.cfg:438` |
| `editor.mode.texture` | CFG only | `stock/config/editor/bzeditor_texture.cfg:782` |
| `editor.mode.water` | CFG only | `stock/config/editor/bzeditor_water.cfg:365` |
| `editor.object.list1.value` | CFG only | `stock/config/editor/bzeditor_object.cfg:439` |
| `editor.object.menu.value` | CFG only | `stock/config/editor/bzeditor_object.cfg:440` |
| `editor.object.menu.value2` | CFG only | `stock/config/editor/bzeditor_object.cfg:549` |
| `editor.page` | CFG only | `stock/config/editor/bzeditor.cfg:314` |
| `editor.rain.button` | CFG only | `stock/config/editor/bzeditor_rain.cfg:972` |
| `editor.shell.page` | CFG only | `stock/config/editor/bzeditor.cfg:241` |
| `editor.shell.savebutton` | CFG only | `stock/config/editor/bzeditor.cfg:264` |
| `editor.sky.button` | CFG only | `stock/config/editor/bzeditor_sky.cfg:240` |
| `editor.star.button` | CFG only | `stock/config/editor/bzeditor_stars.cfg:744` |
| `editor.texture.mode.value` | CFG only | `stock/config/editor/bzeditor_texture.cfg:840` |
| `editor.water.page` | CFG only | `stock/config/editor/bzeditor.cfg:400` |

### game

| Name | Kind / evidence | Location |
| --- | --- | --- |
| `game.exit` | CFG only | `stock/config/demo01_intro.cfg:228` |

### inputbind

| Name | Kind / evidence | Location |
| --- | --- | --- |
| `inputbind.abandon.bind` | CFG only | `stock/config/escape/bzescape_input_control.cfg:1027` |
| `inputbind.abandon.clear` | CFG only | `stock/config/escape/bzescape_input_control.cfg:1032` |
| `inputbind.center_player.bind` | CFG only | `stock/config/escape/bzescape_input_interface.cfg:322` |
| `inputbind.center_player.clear` | CFG only | `stock/config/escape/bzescape_input_interface.cfg:327` |
| `inputbind.center_recycler.bind` | CFG only | `stock/config/escape/bzescape_input_interface.cfg:399` |
| `inputbind.center_recycler.clear` | CFG only | `stock/config/escape/bzescape_input_interface.cfg:404` |
| `inputbind.cmd_delete.bind` | CFG only | `stock/config/escape/bzescape_input_interface.cfg:91` |
| `inputbind.cmd_delete.clear` | CFG only | `stock/config/escape/bzescape_input_interface.cfg:96` |
| `inputbind.cmd_multi.bind` | CFG only | `stock/config/escape/bzescape_input_interface.cfg:245` |
| `inputbind.cmd_multi.clear` | CFG only | `stock/config/escape/bzescape_input_interface.cfg:250` |
| `inputbind.cmd_switch.bind` | CFG only | `stock/config/escape/bzescape_input_interface.cfg:168` |
| `inputbind.cmd_switch.clear` | CFG only | `stock/config/escape/bzescape_input_interface.cfg:173` |
| `inputbind.deploy.bind` | CFG only | `stock/config/escape/bzescape_input_control.cfg:796` |
| `inputbind.deploy.clear` | CFG only | `stock/config/escape/bzescape_input_control.cfg:801` |
| `inputbind.eject.bind` | CFG only | `stock/config/escape/bzescape_input_control.cfg:950` |
| `inputbind.eject.clear` | CFG only | `stock/config/escape/bzescape_input_control.cfg:955` |
| `inputbind.frontal_target.bind` | CFG only | `stock/config/escape/bzescape_input_control.cfg:642` |
| `inputbind.frontal_target.clear` | CFG only | `stock/config/escape/bzescape_input_control.cfg:647` |
| `inputbind.jump.bind` | CFG only | `stock/config/escape/bzescape_input_control.cfg:719` |
| `inputbind.jump.clear` | CFG only | `stock/config/escape/bzescape_input_control.cfg:724` |
| `inputbind.lights.bind` | CFG only | `stock/config/escape/bzescape_input_control.cfg:873` |
| `inputbind.lights.clear` | CFG only | `stock/config/escape/bzescape_input_control.cfg:878` |
| `inputbind.link.bind` | CFG only | `stock/config/escape/bzescape_input_control.cfg:553` |
| `inputbind.link.clear` | CFG only | `stock/config/escape/bzescape_input_control.cfg:558` |
| `inputbind.menu_action.bind` | CFG only | `stock/config/escape/bzescape_input_command.cfg:97` |
| `inputbind.menu_action.clear` | CFG only | `stock/config/escape/bzescape_input_command.cfg:102` |
| `inputbind.menu_cancel.bind` | CFG only | `stock/config/escape/bzescape_input_command.cfg:667` |
| `inputbind.menu_cancel.clear` | CFG only | `stock/config/escape/bzescape_input_command.cfg:672` |
| `inputbind.mode_select_0.bind` | CFG only | `stock/config/escape/bzescape_input_command.cfg:174` |
| `inputbind.mode_select_0.clear` | CFG only | `stock/config/escape/bzescape_input_command.cfg:179` |
| `inputbind.mode_select_1.bind` | CFG only | `stock/config/escape/bzescape_input_command.cfg:263` |
| `inputbind.mode_select_1.clear` | CFG only | `stock/config/escape/bzescape_input_command.cfg:268` |
| `inputbind.mode_select_10.bind` | CFG only | `stock/config/escape/bzescape_input_command.cfg:1142` |
| `inputbind.mode_select_10.clear` | CFG only | `stock/config/escape/bzescape_input_command.cfg:1147` |
| `inputbind.mode_select_2.bind` | CFG only | `stock/config/escape/bzescape_input_command.cfg:340` |
| `inputbind.mode_select_2.clear` | CFG only | `stock/config/escape/bzescape_input_command.cfg:345` |
| `inputbind.mode_select_3.bind` | CFG only | `stock/config/escape/bzescape_input_command.cfg:417` |
| `inputbind.mode_select_3.clear` | CFG only | `stock/config/escape/bzescape_input_command.cfg:422` |
| `inputbind.mode_select_4.bind` | CFG only | `stock/config/escape/bzescape_input_command.cfg:494` |
| `inputbind.mode_select_4.clear` | CFG only | `stock/config/escape/bzescape_input_command.cfg:499` |
| `inputbind.mode_select_5.bind` | CFG only | `stock/config/escape/bzescape_input_command.cfg:571` |
| `inputbind.mode_select_5.clear` | CFG only | `stock/config/escape/bzescape_input_command.cfg:576` |
| `inputbind.mode_select_6.bind` | CFG only | `stock/config/escape/bzescape_input_command.cfg:834` |
| `inputbind.mode_select_6.clear` | CFG only | `stock/config/escape/bzescape_input_command.cfg:839` |
| `inputbind.mode_select_7.bind` | CFG only | `stock/config/escape/bzescape_input_command.cfg:911` |
| `inputbind.mode_select_7.clear` | CFG only | `stock/config/escape/bzescape_input_command.cfg:916` |
| `inputbind.mode_select_8.bind` | CFG only | `stock/config/escape/bzescape_input_command.cfg:988` |
| `inputbind.mode_select_8.clear` | CFG only | `stock/config/escape/bzescape_input_command.cfg:993` |
| `inputbind.mode_select_9.bind` | CFG only | `stock/config/escape/bzescape_input_command.cfg:1065` |
| `inputbind.mode_select_9.clear` | CFG only | `stock/config/escape/bzescape_input_command.cfg:1070` |
| `inputbind.nav_beacon.bind` | CFG only | `stock/config/escape/bzescape_input_interface.cfg:719` |
| `inputbind.nav_beacon.clear` | CFG only | `stock/config/escape/bzescape_input_interface.cfg:724` |
| `inputbind.pitch.bind` | CFG only | `stock/config/escape/bzescape_input_movement.cfg:1107` |
| `inputbind.pitch.clear` | CFG only | `stock/config/escape/bzescape_input_movement.cfg:1112` |
| `inputbind.pitch.reverse1` | CFG only | `stock/config/escape/bzescape_input_movement.cfg:1117` |
| `inputbind.pitch.reverse2` | CFG only | `stock/config/escape/bzescape_input_movement.cfg:1122` |
| `inputbind.pitch_down.bind` | CFG only | `stock/config/escape/bzescape_input_movement.cfg:1271` |
| `inputbind.pitch_down.clear` | CFG only | `stock/config/escape/bzescape_input_movement.cfg:1276` |
| `inputbind.pitch_up.bind` | CFG only | `stock/config/escape/bzescape_input_movement.cfg:1194` |
| `inputbind.pitch_up.clear` | CFG only | `stock/config/escape/bzescape_input_movement.cfg:1199` |
| `inputbind.radar_mode.bind` | CFG only | `stock/config/escape/bzescape_input_interface.cfg:642` |
| `inputbind.radar_mode.clear` | CFG only | `stock/config/escape/bzescape_input_interface.cfg:647` |
| `inputbind.show_information.bind` | CFG only | `stock/config/escape/bzescape_input_interface.cfg:565` |
| `inputbind.show_information.clear` | CFG only | `stock/config/escape/bzescape_input_interface.cfg:570` |
| `inputbind.show_objectives.bind` | CFG only | `stock/config/escape/bzescape_input_interface.cfg:488` |
| `inputbind.show_objectives.clear` | CFG only | `stock/config/escape/bzescape_input_interface.cfg:493` |
| `inputbind.steer.bind` | CFG only | `stock/config/escape/bzescape_input_movement.cfg:793` |
| `inputbind.steer.clear` | CFG only | `stock/config/escape/bzescape_input_movement.cfg:798` |
| `inputbind.steer.reverse1` | CFG only | `stock/config/escape/bzescape_input_movement.cfg:803` |
| `inputbind.steer.reverse2` | CFG only | `stock/config/escape/bzescape_input_movement.cfg:808` |
| `inputbind.steer_left.bind` | CFG only | `stock/config/escape/bzescape_input_movement.cfg:957` |
| `inputbind.steer_left.clear` | CFG only | `stock/config/escape/bzescape_input_movement.cfg:962` |
| `inputbind.steer_right.bind` | CFG only | `stock/config/escape/bzescape_input_movement.cfg:880` |
| `inputbind.steer_right.clear` | CFG only | `stock/config/escape/bzescape_input_movement.cfg:885` |
| `inputbind.strafe.bind` | CFG only | `stock/config/escape/bzescape_input_movement.cfg:158` |
| `inputbind.strafe.clear` | CFG only | `stock/config/escape/bzescape_input_movement.cfg:163` |
| `inputbind.strafe.reverse1` | CFG only | `stock/config/escape/bzescape_input_movement.cfg:168` |
| `inputbind.strafe.reverse2` | CFG only | `stock/config/escape/bzescape_input_movement.cfg:173` |
| `inputbind.strafe_left.bind` | CFG only | `stock/config/escape/bzescape_input_movement.cfg:322` |
| `inputbind.strafe_left.clear` | CFG only | `stock/config/escape/bzescape_input_movement.cfg:327` |
| `inputbind.strafe_right.bind` | CFG only | `stock/config/escape/bzescape_input_movement.cfg:245` |
| `inputbind.strafe_right.clear` | CFG only | `stock/config/escape/bzescape_input_movement.cfg:250` |
| `inputbind.throttle.bind` | CFG only | `stock/config/escape/bzescape_input_movement.cfg:472` |
| `inputbind.throttle.clear` | CFG only | `stock/config/escape/bzescape_input_movement.cfg:477` |
| `inputbind.throttle.reverse1` | CFG only | `stock/config/escape/bzescape_input_movement.cfg:482` |
| `inputbind.throttle.reverse2` | CFG only | `stock/config/escape/bzescape_input_movement.cfg:487` |
| `inputbind.throttle_down.bind` | CFG only | `stock/config/escape/bzescape_input_movement.cfg:636` |
| `inputbind.throttle_down.clear` | CFG only | `stock/config/escape/bzescape_input_movement.cfg:641` |
| `inputbind.throttle_up.bind` | CFG only | `stock/config/escape/bzescape_input_movement.cfg:559` |
| `inputbind.throttle_up.clear` | CFG only | `stock/config/escape/bzescape_input_movement.cfg:564` |
| `inputbind.track_pitch_minus.bind` | CFG only | `stock/config/escape/bzescape_input_camera.cfg:168` |
| `inputbind.track_pitch_minus.clear` | CFG only | `stock/config/escape/bzescape_input_camera.cfg:173` |
| `inputbind.track_pitch_plus.bind` | CFG only | `stock/config/escape/bzescape_input_camera.cfg:91` |
| `inputbind.track_pitch_plus.clear` | CFG only | `stock/config/escape/bzescape_input_camera.cfg:96` |
| `inputbind.track_yaw_minus.bind` | CFG only | `stock/config/escape/bzescape_input_camera.cfg:322` |
| `inputbind.track_yaw_minus.clear` | CFG only | `stock/config/escape/bzescape_input_camera.cfg:327` |
| `inputbind.track_yaw_plus.bind` | CFG only | `stock/config/escape/bzescape_input_camera.cfg:245` |
| `inputbind.track_yaw_plus.clear` | CFG only | `stock/config/escape/bzescape_input_camera.cfg:250` |
| `inputbind.voice_ptt.bind` | CFG only | `stock/config/escape/bzescape_input_command.cfg:750` |
| `inputbind.voice_ptt.clear` | CFG only | `stock/config/escape/bzescape_input_command.cfg:755` |
| `inputbind.weapon_fire.bind` | CFG only | `stock/config/escape/bzescape_input_control.cfg:245` |
| `inputbind.weapon_fire.clear` | CFG only | `stock/config/escape/bzescape_input_control.cfg:250` |
| `inputbind.weapon_multi.bind` | CFG only | `stock/config/escape/bzescape_input_control.cfg:399` |
| `inputbind.weapon_multi.clear` | CFG only | `stock/config/escape/bzescape_input_control.cfg:404` |
| `inputbind.weapon_next.bind` | CFG only | `stock/config/escape/bzescape_input_control.cfg:91` |
| `inputbind.weapon_next.clear` | CFG only | `stock/config/escape/bzescape_input_control.cfg:96` |
| `inputbind.weapon_prev.bind` | CFG only | `stock/config/escape/bzescape_input_control.cfg:168` |
| `inputbind.weapon_prev.clear` | CFG only | `stock/config/escape/bzescape_input_control.cfg:173` |
| `inputbind.weapon_special.bind` | CFG only | `stock/config/escape/bzescape_input_control.cfg:322` |
| `inputbind.weapon_special.clear` | CFG only | `stock/config/escape/bzescape_input_control.cfg:327` |
| `inputbind.weapon_toggle.bind` | CFG only | `stock/config/escape/bzescape_input_control.cfg:476` |
| `inputbind.weapon_toggle.clear` | CFG only | `stock/config/escape/bzescape_input_control.cfg:481` |
| `inputbind.zoom_factor_minus.bind` | CFG only | `stock/config/escape/bzescape_input_camera.cfg:488` |
| `inputbind.zoom_factor_minus.clear` | CFG only | `stock/config/escape/bzescape_input_camera.cfg:493` |
| `inputbind.zoom_factor_plus.bind` | CFG only | `stock/config/escape/bzescape_input_camera.cfg:411` |
| `inputbind.zoom_factor_plus.clear` | CFG only | `stock/config/escape/bzescape_input_camera.cfg:416` |
| `inputbind.zoom_factor_reset.bind` | CFG only | `stock/config/escape/bzescape_input_camera.cfg:565` |
| `inputbind.zoom_factor_reset.clear` | CFG only | `stock/config/escape/bzescape_input_camera.cfg:570` |

### network

| Name | Kind / evidence | Location |
| --- | --- | --- |
| `network.forceupnpoff` | CFG only | `stock/config/shell/bzshell_multi_name.cfg:218` |
| `network.forceupnpon` | CFG only | `stock/config/shell/bzshell_multi_name.cfg:183` |
| `network.session.ivar7` | CFG only | `stock/config/shell/bzshell_multi_client_mpi2.cfg:183` |

### options

| Name | Kind / evidence | Location |
| --- | --- | --- |
| `options.input.page` | CFG only | `stock/config/escape/bzescape_input.cfg:148` |
| `options.page` | CFG only | `stock/config/demo01_setup.cfg:171` |

### playback

| Name | Kind / evidence | Location |
| --- | --- | --- |
| `playback.restart` | CFG only | `stock/config/game/bzgame_keys.cfg:113` |
| `playback.stop` | CFG only | `stock/config/game/bzgame_keys.cfg:114` |

### script

| Name | Kind / evidence | Location |
| --- | --- | --- |
| `script.add.move` | CFG only | `stock/config/shell/bzshell_cam_move.cfg:207` |
| `script.back.set` | CFG only | `stock/config/shell/bzshell_cin_cam_dolly.cfg:625` |
| `script.create.cinfile` | CFG only | `stock/config/shell/bzshell_cam_move.cfg:186` |
| `script.load.cinfile` | CFG only | `stock/config/shell/bzshell_cam_move.cfg:196` |
| `script.load.move` | CFG only | `stock/config/shell/bzshell_cam_move.cfg:202` |
| `script.load.sequencer` | CFG only | `stock/config/shell/bzshell_cam_move.cfg:212` |
| `script.play.record` | CFG only | `stock/config/shell/bzshell_cam_record.cfg:135` |
| `script.run.sequence` | CFG only | `stock/config/shell/bzshell_sequence_edit.cfg:354` |
| `script.save` | CFG only | `stock/config/shell/bzshell_cin_cam_dolly.cfg:609` |
| `script.setDuration.values` | CFG only | `stock/config/shell/bzshell_cin_cam_dolly.cfg:599` |
| `script.setEnd.values` | CFG only | `stock/config/shell/bzshell_cin_cam_dolly.cfg:592` |
| `script.setStart.values` | CFG only | `stock/config/shell/bzshell_cin_cam_dolly.cfg:585` |
| `script.sound` | CFG only | `stock/config/shell/bzshell_cin_cam_dolly.cfg:614` |
| `script.start.record` | CFG only | `stock/config/shell/bzshell_cam_record.cfg:119` |
| `script.stop.record` | CFG only | `stock/config/shell/bzshell_cam_record.cfg:127` |
| `script.test` | CFG only | `stock/config/shell/bzshell_cin_cam_dolly.cfg:605` |

### shell

| Name | Kind / evidence | Location |
| --- | --- | --- |
| `shell.page` | CFG only | `stock/config/shell/bzshell.cfg:203` |

## VRV CFG-only names; mod-specific, type unresolved

### editor

| Name | Kind / evidence | Location |
| --- | --- | --- |
| `editor.height.mode.value` | CFG only | `vrv/mod/Data/Config/Editor/vrv_editor_keys.cfg:26` |
| `editor.height.shape.value` | CFG only | `vrv/mod/Data/Config/Editor/vrv_editor_keys.cfg:21` |
| `editor.texture.shape.value` | CFG only | `vrv/mod/Data/Config/Editor/vrv_editor_keys.cfg:21` |

### network

| Name | Kind / evidence | Location |
| --- | --- | --- |
| `network.session.svar0` | CFG only | `vrv/mod/Data/Config/Shell/vrv_mpinow_roll.cfg:44` |

### options

| Name | Kind / evidence | Location |
| --- | --- | --- |
| `options.instant.bool0` | CFG only | `vrv/mod/Data/Config/Shell/vrv_playnow_roll.cfg:36` |
| `options.instant.bool10` | CFG only | `vrv/mod/Data/Config/Escape/vrv_escape_aces.cfg:71` |
| `options.instant.bool11` | CFG only | `vrv/mod/Data/Config/Escape/vrv_escape_aces.cfg:72` |
| `options.instant.bool12` | CFG only | `vrv/mod/Data/Config/Escape/vrv_escape_aces.cfg:73` |
| `options.instant.bool13` | CFG only | `vrv/mod/Data/Config/Escape/vrv_escape_aces.cfg:74` |
| `options.instant.bool14` | CFG only | `vrv/mod/Data/Config/Escape/vrv_escape_aces.cfg:75` |
| `options.instant.bool15` | CFG only | `vrv/mod/Data/Config/Escape/vrv_escape_aces.cfg:76` |
| `options.instant.bool16` | CFG only | `vrv/mod/Data/Config/Escape/vrv_escape_aces.cfg:77` |
| `options.instant.bool17` | CFG only | `vrv/mod/Data/Config/Escape/vrv_escape_aces.cfg:78` |
| `options.instant.bool18` | CFG only | `vrv/mod/Data/Config/Escape/vrv_escape_aces.cfg:79` |
| `options.instant.bool19` | CFG only | `vrv/mod/Data/Config/Escape/vrv_escape_aces.cfg:80` |
| `options.instant.bool20` | CFG only | `vrv/mod/Data/Config/Shell/vrv_shell_options.cfg:1330` |
| `options.instant.bool21` | CFG only | `vrv/mod/Data/Config/Shell/vrv_playnow_roll.cfg:29` |
| `options.instant.bool24` | CFG only | `vrv/mod/Data/Config/Shell/vrv_shell_options.cfg:1330` |
| `options.instant.bool25` | CFG only | `vrv/mod/Data/Config/Shell/vrv_shell_options.cfg:1330` |
| `options.instant.bool27` | CFG only | `vrv/mod/Data/Config/Shell/vrv_shell_options.cfg:1330` |
| `options.instant.bool28` | CFG only | `vrv/mod/Data/Config/Shell/vrv_shell_options.cfg:1330` |
| `options.instant.bool3` | CFG only | `vrv/mod/Data/Config/Shell/vrv_playnow_roll.cfg:38` |
| `options.instant.bool4` | CFG only | `vrv/mod/Data/Config/Escape/vrv_escape_aces.cfg:65` |
| `options.instant.bool5` | CFG only | `vrv/mod/Data/Config/Escape/vrv_escape_aces.cfg:66` |
| `options.instant.bool6` | CFG only | `vrv/mod/Data/Config/Escape/vrv_escape_aces.cfg:67` |
| `options.instant.bool7` | CFG only | `vrv/mod/Data/Config/Escape/vrv_escape_aces.cfg:68` |
| `options.instant.bool8` | CFG only | `vrv/mod/Data/Config/Escape/vrv_escape_aces.cfg:69` |
| `options.instant.bool9` | CFG only | `vrv/mod/Data/Config/Escape/vrv_escape_aces.cfg:70` |
| `options.instant.int28` | CFG only | `vrv/mod/Data/Config/Shell/vrv_playnow_roll.cfg:35` |
| `options.instant.int29` | CFG only | `vrv/mod/Data/Config/Shell/vrv_playnow_roll.cfg:30` |
| `options.instant.int30` | CFG only | `vrv/mod/Data/Config/Shell/vrv_playnow_roll.cfg:33` |
| `options.instant.int5` | CFG only | `vrv/mod/Data/Config/Shell/vrv_playnow_roll.cfg:37` |
| `options.instant.string0` | CFG only | `vrv/mod/Data/Config/Shell/bzshell_instant.cfg:550` |
| `options.instant.string1` | CFG only | `vrv/mod/Data/Config/Shell/bzshell_instant.cfg:456` |
| `options.instant.string3` | CFG only | `vrv/mod/Data/Config/Shell/bzshell_instant.cfg:457` |

### script

| Name | Kind / evidence | Location |
| --- | --- | --- |
| `script.vrv.escape.defaults` | CFG only | `vrv/mod/Data/Config/Escape/vrv_escape_aces.cfg:484` |
| `script.vrv.escape.heal` | CFG only | `vrv/mod/Data/Config/Escape/vrv_escape_aces.cfg:392` |
| `script.vrv.escape.openaces` | CFG only | `vrv/mod/Data/Config/Escape/vrv_escape_aces.cfg:298` |
| `script.vrv.escape.opengame` | CFG only | `vrv/mod/Data/Config/Escape/vrv_escape_aces.cfg:500` |
| `script.vrv.escape.openheal` | CFG only | `vrv/mod/Data/Config/Escape/vrv_escape_aces.cfg:353` |
| `script.vrv.escape.openjet` | CFG only | `vrv/mod/Data/Config/Escape/vrv_escape_aces.cfg:326` |
| `script.vrv.escape.openorders` | CFG only | `vrv/mod/Data/Config/Escape/vrv_escape_aces.cfg:349` |
| `script.vrv.escape.openscreen` | CFG only | `vrv/mod/Data/Config/Escape/vrv_escape_aces.cfg:312` |
| `script.vrv.escape.orders` | CFG only | `vrv/mod/Data/Config/Escape/vrv_escape_aces.cfg:383` |
| `script.vrv.escape.play` | CFG only | `vrv/mod/Data/Config/Escape/vrv_escape_aces.cfg:374` |
| `script.vrv.escape.refresh` | CFG only | `vrv/mod/Data/Config/Escape/vrv_escape_aces.cfg:509` |
| `script.vrv.jet.bind1` | CFG only | `vrv/mod/Data/Config/Escape/vrv_escape_jet.cfg:187` |
| `script.vrv.jet.bind2` | CFG only | `vrv/mod/Data/Config/Escape/vrv_escape_jet.cfg:216` |

### shell

| Name | Kind / evidence | Location |
| --- | --- | --- |
| `shell.instant.name` | CFG only | `vrv/mod/Data/Config/Shell/vrv_playnow_roll.cfg:20` |

### vrv

| Name | Kind / evidence | Location |
| --- | --- | --- |
| `vrv.escape.landing` | CFG only | `vrv/mod/Data/Config/Shell/vrv_shell_options.cfg:1330` |
| `vrv.heal.buildings` | CFG only | `vrv/mod/Data/Config/Shell/vrv_shell_options.cfg:1330` |
| `vrv.heal.factory` | CFG only | `vrv/mod/Data/Config/Shell/vrv_shell_options.cfg:1330` |
| `vrv.heal.mode` | CFG only | `vrv/mod/Data/Config/Shell/vrv_shell_options.cfg:1330` |
| `vrv.heal.patient` | CFG only | `vrv/mod/Data/Config/Shell/vrv_shell_options.cfg:1330` |
| `vrv.heal.recycler` | CFG only | `vrv/mod/Data/Config/Shell/vrv_shell_options.cfg:1330` |
| `vrv.heal.share` | CFG only | `vrv/mod/Data/Config/Shell/vrv_shell_options.cfg:1330` |
| `vrv.jet.burn` | CFG only | `vrv/mod/Data/Config/Escape/vrv_escape_jet.cfg:259` |
| `vrv.jet.cooldown` | CFG only | `vrv/mod/Data/Config/Escape/vrv_escape_jet.cfg:259` |
| `vrv.jet.ground` | CFG only | `vrv/mod/Data/Config/Shell/vrv_shell_options.cfg:1330` |
| `vrv.jet.key1` | CFG only | `vrv/mod/Data/Config/Escape/vrv_escape_jet.cfg:201` |
| `vrv.jet.key2` | CFG only | `vrv/mod/Data/Config/Escape/vrv_escape_jet.cfg:230` |
| `vrv.jet.on` | CFG only | `vrv/mod/Data/Config/Escape/vrv_escape_jet.cfg:259` |
| `vrv.jet.thrust` | CFG only | `vrv/mod/Data/Config/Escape/vrv_escape_jet.cfg:259` |
| `vrv.maps.edit` | CFG only | `vrv/mod/Data/Config/Shell/vrv_shell_maps.cfg:131` |
| `vrv.maps.tab` | CFG only | `vrv/mod/Data/Config/Shell/vrv_shell_maps.cfg:357` |
| `vrv.mpi.1.aces` | CFG only | `vrv/mod/Data/Config/Shell/vrv_shell_mpi.cfg:1328` |
| `vrv.mpi.1.bases` | CFG only | `vrv/mod/Data/Config/Shell/vrv_shell_mpi.cfg:1325` |
| `vrv.mpi.1.cpurace` | CFG only | `vrv/mod/Data/Config/Shell/vrv_shell_mpi.cfg:1323` |
| `vrv.mpi.1.difficulty` | CFG only | `vrv/mod/Data/Config/Shell/vrv_shell_mpi.cfg:1324` |
| `vrv.mpi.1.force` | CFG only | `vrv/mod/Data/Config/Shell/vrv_shell_mpi.cfg:1326` |
| `vrv.mpi.1.friendly` | CFG only | `vrv/mod/Data/Config/Shell/vrv_shell_mpi.cfg:1330` |
| `vrv.mpi.1.map` | CFG only | `vrv/mod/Data/Config/Shell/vrv_shell_mpi.cfg:1320` |
| `vrv.mpi.1.myrace` | CFG only | `vrv/mod/Data/Config/Shell/vrv_shell_mpi.cfg:1322` |
| `vrv.mpi.1.name` | CFG only | `vrv/mod/Data/Config/Shell/vrv_shell_mpi.cfg:1318` |
| `vrv.mpi.1.players` | CFG only | `vrv/mod/Data/Config/Shell/vrv_shell_mpi.cfg:1321` |
| `vrv.mpi.1.seed` | CFG only | `vrv/mod/Data/Config/Shell/vrv_shell_mpi.cfg:1319` |
| `vrv.mpi.1.session` | CFG only | `vrv/mod/Data/Config/Shell/vrv_shell_mpi.cfg:1331` |
| `vrv.mpi.1.sniper` | CFG only | `vrv/mod/Data/Config/Shell/vrv_shell_mpi.cfg:1329` |
| `vrv.mpi.1.units` | CFG only | `vrv/mod/Data/Config/Shell/vrv_shell_mpi.cfg:1327` |
| `vrv.mpi.1.visible` | CFG only | `vrv/mod/Data/Config/Shell/vrv_shell_mpi.cfg:1332` |
| `vrv.mpi.10.aces` | CFG only | `vrv/mod/Data/Config/Shell/vrv_shell_mpi.cfg:2588` |
| `vrv.mpi.10.bases` | CFG only | `vrv/mod/Data/Config/Shell/vrv_shell_mpi.cfg:2585` |
| `vrv.mpi.10.cpurace` | CFG only | `vrv/mod/Data/Config/Shell/vrv_shell_mpi.cfg:2583` |
| `vrv.mpi.10.difficulty` | CFG only | `vrv/mod/Data/Config/Shell/vrv_shell_mpi.cfg:2584` |
| `vrv.mpi.10.force` | CFG only | `vrv/mod/Data/Config/Shell/vrv_shell_mpi.cfg:2586` |
| `vrv.mpi.10.friendly` | CFG only | `vrv/mod/Data/Config/Shell/vrv_shell_mpi.cfg:2590` |
| `vrv.mpi.10.map` | CFG only | `vrv/mod/Data/Config/Shell/vrv_shell_mpi.cfg:2580` |
| `vrv.mpi.10.myrace` | CFG only | `vrv/mod/Data/Config/Shell/vrv_shell_mpi.cfg:2582` |
| `vrv.mpi.10.name` | CFG only | `vrv/mod/Data/Config/Shell/vrv_shell_mpi.cfg:2578` |
| `vrv.mpi.10.players` | CFG only | `vrv/mod/Data/Config/Shell/vrv_shell_mpi.cfg:2581` |
| `vrv.mpi.10.seed` | CFG only | `vrv/mod/Data/Config/Shell/vrv_shell_mpi.cfg:2579` |
| `vrv.mpi.10.session` | CFG only | `vrv/mod/Data/Config/Shell/vrv_shell_mpi.cfg:2591` |
| `vrv.mpi.10.sniper` | CFG only | `vrv/mod/Data/Config/Shell/vrv_shell_mpi.cfg:2589` |
| `vrv.mpi.10.units` | CFG only | `vrv/mod/Data/Config/Shell/vrv_shell_mpi.cfg:2587` |
| `vrv.mpi.10.visible` | CFG only | `vrv/mod/Data/Config/Shell/vrv_shell_mpi.cfg:2592` |
| `vrv.mpi.2.aces` | CFG only | `vrv/mod/Data/Config/Shell/vrv_shell_mpi.cfg:1468` |
| `vrv.mpi.2.bases` | CFG only | `vrv/mod/Data/Config/Shell/vrv_shell_mpi.cfg:1465` |
| `vrv.mpi.2.cpurace` | CFG only | `vrv/mod/Data/Config/Shell/vrv_shell_mpi.cfg:1463` |
| `vrv.mpi.2.difficulty` | CFG only | `vrv/mod/Data/Config/Shell/vrv_shell_mpi.cfg:1464` |
| `vrv.mpi.2.force` | CFG only | `vrv/mod/Data/Config/Shell/vrv_shell_mpi.cfg:1466` |
| `vrv.mpi.2.friendly` | CFG only | `vrv/mod/Data/Config/Shell/vrv_shell_mpi.cfg:1470` |
| `vrv.mpi.2.map` | CFG only | `vrv/mod/Data/Config/Shell/vrv_shell_mpi.cfg:1460` |
| `vrv.mpi.2.myrace` | CFG only | `vrv/mod/Data/Config/Shell/vrv_shell_mpi.cfg:1462` |
| `vrv.mpi.2.name` | CFG only | `vrv/mod/Data/Config/Shell/vrv_shell_mpi.cfg:1458` |
| `vrv.mpi.2.players` | CFG only | `vrv/mod/Data/Config/Shell/vrv_shell_mpi.cfg:1461` |
| `vrv.mpi.2.seed` | CFG only | `vrv/mod/Data/Config/Shell/vrv_shell_mpi.cfg:1459` |
| `vrv.mpi.2.session` | CFG only | `vrv/mod/Data/Config/Shell/vrv_shell_mpi.cfg:1471` |
| `vrv.mpi.2.sniper` | CFG only | `vrv/mod/Data/Config/Shell/vrv_shell_mpi.cfg:1469` |
| `vrv.mpi.2.units` | CFG only | `vrv/mod/Data/Config/Shell/vrv_shell_mpi.cfg:1467` |
| `vrv.mpi.2.visible` | CFG only | `vrv/mod/Data/Config/Shell/vrv_shell_mpi.cfg:1472` |
| `vrv.mpi.3.aces` | CFG only | `vrv/mod/Data/Config/Shell/vrv_shell_mpi.cfg:1608` |
| `vrv.mpi.3.bases` | CFG only | `vrv/mod/Data/Config/Shell/vrv_shell_mpi.cfg:1605` |
| `vrv.mpi.3.cpurace` | CFG only | `vrv/mod/Data/Config/Shell/vrv_shell_mpi.cfg:1603` |
| `vrv.mpi.3.difficulty` | CFG only | `vrv/mod/Data/Config/Shell/vrv_shell_mpi.cfg:1604` |
| `vrv.mpi.3.force` | CFG only | `vrv/mod/Data/Config/Shell/vrv_shell_mpi.cfg:1606` |
| `vrv.mpi.3.friendly` | CFG only | `vrv/mod/Data/Config/Shell/vrv_shell_mpi.cfg:1610` |
| `vrv.mpi.3.map` | CFG only | `vrv/mod/Data/Config/Shell/vrv_shell_mpi.cfg:1600` |
| `vrv.mpi.3.myrace` | CFG only | `vrv/mod/Data/Config/Shell/vrv_shell_mpi.cfg:1602` |
| `vrv.mpi.3.name` | CFG only | `vrv/mod/Data/Config/Shell/vrv_shell_mpi.cfg:1598` |
| `vrv.mpi.3.players` | CFG only | `vrv/mod/Data/Config/Shell/vrv_shell_mpi.cfg:1601` |
| `vrv.mpi.3.seed` | CFG only | `vrv/mod/Data/Config/Shell/vrv_shell_mpi.cfg:1599` |
| `vrv.mpi.3.session` | CFG only | `vrv/mod/Data/Config/Shell/vrv_shell_mpi.cfg:1611` |
| `vrv.mpi.3.sniper` | CFG only | `vrv/mod/Data/Config/Shell/vrv_shell_mpi.cfg:1609` |
| `vrv.mpi.3.units` | CFG only | `vrv/mod/Data/Config/Shell/vrv_shell_mpi.cfg:1607` |
| `vrv.mpi.3.visible` | CFG only | `vrv/mod/Data/Config/Shell/vrv_shell_mpi.cfg:1612` |
| `vrv.mpi.4.aces` | CFG only | `vrv/mod/Data/Config/Shell/vrv_shell_mpi.cfg:1748` |
| `vrv.mpi.4.bases` | CFG only | `vrv/mod/Data/Config/Shell/vrv_shell_mpi.cfg:1745` |
| `vrv.mpi.4.cpurace` | CFG only | `vrv/mod/Data/Config/Shell/vrv_shell_mpi.cfg:1743` |
| `vrv.mpi.4.difficulty` | CFG only | `vrv/mod/Data/Config/Shell/vrv_shell_mpi.cfg:1744` |
| `vrv.mpi.4.force` | CFG only | `vrv/mod/Data/Config/Shell/vrv_shell_mpi.cfg:1746` |
| `vrv.mpi.4.friendly` | CFG only | `vrv/mod/Data/Config/Shell/vrv_shell_mpi.cfg:1750` |
| `vrv.mpi.4.map` | CFG only | `vrv/mod/Data/Config/Shell/vrv_shell_mpi.cfg:1740` |
| `vrv.mpi.4.myrace` | CFG only | `vrv/mod/Data/Config/Shell/vrv_shell_mpi.cfg:1742` |
| `vrv.mpi.4.name` | CFG only | `vrv/mod/Data/Config/Shell/vrv_shell_mpi.cfg:1738` |
| `vrv.mpi.4.players` | CFG only | `vrv/mod/Data/Config/Shell/vrv_shell_mpi.cfg:1741` |
| `vrv.mpi.4.seed` | CFG only | `vrv/mod/Data/Config/Shell/vrv_shell_mpi.cfg:1739` |
| `vrv.mpi.4.session` | CFG only | `vrv/mod/Data/Config/Shell/vrv_shell_mpi.cfg:1751` |
| `vrv.mpi.4.sniper` | CFG only | `vrv/mod/Data/Config/Shell/vrv_shell_mpi.cfg:1749` |
| `vrv.mpi.4.units` | CFG only | `vrv/mod/Data/Config/Shell/vrv_shell_mpi.cfg:1747` |
| `vrv.mpi.4.visible` | CFG only | `vrv/mod/Data/Config/Shell/vrv_shell_mpi.cfg:1752` |
| `vrv.mpi.5.aces` | CFG only | `vrv/mod/Data/Config/Shell/vrv_shell_mpi.cfg:1888` |
| `vrv.mpi.5.bases` | CFG only | `vrv/mod/Data/Config/Shell/vrv_shell_mpi.cfg:1885` |
| `vrv.mpi.5.cpurace` | CFG only | `vrv/mod/Data/Config/Shell/vrv_shell_mpi.cfg:1883` |
| `vrv.mpi.5.difficulty` | CFG only | `vrv/mod/Data/Config/Shell/vrv_shell_mpi.cfg:1884` |
| `vrv.mpi.5.force` | CFG only | `vrv/mod/Data/Config/Shell/vrv_shell_mpi.cfg:1886` |
| `vrv.mpi.5.friendly` | CFG only | `vrv/mod/Data/Config/Shell/vrv_shell_mpi.cfg:1890` |
| `vrv.mpi.5.map` | CFG only | `vrv/mod/Data/Config/Shell/vrv_shell_mpi.cfg:1880` |
| `vrv.mpi.5.myrace` | CFG only | `vrv/mod/Data/Config/Shell/vrv_shell_mpi.cfg:1882` |
| `vrv.mpi.5.name` | CFG only | `vrv/mod/Data/Config/Shell/vrv_shell_mpi.cfg:1878` |
| `vrv.mpi.5.players` | CFG only | `vrv/mod/Data/Config/Shell/vrv_shell_mpi.cfg:1881` |
| `vrv.mpi.5.seed` | CFG only | `vrv/mod/Data/Config/Shell/vrv_shell_mpi.cfg:1879` |
| `vrv.mpi.5.session` | CFG only | `vrv/mod/Data/Config/Shell/vrv_shell_mpi.cfg:1891` |
| `vrv.mpi.5.sniper` | CFG only | `vrv/mod/Data/Config/Shell/vrv_shell_mpi.cfg:1889` |
| `vrv.mpi.5.units` | CFG only | `vrv/mod/Data/Config/Shell/vrv_shell_mpi.cfg:1887` |
| `vrv.mpi.5.visible` | CFG only | `vrv/mod/Data/Config/Shell/vrv_shell_mpi.cfg:1892` |
| `vrv.mpi.6.aces` | CFG only | `vrv/mod/Data/Config/Shell/vrv_shell_mpi.cfg:2028` |
| `vrv.mpi.6.bases` | CFG only | `vrv/mod/Data/Config/Shell/vrv_shell_mpi.cfg:2025` |
| `vrv.mpi.6.cpurace` | CFG only | `vrv/mod/Data/Config/Shell/vrv_shell_mpi.cfg:2023` |
| `vrv.mpi.6.difficulty` | CFG only | `vrv/mod/Data/Config/Shell/vrv_shell_mpi.cfg:2024` |
| `vrv.mpi.6.force` | CFG only | `vrv/mod/Data/Config/Shell/vrv_shell_mpi.cfg:2026` |
| `vrv.mpi.6.friendly` | CFG only | `vrv/mod/Data/Config/Shell/vrv_shell_mpi.cfg:2030` |
| `vrv.mpi.6.map` | CFG only | `vrv/mod/Data/Config/Shell/vrv_shell_mpi.cfg:2020` |
| `vrv.mpi.6.myrace` | CFG only | `vrv/mod/Data/Config/Shell/vrv_shell_mpi.cfg:2022` |
| `vrv.mpi.6.name` | CFG only | `vrv/mod/Data/Config/Shell/vrv_shell_mpi.cfg:2018` |
| `vrv.mpi.6.players` | CFG only | `vrv/mod/Data/Config/Shell/vrv_shell_mpi.cfg:2021` |
| `vrv.mpi.6.seed` | CFG only | `vrv/mod/Data/Config/Shell/vrv_shell_mpi.cfg:2019` |
| `vrv.mpi.6.session` | CFG only | `vrv/mod/Data/Config/Shell/vrv_shell_mpi.cfg:2031` |
| `vrv.mpi.6.sniper` | CFG only | `vrv/mod/Data/Config/Shell/vrv_shell_mpi.cfg:2029` |
| `vrv.mpi.6.units` | CFG only | `vrv/mod/Data/Config/Shell/vrv_shell_mpi.cfg:2027` |
| `vrv.mpi.6.visible` | CFG only | `vrv/mod/Data/Config/Shell/vrv_shell_mpi.cfg:2032` |
| `vrv.mpi.7.aces` | CFG only | `vrv/mod/Data/Config/Shell/vrv_shell_mpi.cfg:2168` |
| `vrv.mpi.7.bases` | CFG only | `vrv/mod/Data/Config/Shell/vrv_shell_mpi.cfg:2165` |
| `vrv.mpi.7.cpurace` | CFG only | `vrv/mod/Data/Config/Shell/vrv_shell_mpi.cfg:2163` |
| `vrv.mpi.7.difficulty` | CFG only | `vrv/mod/Data/Config/Shell/vrv_shell_mpi.cfg:2164` |
| `vrv.mpi.7.force` | CFG only | `vrv/mod/Data/Config/Shell/vrv_shell_mpi.cfg:2166` |
| `vrv.mpi.7.friendly` | CFG only | `vrv/mod/Data/Config/Shell/vrv_shell_mpi.cfg:2170` |
| `vrv.mpi.7.map` | CFG only | `vrv/mod/Data/Config/Shell/vrv_shell_mpi.cfg:2160` |
| `vrv.mpi.7.myrace` | CFG only | `vrv/mod/Data/Config/Shell/vrv_shell_mpi.cfg:2162` |
| `vrv.mpi.7.name` | CFG only | `vrv/mod/Data/Config/Shell/vrv_shell_mpi.cfg:2158` |
| `vrv.mpi.7.players` | CFG only | `vrv/mod/Data/Config/Shell/vrv_shell_mpi.cfg:2161` |
| `vrv.mpi.7.seed` | CFG only | `vrv/mod/Data/Config/Shell/vrv_shell_mpi.cfg:2159` |
| `vrv.mpi.7.session` | CFG only | `vrv/mod/Data/Config/Shell/vrv_shell_mpi.cfg:2171` |
| `vrv.mpi.7.sniper` | CFG only | `vrv/mod/Data/Config/Shell/vrv_shell_mpi.cfg:2169` |
| `vrv.mpi.7.units` | CFG only | `vrv/mod/Data/Config/Shell/vrv_shell_mpi.cfg:2167` |
| `vrv.mpi.7.visible` | CFG only | `vrv/mod/Data/Config/Shell/vrv_shell_mpi.cfg:2172` |
| `vrv.mpi.8.aces` | CFG only | `vrv/mod/Data/Config/Shell/vrv_shell_mpi.cfg:2308` |
| `vrv.mpi.8.bases` | CFG only | `vrv/mod/Data/Config/Shell/vrv_shell_mpi.cfg:2305` |
| `vrv.mpi.8.cpurace` | CFG only | `vrv/mod/Data/Config/Shell/vrv_shell_mpi.cfg:2303` |
| `vrv.mpi.8.difficulty` | CFG only | `vrv/mod/Data/Config/Shell/vrv_shell_mpi.cfg:2304` |
| `vrv.mpi.8.force` | CFG only | `vrv/mod/Data/Config/Shell/vrv_shell_mpi.cfg:2306` |
| `vrv.mpi.8.friendly` | CFG only | `vrv/mod/Data/Config/Shell/vrv_shell_mpi.cfg:2310` |
| `vrv.mpi.8.map` | CFG only | `vrv/mod/Data/Config/Shell/vrv_shell_mpi.cfg:2300` |
| `vrv.mpi.8.myrace` | CFG only | `vrv/mod/Data/Config/Shell/vrv_shell_mpi.cfg:2302` |
| `vrv.mpi.8.name` | CFG only | `vrv/mod/Data/Config/Shell/vrv_shell_mpi.cfg:2298` |
| `vrv.mpi.8.players` | CFG only | `vrv/mod/Data/Config/Shell/vrv_shell_mpi.cfg:2301` |
| `vrv.mpi.8.seed` | CFG only | `vrv/mod/Data/Config/Shell/vrv_shell_mpi.cfg:2299` |
| `vrv.mpi.8.session` | CFG only | `vrv/mod/Data/Config/Shell/vrv_shell_mpi.cfg:2311` |
| `vrv.mpi.8.sniper` | CFG only | `vrv/mod/Data/Config/Shell/vrv_shell_mpi.cfg:2309` |
| `vrv.mpi.8.units` | CFG only | `vrv/mod/Data/Config/Shell/vrv_shell_mpi.cfg:2307` |
| `vrv.mpi.8.visible` | CFG only | `vrv/mod/Data/Config/Shell/vrv_shell_mpi.cfg:2312` |
| `vrv.mpi.9.aces` | CFG only | `vrv/mod/Data/Config/Shell/vrv_shell_mpi.cfg:2448` |
| `vrv.mpi.9.bases` | CFG only | `vrv/mod/Data/Config/Shell/vrv_shell_mpi.cfg:2445` |
| `vrv.mpi.9.cpurace` | CFG only | `vrv/mod/Data/Config/Shell/vrv_shell_mpi.cfg:2443` |
| `vrv.mpi.9.difficulty` | CFG only | `vrv/mod/Data/Config/Shell/vrv_shell_mpi.cfg:2444` |
| `vrv.mpi.9.force` | CFG only | `vrv/mod/Data/Config/Shell/vrv_shell_mpi.cfg:2446` |
| `vrv.mpi.9.friendly` | CFG only | `vrv/mod/Data/Config/Shell/vrv_shell_mpi.cfg:2450` |
| `vrv.mpi.9.map` | CFG only | `vrv/mod/Data/Config/Shell/vrv_shell_mpi.cfg:2440` |
| `vrv.mpi.9.myrace` | CFG only | `vrv/mod/Data/Config/Shell/vrv_shell_mpi.cfg:2442` |
| `vrv.mpi.9.name` | CFG only | `vrv/mod/Data/Config/Shell/vrv_shell_mpi.cfg:2438` |
| `vrv.mpi.9.players` | CFG only | `vrv/mod/Data/Config/Shell/vrv_shell_mpi.cfg:2441` |
| `vrv.mpi.9.seed` | CFG only | `vrv/mod/Data/Config/Shell/vrv_shell_mpi.cfg:2439` |
| `vrv.mpi.9.session` | CFG only | `vrv/mod/Data/Config/Shell/vrv_shell_mpi.cfg:2451` |
| `vrv.mpi.9.sniper` | CFG only | `vrv/mod/Data/Config/Shell/vrv_shell_mpi.cfg:2449` |
| `vrv.mpi.9.units` | CFG only | `vrv/mod/Data/Config/Shell/vrv_shell_mpi.cfg:2447` |
| `vrv.mpi.9.visible` | CFG only | `vrv/mod/Data/Config/Shell/vrv_shell_mpi.cfg:2452` |
| `vrv.mpi.lastseed` | CFG only | `vrv/mod/Data/Config/Shell/vrv_mpinow_roll.cfg:15` |
| `vrv.mpi.restored` | CFG only | `vrv/mod/Data/Config/Shell/vrv_mpi_vars.cfg:304` |
| `vrv.mpi.slotmark` | CFG only | `vrv/mod/Data/Config/Shell/vrv_shell_mpi.cfg:2929` |
| `vrv.mpi.view` | CFG only | `vrv/mod/Data/Config/Shell/vrv_shell_mpi.cfg:43` |
| `vrv.orders.apcwait` | CFG only | `vrv/mod/Data/Config/Shell/vrv_shell_options.cfg:1330` |
| `vrv.orders.autobasenav` | CFG only | `vrv/mod/Data/Config/Shell/vrv_shell_options.cfg:1330` |
| `vrv.orders.autotarget` | CFG only | `vrv/mod/Data/Config/Shell/vrv_shell_options.cfg:1330` |
| `vrv.orders.buildfactoryitem` | CFG only | `vrv/mod/Data/Config/Shell/vrv_shell_options.cfg:1330` |
| `vrv.orders.buildpriority` | CFG only | `vrv/mod/Data/Config/Shell/vrv_shell_options.cfg:1330` |
| `vrv.orders.buildrecycleritem` | CFG only | `vrv/mod/Data/Config/Shell/vrv_shell_options.cfg:1330` |
| `vrv.orders.defenddeepness` | CFG only | `vrv/mod/Data/Config/Shell/vrv_shell_options.cfg:1330` |
| `vrv.orders.huntmode` | CFG only | `vrv/mod/Data/Config/Shell/vrv_shell_options.cfg:1330` |
| `vrv.orders.newturrets` | CFG only | `vrv/mod/Data/Config/Shell/vrv_shell_options.cfg:1330` |
| `vrv.orders.podseconds` | CFG only | `vrv/mod/Data/Config/Shell/vrv_shell_options.cfg:1330` |
| `vrv.orders.repairpercent` | CFG only | `vrv/mod/Data/Config/Shell/vrv_shell_options.cfg:1330` |
| `vrv.orders.securemode` | CFG only | `vrv/mod/Data/Config/Shell/vrv_shell_options.cfg:1330` |
| `vrv.orders.turretdefendshare` | CFG only | `vrv/mod/Data/Config/Shell/vrv_shell_options.cfg:1330` |
| `vrv.orders.turretsecureshare` | CFG only | `vrv/mod/Data/Config/Shell/vrv_shell_options.cfg:1330` |
| `vrv.play.1.aces` | CFG only | `vrv/mod/Data/Config/Shell/vrv_shell_play.cfg:1708` |
| `vrv.play.1.aip` | CFG only | `vrv/mod/Data/Config/Shell/vrv_shell_play.cfg:1705` |
| `vrv.play.1.allies` | CFG only | `vrv/mod/Data/Config/Shell/vrv_shell_play.cfg:1707` |
| `vrv.play.1.bases` | CFG only | `vrv/mod/Data/Config/Shell/vrv_shell_play.cfg:1704` |
| `vrv.play.1.bonus` | CFG only | `vrv/mod/Data/Config/Shell/vrv_shell_play.cfg:1711` |
| `vrv.play.1.commander` | CFG only | `vrv/mod/Data/Config/Shell/vrv_shell_play.cfg:1712` |
| `vrv.play.1.cpuforce` | CFG only | `vrv/mod/Data/Config/Shell/vrv_shell_play.cfg:1701` |
| `vrv.play.1.cpurace` | CFG only | `vrv/mod/Data/Config/Shell/vrv_shell_play.cfg:1699` |
| `vrv.play.1.cpus` | CFG only | `vrv/mod/Data/Config/Shell/vrv_shell_play.cfg:1706` |
| `vrv.play.1.cpuscrap` | CFG only | `vrv/mod/Data/Config/Shell/vrv_shell_play.cfg:1703` |
| `vrv.play.1.difficulty` | CFG only | `vrv/mod/Data/Config/Shell/vrv_shell_play.cfg:1700` |
| `vrv.play.1.map` | CFG only | `vrv/mod/Data/Config/Shell/vrv_shell_play.cfg:1697` |
| `vrv.play.1.myforce` | CFG only | `vrv/mod/Data/Config/Shell/vrv_shell_play.cfg:1702` |
| `vrv.play.1.myrace` | CFG only | `vrv/mod/Data/Config/Shell/vrv_shell_play.cfg:1698` |
| `vrv.play.1.name` | CFG only | `vrv/mod/Data/Config/Shell/vrv_shell_play.cfg:1695` |
| `vrv.play.1.poolreset` | CFG only | `vrv/mod/Data/Config/Shell/vrv_shell_play.cfg:1713` |
| `vrv.play.1.respawn` | CFG only | `vrv/mod/Data/Config/Shell/vrv_shell_play.cfg:1710` |
| `vrv.play.1.seed` | CFG only | `vrv/mod/Data/Config/Shell/vrv_shell_play.cfg:1696` |
| `vrv.play.1.sniper` | CFG only | `vrv/mod/Data/Config/Shell/vrv_shell_play.cfg:1709` |
| `vrv.play.10.aces` | CFG only | `vrv/mod/Data/Config/Shell/vrv_shell_play.cfg:3670` |
| `vrv.play.10.aip` | CFG only | `vrv/mod/Data/Config/Shell/vrv_shell_play.cfg:3667` |
| `vrv.play.10.allies` | CFG only | `vrv/mod/Data/Config/Shell/vrv_shell_play.cfg:3669` |
| `vrv.play.10.bases` | CFG only | `vrv/mod/Data/Config/Shell/vrv_shell_play.cfg:3666` |
| `vrv.play.10.bonus` | CFG only | `vrv/mod/Data/Config/Shell/vrv_shell_play.cfg:3673` |
| `vrv.play.10.commander` | CFG only | `vrv/mod/Data/Config/Shell/vrv_shell_play.cfg:3674` |
| `vrv.play.10.cpuforce` | CFG only | `vrv/mod/Data/Config/Shell/vrv_shell_play.cfg:3663` |
| `vrv.play.10.cpurace` | CFG only | `vrv/mod/Data/Config/Shell/vrv_shell_play.cfg:3661` |
| `vrv.play.10.cpus` | CFG only | `vrv/mod/Data/Config/Shell/vrv_shell_play.cfg:3668` |
| `vrv.play.10.cpuscrap` | CFG only | `vrv/mod/Data/Config/Shell/vrv_shell_play.cfg:3665` |
| `vrv.play.10.difficulty` | CFG only | `vrv/mod/Data/Config/Shell/vrv_shell_play.cfg:3662` |
| `vrv.play.10.map` | CFG only | `vrv/mod/Data/Config/Shell/vrv_shell_play.cfg:3659` |
| `vrv.play.10.myforce` | CFG only | `vrv/mod/Data/Config/Shell/vrv_shell_play.cfg:3664` |
| `vrv.play.10.myrace` | CFG only | `vrv/mod/Data/Config/Shell/vrv_shell_play.cfg:3660` |
| `vrv.play.10.name` | CFG only | `vrv/mod/Data/Config/Shell/vrv_shell_play.cfg:3657` |
| `vrv.play.10.poolreset` | CFG only | `vrv/mod/Data/Config/Shell/vrv_shell_play.cfg:3675` |
| `vrv.play.10.respawn` | CFG only | `vrv/mod/Data/Config/Shell/vrv_shell_play.cfg:3672` |
| `vrv.play.10.seed` | CFG only | `vrv/mod/Data/Config/Shell/vrv_shell_play.cfg:3658` |
| `vrv.play.10.sniper` | CFG only | `vrv/mod/Data/Config/Shell/vrv_shell_play.cfg:3671` |
| `vrv.play.2.aces` | CFG only | `vrv/mod/Data/Config/Shell/vrv_shell_play.cfg:1926` |
| `vrv.play.2.aip` | CFG only | `vrv/mod/Data/Config/Shell/vrv_shell_play.cfg:1923` |
| `vrv.play.2.allies` | CFG only | `vrv/mod/Data/Config/Shell/vrv_shell_play.cfg:1925` |
| `vrv.play.2.bases` | CFG only | `vrv/mod/Data/Config/Shell/vrv_shell_play.cfg:1922` |
| `vrv.play.2.bonus` | CFG only | `vrv/mod/Data/Config/Shell/vrv_shell_play.cfg:1929` |
| `vrv.play.2.commander` | CFG only | `vrv/mod/Data/Config/Shell/vrv_shell_play.cfg:1930` |
| `vrv.play.2.cpuforce` | CFG only | `vrv/mod/Data/Config/Shell/vrv_shell_play.cfg:1919` |
| `vrv.play.2.cpurace` | CFG only | `vrv/mod/Data/Config/Shell/vrv_shell_play.cfg:1917` |
| `vrv.play.2.cpus` | CFG only | `vrv/mod/Data/Config/Shell/vrv_shell_play.cfg:1924` |
| `vrv.play.2.cpuscrap` | CFG only | `vrv/mod/Data/Config/Shell/vrv_shell_play.cfg:1921` |
| `vrv.play.2.difficulty` | CFG only | `vrv/mod/Data/Config/Shell/vrv_shell_play.cfg:1918` |
| `vrv.play.2.map` | CFG only | `vrv/mod/Data/Config/Shell/vrv_shell_play.cfg:1915` |
| `vrv.play.2.myforce` | CFG only | `vrv/mod/Data/Config/Shell/vrv_shell_play.cfg:1920` |
| `vrv.play.2.myrace` | CFG only | `vrv/mod/Data/Config/Shell/vrv_shell_play.cfg:1916` |
| `vrv.play.2.name` | CFG only | `vrv/mod/Data/Config/Shell/vrv_shell_play.cfg:1913` |
| `vrv.play.2.poolreset` | CFG only | `vrv/mod/Data/Config/Shell/vrv_shell_play.cfg:1931` |
| `vrv.play.2.respawn` | CFG only | `vrv/mod/Data/Config/Shell/vrv_shell_play.cfg:1928` |
| `vrv.play.2.seed` | CFG only | `vrv/mod/Data/Config/Shell/vrv_shell_play.cfg:1914` |
| `vrv.play.2.sniper` | CFG only | `vrv/mod/Data/Config/Shell/vrv_shell_play.cfg:1927` |
| `vrv.play.3.aces` | CFG only | `vrv/mod/Data/Config/Shell/vrv_shell_play.cfg:2144` |
| `vrv.play.3.aip` | CFG only | `vrv/mod/Data/Config/Shell/vrv_shell_play.cfg:2141` |
| `vrv.play.3.allies` | CFG only | `vrv/mod/Data/Config/Shell/vrv_shell_play.cfg:2143` |
| `vrv.play.3.bases` | CFG only | `vrv/mod/Data/Config/Shell/vrv_shell_play.cfg:2140` |
| `vrv.play.3.bonus` | CFG only | `vrv/mod/Data/Config/Shell/vrv_shell_play.cfg:2147` |
| `vrv.play.3.commander` | CFG only | `vrv/mod/Data/Config/Shell/vrv_shell_play.cfg:2148` |
| `vrv.play.3.cpuforce` | CFG only | `vrv/mod/Data/Config/Shell/vrv_shell_play.cfg:2137` |
| `vrv.play.3.cpurace` | CFG only | `vrv/mod/Data/Config/Shell/vrv_shell_play.cfg:2135` |
| `vrv.play.3.cpus` | CFG only | `vrv/mod/Data/Config/Shell/vrv_shell_play.cfg:2142` |
| `vrv.play.3.cpuscrap` | CFG only | `vrv/mod/Data/Config/Shell/vrv_shell_play.cfg:2139` |
| `vrv.play.3.difficulty` | CFG only | `vrv/mod/Data/Config/Shell/vrv_shell_play.cfg:2136` |
| `vrv.play.3.map` | CFG only | `vrv/mod/Data/Config/Shell/vrv_shell_play.cfg:2133` |
| `vrv.play.3.myforce` | CFG only | `vrv/mod/Data/Config/Shell/vrv_shell_play.cfg:2138` |
| `vrv.play.3.myrace` | CFG only | `vrv/mod/Data/Config/Shell/vrv_shell_play.cfg:2134` |
| `vrv.play.3.name` | CFG only | `vrv/mod/Data/Config/Shell/vrv_shell_play.cfg:2131` |
| `vrv.play.3.poolreset` | CFG only | `vrv/mod/Data/Config/Shell/vrv_shell_play.cfg:2149` |
| `vrv.play.3.respawn` | CFG only | `vrv/mod/Data/Config/Shell/vrv_shell_play.cfg:2146` |
| `vrv.play.3.seed` | CFG only | `vrv/mod/Data/Config/Shell/vrv_shell_play.cfg:2132` |
| `vrv.play.3.sniper` | CFG only | `vrv/mod/Data/Config/Shell/vrv_shell_play.cfg:2145` |
| `vrv.play.4.aces` | CFG only | `vrv/mod/Data/Config/Shell/vrv_shell_play.cfg:2362` |
| `vrv.play.4.aip` | CFG only | `vrv/mod/Data/Config/Shell/vrv_shell_play.cfg:2359` |
| `vrv.play.4.allies` | CFG only | `vrv/mod/Data/Config/Shell/vrv_shell_play.cfg:2361` |
| `vrv.play.4.bases` | CFG only | `vrv/mod/Data/Config/Shell/vrv_shell_play.cfg:2358` |
| `vrv.play.4.bonus` | CFG only | `vrv/mod/Data/Config/Shell/vrv_shell_play.cfg:2365` |
| `vrv.play.4.commander` | CFG only | `vrv/mod/Data/Config/Shell/vrv_shell_play.cfg:2366` |
| `vrv.play.4.cpuforce` | CFG only | `vrv/mod/Data/Config/Shell/vrv_shell_play.cfg:2355` |
| `vrv.play.4.cpurace` | CFG only | `vrv/mod/Data/Config/Shell/vrv_shell_play.cfg:2353` |
| `vrv.play.4.cpus` | CFG only | `vrv/mod/Data/Config/Shell/vrv_shell_play.cfg:2360` |
| `vrv.play.4.cpuscrap` | CFG only | `vrv/mod/Data/Config/Shell/vrv_shell_play.cfg:2357` |
| `vrv.play.4.difficulty` | CFG only | `vrv/mod/Data/Config/Shell/vrv_shell_play.cfg:2354` |
| `vrv.play.4.map` | CFG only | `vrv/mod/Data/Config/Shell/vrv_shell_play.cfg:2351` |
| `vrv.play.4.myforce` | CFG only | `vrv/mod/Data/Config/Shell/vrv_shell_play.cfg:2356` |
| `vrv.play.4.myrace` | CFG only | `vrv/mod/Data/Config/Shell/vrv_shell_play.cfg:2352` |
| `vrv.play.4.name` | CFG only | `vrv/mod/Data/Config/Shell/vrv_shell_play.cfg:2349` |
| `vrv.play.4.poolreset` | CFG only | `vrv/mod/Data/Config/Shell/vrv_shell_play.cfg:2367` |
| `vrv.play.4.respawn` | CFG only | `vrv/mod/Data/Config/Shell/vrv_shell_play.cfg:2364` |
| `vrv.play.4.seed` | CFG only | `vrv/mod/Data/Config/Shell/vrv_shell_play.cfg:2350` |
| `vrv.play.4.sniper` | CFG only | `vrv/mod/Data/Config/Shell/vrv_shell_play.cfg:2363` |
| `vrv.play.5.aces` | CFG only | `vrv/mod/Data/Config/Shell/vrv_shell_play.cfg:2580` |
| `vrv.play.5.aip` | CFG only | `vrv/mod/Data/Config/Shell/vrv_shell_play.cfg:2577` |
| `vrv.play.5.allies` | CFG only | `vrv/mod/Data/Config/Shell/vrv_shell_play.cfg:2579` |
| `vrv.play.5.bases` | CFG only | `vrv/mod/Data/Config/Shell/vrv_shell_play.cfg:2576` |
| `vrv.play.5.bonus` | CFG only | `vrv/mod/Data/Config/Shell/vrv_shell_play.cfg:2583` |
| `vrv.play.5.commander` | CFG only | `vrv/mod/Data/Config/Shell/vrv_shell_play.cfg:2584` |
| `vrv.play.5.cpuforce` | CFG only | `vrv/mod/Data/Config/Shell/vrv_shell_play.cfg:2573` |
| `vrv.play.5.cpurace` | CFG only | `vrv/mod/Data/Config/Shell/vrv_shell_play.cfg:2571` |
| `vrv.play.5.cpus` | CFG only | `vrv/mod/Data/Config/Shell/vrv_shell_play.cfg:2578` |
| `vrv.play.5.cpuscrap` | CFG only | `vrv/mod/Data/Config/Shell/vrv_shell_play.cfg:2575` |
| `vrv.play.5.difficulty` | CFG only | `vrv/mod/Data/Config/Shell/vrv_shell_play.cfg:2572` |
| `vrv.play.5.map` | CFG only | `vrv/mod/Data/Config/Shell/vrv_shell_play.cfg:2569` |
| `vrv.play.5.myforce` | CFG only | `vrv/mod/Data/Config/Shell/vrv_shell_play.cfg:2574` |
| `vrv.play.5.myrace` | CFG only | `vrv/mod/Data/Config/Shell/vrv_shell_play.cfg:2570` |
| `vrv.play.5.name` | CFG only | `vrv/mod/Data/Config/Shell/vrv_shell_play.cfg:2567` |
| `vrv.play.5.poolreset` | CFG only | `vrv/mod/Data/Config/Shell/vrv_shell_play.cfg:2585` |
| `vrv.play.5.respawn` | CFG only | `vrv/mod/Data/Config/Shell/vrv_shell_play.cfg:2582` |
| `vrv.play.5.seed` | CFG only | `vrv/mod/Data/Config/Shell/vrv_shell_play.cfg:2568` |
| `vrv.play.5.sniper` | CFG only | `vrv/mod/Data/Config/Shell/vrv_shell_play.cfg:2581` |
| `vrv.play.6.aces` | CFG only | `vrv/mod/Data/Config/Shell/vrv_shell_play.cfg:2798` |
| `vrv.play.6.aip` | CFG only | `vrv/mod/Data/Config/Shell/vrv_shell_play.cfg:2795` |
| `vrv.play.6.allies` | CFG only | `vrv/mod/Data/Config/Shell/vrv_shell_play.cfg:2797` |
| `vrv.play.6.bases` | CFG only | `vrv/mod/Data/Config/Shell/vrv_shell_play.cfg:2794` |
| `vrv.play.6.bonus` | CFG only | `vrv/mod/Data/Config/Shell/vrv_shell_play.cfg:2801` |
| `vrv.play.6.commander` | CFG only | `vrv/mod/Data/Config/Shell/vrv_shell_play.cfg:2802` |
| `vrv.play.6.cpuforce` | CFG only | `vrv/mod/Data/Config/Shell/vrv_shell_play.cfg:2791` |
| `vrv.play.6.cpurace` | CFG only | `vrv/mod/Data/Config/Shell/vrv_shell_play.cfg:2789` |
| `vrv.play.6.cpus` | CFG only | `vrv/mod/Data/Config/Shell/vrv_shell_play.cfg:2796` |
| `vrv.play.6.cpuscrap` | CFG only | `vrv/mod/Data/Config/Shell/vrv_shell_play.cfg:2793` |
| `vrv.play.6.difficulty` | CFG only | `vrv/mod/Data/Config/Shell/vrv_shell_play.cfg:2790` |
| `vrv.play.6.map` | CFG only | `vrv/mod/Data/Config/Shell/vrv_shell_play.cfg:2787` |
| `vrv.play.6.myforce` | CFG only | `vrv/mod/Data/Config/Shell/vrv_shell_play.cfg:2792` |
| `vrv.play.6.myrace` | CFG only | `vrv/mod/Data/Config/Shell/vrv_shell_play.cfg:2788` |
| `vrv.play.6.name` | CFG only | `vrv/mod/Data/Config/Shell/vrv_shell_play.cfg:2785` |
| `vrv.play.6.poolreset` | CFG only | `vrv/mod/Data/Config/Shell/vrv_shell_play.cfg:2803` |
| `vrv.play.6.respawn` | CFG only | `vrv/mod/Data/Config/Shell/vrv_shell_play.cfg:2800` |
| `vrv.play.6.seed` | CFG only | `vrv/mod/Data/Config/Shell/vrv_shell_play.cfg:2786` |
| `vrv.play.6.sniper` | CFG only | `vrv/mod/Data/Config/Shell/vrv_shell_play.cfg:2799` |
| `vrv.play.7.aces` | CFG only | `vrv/mod/Data/Config/Shell/vrv_shell_play.cfg:3016` |
| `vrv.play.7.aip` | CFG only | `vrv/mod/Data/Config/Shell/vrv_shell_play.cfg:3013` |
| `vrv.play.7.allies` | CFG only | `vrv/mod/Data/Config/Shell/vrv_shell_play.cfg:3015` |
| `vrv.play.7.bases` | CFG only | `vrv/mod/Data/Config/Shell/vrv_shell_play.cfg:3012` |
| `vrv.play.7.bonus` | CFG only | `vrv/mod/Data/Config/Shell/vrv_shell_play.cfg:3019` |
| `vrv.play.7.commander` | CFG only | `vrv/mod/Data/Config/Shell/vrv_shell_play.cfg:3020` |
| `vrv.play.7.cpuforce` | CFG only | `vrv/mod/Data/Config/Shell/vrv_shell_play.cfg:3009` |
| `vrv.play.7.cpurace` | CFG only | `vrv/mod/Data/Config/Shell/vrv_shell_play.cfg:3007` |
| `vrv.play.7.cpus` | CFG only | `vrv/mod/Data/Config/Shell/vrv_shell_play.cfg:3014` |
| `vrv.play.7.cpuscrap` | CFG only | `vrv/mod/Data/Config/Shell/vrv_shell_play.cfg:3011` |
| `vrv.play.7.difficulty` | CFG only | `vrv/mod/Data/Config/Shell/vrv_shell_play.cfg:3008` |
| `vrv.play.7.map` | CFG only | `vrv/mod/Data/Config/Shell/vrv_shell_play.cfg:3005` |
| `vrv.play.7.myforce` | CFG only | `vrv/mod/Data/Config/Shell/vrv_shell_play.cfg:3010` |
| `vrv.play.7.myrace` | CFG only | `vrv/mod/Data/Config/Shell/vrv_shell_play.cfg:3006` |
| `vrv.play.7.name` | CFG only | `vrv/mod/Data/Config/Shell/vrv_shell_play.cfg:3003` |
| `vrv.play.7.poolreset` | CFG only | `vrv/mod/Data/Config/Shell/vrv_shell_play.cfg:3021` |
| `vrv.play.7.respawn` | CFG only | `vrv/mod/Data/Config/Shell/vrv_shell_play.cfg:3018` |
| `vrv.play.7.seed` | CFG only | `vrv/mod/Data/Config/Shell/vrv_shell_play.cfg:3004` |
| `vrv.play.7.sniper` | CFG only | `vrv/mod/Data/Config/Shell/vrv_shell_play.cfg:3017` |
| `vrv.play.8.aces` | CFG only | `vrv/mod/Data/Config/Shell/vrv_shell_play.cfg:3234` |
| `vrv.play.8.aip` | CFG only | `vrv/mod/Data/Config/Shell/vrv_shell_play.cfg:3231` |
| `vrv.play.8.allies` | CFG only | `vrv/mod/Data/Config/Shell/vrv_shell_play.cfg:3233` |
| `vrv.play.8.bases` | CFG only | `vrv/mod/Data/Config/Shell/vrv_shell_play.cfg:3230` |
| `vrv.play.8.bonus` | CFG only | `vrv/mod/Data/Config/Shell/vrv_shell_play.cfg:3237` |
| `vrv.play.8.commander` | CFG only | `vrv/mod/Data/Config/Shell/vrv_shell_play.cfg:3238` |
| `vrv.play.8.cpuforce` | CFG only | `vrv/mod/Data/Config/Shell/vrv_shell_play.cfg:3227` |
| `vrv.play.8.cpurace` | CFG only | `vrv/mod/Data/Config/Shell/vrv_shell_play.cfg:3225` |
| `vrv.play.8.cpus` | CFG only | `vrv/mod/Data/Config/Shell/vrv_shell_play.cfg:3232` |
| `vrv.play.8.cpuscrap` | CFG only | `vrv/mod/Data/Config/Shell/vrv_shell_play.cfg:3229` |
| `vrv.play.8.difficulty` | CFG only | `vrv/mod/Data/Config/Shell/vrv_shell_play.cfg:3226` |
| `vrv.play.8.map` | CFG only | `vrv/mod/Data/Config/Shell/vrv_shell_play.cfg:3223` |
| `vrv.play.8.myforce` | CFG only | `vrv/mod/Data/Config/Shell/vrv_shell_play.cfg:3228` |
| `vrv.play.8.myrace` | CFG only | `vrv/mod/Data/Config/Shell/vrv_shell_play.cfg:3224` |
| `vrv.play.8.name` | CFG only | `vrv/mod/Data/Config/Shell/vrv_shell_play.cfg:3221` |
| `vrv.play.8.poolreset` | CFG only | `vrv/mod/Data/Config/Shell/vrv_shell_play.cfg:3239` |
| `vrv.play.8.respawn` | CFG only | `vrv/mod/Data/Config/Shell/vrv_shell_play.cfg:3236` |
| `vrv.play.8.seed` | CFG only | `vrv/mod/Data/Config/Shell/vrv_shell_play.cfg:3222` |
| `vrv.play.8.sniper` | CFG only | `vrv/mod/Data/Config/Shell/vrv_shell_play.cfg:3235` |
| `vrv.play.9.aces` | CFG only | `vrv/mod/Data/Config/Shell/vrv_shell_play.cfg:3452` |
| `vrv.play.9.aip` | CFG only | `vrv/mod/Data/Config/Shell/vrv_shell_play.cfg:3449` |
| `vrv.play.9.allies` | CFG only | `vrv/mod/Data/Config/Shell/vrv_shell_play.cfg:3451` |
| `vrv.play.9.bases` | CFG only | `vrv/mod/Data/Config/Shell/vrv_shell_play.cfg:3448` |
| `vrv.play.9.bonus` | CFG only | `vrv/mod/Data/Config/Shell/vrv_shell_play.cfg:3455` |
| `vrv.play.9.commander` | CFG only | `vrv/mod/Data/Config/Shell/vrv_shell_play.cfg:3456` |
| `vrv.play.9.cpuforce` | CFG only | `vrv/mod/Data/Config/Shell/vrv_shell_play.cfg:3445` |
| `vrv.play.9.cpurace` | CFG only | `vrv/mod/Data/Config/Shell/vrv_shell_play.cfg:3443` |
| `vrv.play.9.cpus` | CFG only | `vrv/mod/Data/Config/Shell/vrv_shell_play.cfg:3450` |
| `vrv.play.9.cpuscrap` | CFG only | `vrv/mod/Data/Config/Shell/vrv_shell_play.cfg:3447` |
| `vrv.play.9.difficulty` | CFG only | `vrv/mod/Data/Config/Shell/vrv_shell_play.cfg:3444` |
| `vrv.play.9.map` | CFG only | `vrv/mod/Data/Config/Shell/vrv_shell_play.cfg:3441` |
| `vrv.play.9.myforce` | CFG only | `vrv/mod/Data/Config/Shell/vrv_shell_play.cfg:3446` |
| `vrv.play.9.myrace` | CFG only | `vrv/mod/Data/Config/Shell/vrv_shell_play.cfg:3442` |
| `vrv.play.9.name` | CFG only | `vrv/mod/Data/Config/Shell/vrv_shell_play.cfg:3439` |
| `vrv.play.9.poolreset` | CFG only | `vrv/mod/Data/Config/Shell/vrv_shell_play.cfg:3457` |
| `vrv.play.9.respawn` | CFG only | `vrv/mod/Data/Config/Shell/vrv_shell_play.cfg:3454` |
| `vrv.play.9.seed` | CFG only | `vrv/mod/Data/Config/Shell/vrv_shell_play.cfg:3440` |
| `vrv.play.9.sniper` | CFG only | `vrv/mod/Data/Config/Shell/vrv_shell_play.cfg:3453` |
| `vrv.play.lastmap` | CFG only | `vrv/mod/Data/Config/Shell/vrv_playnow_roll.cfg:16` |
| `vrv.play.lastseed` | CFG only | `vrv/mod/Data/Config/Shell/vrv_playnow_roll.cfg:15` |
| `vrv.play.pending` | CFG only | `vrv/mod/Data/Config/Shell/vrv_playnow_roll.cfg:17` |
| `vrv.play.restored` | CFG only | `vrv/mod/Data/Config/Shell/vrv_play_vars.cfg:376` |
| `vrv.play.slotmark` | CFG only | `vrv/mod/Data/Config/Shell/vrv_shell_play.cfg:4036` |
| `vrv.play.trip` | CFG only | `vrv/mod/Data/Config/Shell/vrv_pool_list.cfg:62` |
| `vrv.play.view` | CFG only | `vrv/mod/Data/Config/Shell/vrv_shell_play.cfg:38` |
| `vrv.view.ammoblue` | CFG only | `vrv/mod/Data/Config/Shell/vrv_shell_options.cfg:1330` |
| `vrv.view.ammoflash` | CFG only | `vrv/mod/Data/Config/Shell/vrv_shell_options.cfg:1330` |
| `vrv.view.ammogreen` | CFG only | `vrv/mod/Data/Config/Shell/vrv_shell_options.cfg:1330` |
| `vrv.view.ammored` | CFG only | `vrv/mod/Data/Config/Shell/vrv_shell_options.cfg:1330` |
| `vrv.view.ammotime` | CFG only | `vrv/mod/Data/Config/Shell/vrv_shell_options.cfg:1330` |
| `vrv.view.hitblue` | CFG only | `vrv/mod/Data/Config/Shell/vrv_shell_options.cfg:1330` |
| `vrv.view.hitflash` | CFG only | `vrv/mod/Data/Config/Shell/vrv_shell_options.cfg:1330` |
| `vrv.view.hitgreen` | CFG only | `vrv/mod/Data/Config/Shell/vrv_shell_options.cfg:1330` |
| `vrv.view.hitred` | CFG only | `vrv/mod/Data/Config/Shell/vrv_shell_options.cfg:1330` |
| `vrv.view.hittime` | CFG only | `vrv/mod/Data/Config/Shell/vrv_shell_options.cfg:1330` |
| `vrv.view.podblue` | CFG only | `vrv/mod/Data/Config/Shell/vrv_shell_options.cfg:1330` |
| `vrv.view.podflash` | CFG only | `vrv/mod/Data/Config/Shell/vrv_shell_options.cfg:1330` |
| `vrv.view.podgreen` | CFG only | `vrv/mod/Data/Config/Shell/vrv_shell_options.cfg:1330` |
| `vrv.view.podred` | CFG only | `vrv/mod/Data/Config/Shell/vrv_shell_options.cfg:1330` |
| `vrv.view.podtime` | CFG only | `vrv/mod/Data/Config/Shell/vrv_shell_options.cfg:1330` |
| `vrv.view.shieldblue` | CFG only | `vrv/mod/Data/Config/Shell/vrv_shell_options.cfg:1330` |
| `vrv.view.shieldflash` | CFG only | `vrv/mod/Data/Config/Shell/vrv_shell_options.cfg:1330` |
| `vrv.view.shieldgreen` | CFG only | `vrv/mod/Data/Config/Shell/vrv_shell_options.cfg:1330` |
| `vrv.view.shieldred` | CFG only | `vrv/mod/Data/Config/Shell/vrv_shell_options.cfg:1330` |
| `vrv.view.shieldtime` | CFG only | `vrv/mod/Data/Config/Shell/vrv_shell_options.cfg:1330` |
