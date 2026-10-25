# Reply draft — not posted

Thanks for checking the files. You are right that asking Workshop players to
find and run a PowerShell installer was the wrong installation experience.

There is no intention to manipulate anyone, collect personal data or damage
anyone's system. The old script was intended to read installed BZCC/VSR assets
and generate VRV-specific data in the game's VRV profile. It also replaces
its previous generated cache, so I should not describe it as making no changes.

I have prepared a native replacement package that contains no external setup
scripts. The intended player path is subscribe, select VRV in Mods, and play.
I am also retiring the old setup entrypoints and making the exact prepared
file list and SHA-256 hashes visible in the repository. Steam delivery still
needs to be checked against that package after upload.

Security tools are useful, but they cannot guarantee detection of every
harmful program or bug. I would rather provide inspectable files and a proper
Workshop installation than ask anyone to rely on my intentions alone.
