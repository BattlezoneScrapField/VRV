# Workshop media

Everything the Workshop item shows besides text. Image files you put in this
folder stay local (`.gitignore`); only this README is tracked.

## The four places

| Where it shows | File | Spec | Set in |
|---|---|---|---|
| Workshop browse grid and item page (main preview) | any name, `.png` or `.jpg` | Square, 512x512 to 1024x1024; **under 1 MB** (Steam's limit for the preview) | Uploader app, when it asks for the preview |
| In-game Mods screen | `Mod.dds` in this folder | Same art; DXT1 (BC1), no mipmaps; 512x512 or 640x640 (the uploader's sample is 640x640 DXT1) | `tools\New-WorkshopItem.ps1` copies it into the item |
| Description banner | hosted image | About 1200 px wide, any height; JPG or PNG under 2 MB | Replace `https://REPLACE-WITH-BANNER-URL` in `workshop\steam\description.*.bbcode` |
| Screenshots and videos | `.jpg`/`.png`, YouTube links | 16:9, 1920x1080 is ideal | Item page > "Add/edit images & videos", after the first upload |

`docs/assets/vrv-banner.svg` (the GitHub banner) can be a starting point.

### Making Mod.dds

The game ships Microsoft's `texconv`. From this folder, with your square art
saved as `Mod.png`:

```powershell
& "<BZCC folder>\bz2r_res\baked\UI\texconv.exe" -f BC1_UNORM -m 1 -dx9 -y -o . Mod.png
```

That writes `Mod.dds` next to it, DXT1 without mipmaps. Use a width and height that are
multiples of 4, or texconv warns. Then run `tools\New-WorkshopItem.ps1`
again; it warns when `Mod.dds` is missing.

### Hosting the description banner

Steam shows `[img]` from a public URL. Simple options: a file committed to
the GitHub repository (its "raw" URL), or an image uploaded to your Steam
artwork (open it, copy the image address). Use the same URL in the English
and the Russian description. If you do not want a banner, delete the
`[img]` line instead.

## Shot list

One feature per picture; your own gameplay only.

1. Instant Action main screen with a `[VRV]` map selected.
2. Page 2, Computers, Alliances & Hover Aces, on a 14-base FFA map (Ice Path).
3. Hover aces in a fight: enemy hovers above the ground.
4. AI Commander: the "Cmd. <name>" craft and its taunt in chat.
5. Find Pool: scavengers spreading to different pools.
6. Defend (Key 7): guards around deployed scavengers.
7. Heal All: a service truck working through the base.
8. A big FFA from above (satellite or camera pod): many bases at once.
9. ST Capture or MPI on a VSR strat map.
10. The Esc menu Play page with the hover aces block.

## Trailer (60-90 s)

The full feature inventory and a 120-second shot plan that cover every VRV
addition over stock and VSR are in
[`docs/TRAILER_PLAN.md`](../../docs/TRAILER_PLAN.md) (English) and
[`docs/TRAILER_PLAN.ru.md`](../../docs/TRAILER_PLAN.ru.md) (Russian). The short
version:

1. 0-5 s: logo / title card, "Open mission DLLs for VSR".
2. 5-20 s: hover aces dogfight, close camera.
3. 20-35 s: 14-computer FFA, quick cuts between bases.
4. 35-55 s: your orders: Find Pool, Defend, Heal All, Go To answering fire,
   each with a two-word caption.
5. 55-70 s: AI Commander hunting you, taunt on screen.
6. 70-90 s: Instant Action screen, "Subscribe, select VRV in Mods, play",
   GitHub link.

Upload to YouTube, then add the link on the item page.

## Do and don't

- Do use your own screenshots and footage of the game with VRV.
- Do not use VSR's logo or artwork, the official game logo or box art,
  or other mods' images, without their authors' permission.
- Music: the game's own sounds, music you made, or music whose license
  allows use in a video.
