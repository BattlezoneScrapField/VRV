# Source checkpoint, 2026-11-02

This checkpoint integrates the current VRV source candidate with the existing
GitLab main history. It preserves the earlier source-only publication decision:
no WAV payloads are included, including copies under Extras. Local working
recordings, prepared per-user sound pools, game/SDK/reference files, maps,
build outputs and decompiler archives remain external inputs. Their local
copies were neither removed nor rewritten by this publication.

Build and complete TacticalOrders verification refer to the original Windows
working tree with its installed SDK and local asset inputs. They do not prove
that a clone without those inputs can run all asset/packaging checks. Native
source and tests are copied from that verified tree; import spacing and line
endings remain byte-for-byte where asset manifests require them. Restore the
owner's local asset inputs before regenerating Extras or building a package.

This is a source candidate, not a new Workshop release or a gameplay acceptance
verdict. Rendered UI, paired MPI and remaining camera/pilot requirements retain
their open tickets. The ejection correction removes selected-object aim snaps
and prevents local-camera matrix writes in multiplayer. Full surface parallax,
native firing-pitch continuity and synchronized network snipe-hop remain open.

The subsequent T-572 source foundation adds a strict host-policy carrier,
three named preset slots, profile/menu transactions and a guarded owned native
command scope. Debug and Release fixtures check parsing, role rejection,
publication ordering and native registration/lookup wrappers with controlled
dependencies. Production menu projection, feature consumers, save/join wiring
and live host/client acceptance remain unfinished. No new host-feature switch
is enabled by this source checkpoint, and T-572 remains open.
