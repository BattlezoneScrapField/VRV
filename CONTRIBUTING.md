# Contributing to VRV

## Report a bug

Use the [bug report form](https://github.com/vacterro/vacuum_recycler_variant/issues/new?template=bug_report.yml).
Include your VRV version, map, game mode, relevant settings and steps to
reproduce the problem. For network games, say whether all players used the
same VRV version and VSR data.

Close the game before attaching logs. From
`Documents\My Games\Battlezone Combat Commander`, include `VRV\VRV.log`
and the latest `Battlezone*.log`. The release's `SHA256SUMS.txt` identifies
your package. For an installer failure, include the error text.

## Suggest a change

Describe the player-visible behaviour you want and the map or mode where it
would help. The [feature request form](https://github.com/vacterro/vacuum_recycler_variant/issues/new?template=feature_request.yml)
provides a short outline.

## Send a pull request

- Read [source provenance](docs/PROVENANCE.md) and the
  [development notes](docs/DEVELOPMENT.md).
- For VSR behaviour, record its published description and source in
  [BEHAVIOR_SPEC.md](docs/BEHAVIOR_SPEC.md) before implementing it.
- Keep simulation changes deterministic for lockstep multiplayer.
- Record meaningful changes in `CHANGELOG.md` and, for changes to the public
  1.3 templates, `docs/CHANGES.md`.
- Run checks appropriate to the change and describe any gameplay you tested.
  The [tester guide](docs/TESTING.md) lists useful scenarios.

Keep contributions focused. Include only VRV-owned overrides and attributed
permitted content; game/SDK binaries, installed VSR data and decompiled code
do not belong in a pull request.
