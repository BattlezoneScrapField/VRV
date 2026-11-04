# Ctrl+. settings

The in-game settings use a shared 820 x 420 HUD-unit panel. Page tabs have
their own bottom row; saved layouts and reset actions sit above them. The
Combat HUD page opens Hitmarker studio, Announcer and Killfeed. The HUD
colours page opens the Font Tool (`Fonts >>`, see `FONTS.md`).

Click a setting's label or value to read its explanation without editing it.
Arrow selection shows the same explanation. The help area displays the
setting's meaning, default and reset scope separately from action feedback.
The existing edit keys and Page Up/Down remain available.

- Layout Reset affects the selected group. Saved layouts 1–3 change only
  when their Save button is used.
- A settings row Reset affects that row; page Reset affects that settings
  page. Reset all settings pages leaves Layout and the studios separate.
- Hitmarker studio resets the selected profile's page or all its style
  pages. Other profiles stay intact. Resetting an inherited profile creates
  a Custom style with default values for the selected scope.
- Announcer page Reset affects the current section; on Events and Sounds
  it affects the selected event. All Reset restores Announcer defaults and
  disables its master switch.
- Killfeed page Reset affects the current section; All Reset restores
  Killfeed defaults and disables its master switch.

Hitmarker studio fits its isolated sample within a 180-unit square when
necessary. The sample retains the full style texture and timing; saved
values and the natural gameplay display size are preserved.

Native input dispatch and rendered acceptance remain separate from CPU
fixtures. Validate all pages, clicks, keyboard selection, resets and return
to gameplay in the engine before accepting a release's rendered interface.

Satellite's WASD and Edge profiles both pan with movement keys. Classic
keeps native keys, drag and zoom; explicitly selecting Edge On also enables
proportional edge scrolling in Classic. Edge Off suppresses the native
one-pixel border too. Opening a settings panel, losing focus or returning
to FPS cancels camera gestures and deferred clicks. Release held camera
keys before using them again in the new view.

## Geometry and text checks

Public185's captured scale clamp at RVA `0x2b3000` compares render bounds
against 854 x 480 logical units (double constants at RVAs `0x41d4e0` and
`0x41d4c8`). The panel reserves 20 units horizontally and 40 vertically for
its native border/title. Tests cover scale steps 1–5 only where that native
canvas fits the viewport; they do not claim smaller unsupported canvases.

`NativeUiText.h` records conservative advances for native TINY fonts from
the reference `interface/Fonts/DS/ds_6.bmf` through `ds_38.bmf`, at the nine
HUD scale steps. Long dynamic values receive an ellipsis; contextual help
wraps without dropping words. The fixtures independently read the original
BMF records to check actual text extents and the conservative fitting table.

`Test-HudTuner.ps1`, `Test-GamePrefs.ps1`, `Test-Hitmarker.ps1`,
`Test-Announcer.ps1` and `Test-Killfeed.ps1` run the relevant Debug and
production Release fixtures. `Test-SettingsFont.ps1 -LayoutSource <header>`
can run the unchanged numeric-button oracle against a retained layout header.
