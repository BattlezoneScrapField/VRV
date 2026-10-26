# Local two-client MPI experiment

This folder contains reusable launch/removal scripts. All downloaded software,
the second Steam/game installation, its copied Workshop dependencies, sandbox
storage and captured logs live in the workspace's `.freebuff/vrv-mpi-lab`.
No account credentials are copied from the ordinary Steam installation.

## Start

For the prepared local candidate, double-click **VRV-MPI-Test.cmd** in the
workspace root (or **Start-Both.cmd** here). It verifies both installed
candidate overlays against the current package and checks both engine hashes,
then starts the native Steam clients in windowed mode. It does not resize or
move either window. Running it again reuses existing windows in place.
It leaves games and profile files in place. Select VRV in Mods if necessary;
create a private Internet lobby on A and join from B. Initial Steam login
remains manual. A missing or outdated candidate is reported before launching.

For first-time laboratory preparation:

1. Run **Setup.cmd**. It prepares private copies, verifies the pinned official
   Sandboxie installer digest and signature, extracts its portable edition and
   requests Windows UAC to install its private runtime service/driver. There is
   no autostart, shell extension or global Sandboxie application installation.
2. Setup opens the boxed Steam. Sign in to **account B** and approve Steam
   Guard yourself. The tool never asks for or stores your password. If Steam
   restarts during its first update, reopen it with **Steam-B.cmd**.
3. Finish the current A game, then use **Host-A.cmd** for the actual test.
   **Client-B.cmd** starts the copied BZCC through B's Steam. Both use one
   native Workshop item; a development candidate uses verified owned addon
   overlays in both profiles. Their dependencies and writable profiles are
   separate. Both Steams stay online.
4. Confirm two distinct players, create a private Internet lobby on A and join
   on B. Start a small match before testing commands, save/load or late join.
   Choose windowed graphics in each game so both sides remain visible.

Sandboxie/BZCC runtime compatibility is still an experiment. Default sandbox
isolation is used; this tool does not enable paid compartment features or
disable Steam protections. A successful second Steam login is not yet a
successful second BZCC client or a completed paired gameplay verdict.

## Evidence

**Status.cmd** shows preparation/runtime ownership. Close both game windows
and use **Collect-Logs.cmd** to preserve separate A/B game logs in a timestamped
`captures` directory and open that directory. **VRV-MPI-Logs.cmd** in the
workspace root runs the same collector. The last paired launch record is
included when available. It does not collect Steam authentication files or infer
desync freedom from a clean log. Save desired captures outside the lab before
removing it.

## Remove everything from the experiment

Run **Remove.cmd**. It stops the owned `VRVClientB` sandbox and any lab host
identified by its exact generated config, then removes the
owned service/driver with UAC if installed, then deletes its private Steam,
game, dependencies, downloads, sandbox and captures. The operation validates
the ownership marker and absolute directory boundaries. Links are unlinked
without following them. An incomplete installation remains removable. The
one generated host config in the original game folder is removed only when
its unique name and recorded hash still match; user edits are preserved.

If another Sandboxie installation owns the service names, or the lab has been
repurposed to contain other sandboxes, removal refuses to uninstall that
shared runtime. If Windows reports the owned driver pending removal, restart
Windows and run Remove again; the files remain available for that retry.

The small scripts in this source folder remain reusable. They are not Steam
Workshop payload files. The ordinary Steam installation, its game, account,
Workshop data and existing profile are outside the deletion scope.

Pinned vendor: Sandboxie Plus 1.18.8, x64, official GitHub release.
SHA256: `f27078ff74a07906fd51476079e1a7a8f5e20c8bb75a9d2ae86169d47179ae76`.

## Validation boundary

Filesystem safety fixtures execute copy/removal with foreign-data sentinels,
invalid ownership, traversal and junctions. They do not test vendor driver
installation, Steam authentication or a two-player game. These require the
actual Setup/account-B/lobby experiment and its two logs.
