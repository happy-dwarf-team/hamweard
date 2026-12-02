# Publishing to the Steam Workshop

For maintainers. The mod is the `workshop/` folder ([`workshop.toml`](../workshop.toml)):
`descriptor.mod`, `thumbnail.png` and `anvil/hamweard/`, the plugin folder of a
release, which is not in Git. [`workshop/description.md`](../workshop/description.md)
is the item's description: every publish replaces the description on Steam with
it. `checksum = "keep"` makes the publish fail if the mod would change the game's
checksum. The item is `remote_file_id` in `workshop/descriptor.mod`.

- Every pull request runs a dry run of
  [paradox-workshop-publish](https://github.com/happy-dwarf-team/paradox-workshop-publish)
  (`pdx-ws`) in `build.yml`: the job summary shows the files, the descriptor and
  the rendered description. It needs no secrets.
- [`workshop-publish.yml`](../.github/workflows/workshop-publish.yml) runs when a
  release is published (the release workflow publishes it once its zips are
  attached). After the maintainer approves the `steam-workshop` deployment, it
  downloads that release's `hamweard-windows-x64.zip`, checks its build
  attestation, unpacks `hamweard/` into `workshop/anvil/hamweard/` and publishes
  the mod, with the release notes as the change note.
- To update the Workshop page between releases, run it by hand on `main` with
  the latest release: `gh workflow run workshop-publish.yml --ref main -f tag=vX.Y.Z`.
  It publishes that release's package again with `main`'s `workshop/` folder,
  and fails when `main`'s descriptor version is not that release's. Steam keeps
  the mod's version when the files are unchanged and records no change note, but
  takes the new description. The job does not run on another branch.

## The item's content comes only from a release

Anvil's team's list approves a plugin folder only as it comes from an attested,
immutable release zip
([ADR 0016](https://github.com/happy-dwarf-team/anvil/blob/main/docs/adr/0016-team-reviewed-plugin-list.md)).
A Workshop item whose `anvil/hamweard/` differs from the release's has a hash on
no list, and every player who uses the list gets the prompt for it. So:

- The item's content (`anvil/hamweard/` and `descriptor.mod`) changes only
  through `workshop-publish.yml`: on a published release, or run by hand from
  `main`. Never publish content from a local folder or build, not even for an
  urgent fix: that is a new patch release.
- A new item is created by `pdx-ws init` with placeholder content: the
  `workshop/` folder of Git, `descriptor.mod` and `thumbnail.png`, with no
  `anvil/` folder. The first release puts the plugin folder there through the
  workflow. Hamweard's item exists, so this is only for creating it again.
- Client mode (`pdx-ws publish --mode client`, through the Steam client) is for
  texts only (title, description, tags). Hamweard's texts go through the
  workflow run by hand, so it needs no client-mode publish. Until this
  repository's `workshop.toml` sets `client_content = false`
  ([paradox-workshop-publish#80](https://github.com/happy-dwarf-team/paradox-workshop-publish/issues/80)),
  a client-mode publish uploads the local `workshop/` folder as well: do not run it.
- Releases are immutable: once published, a release's assets and tag cannot
  change, so the zip the workflow uploads is the one the list approved. A release
  with a wrong asset is fixed by a new version, never by replacing the asset.

## What publishing needs

- The repository variable `WORKSHOP_PUBLISH` set to `true`.
- The organization secrets `STEAM_USERNAME` and `STEAM_SESSION` with this
  repository selected (the
  [organization setup](https://github.com/happy-dwarf-team/paradox-workshop-publish/blob/main/docs/guide/setup.md#several-repositories-in-one-organization)).
- The `steam-workshop` environment with a required reviewer, allowing only the
  tags `v*` and the branch `main`.
- `RELEASE_PLEASE_TOKEN`, so the release workflow's publication starts this
  workflow; without it, a maintainer publishes the draft on GitHub.

When the Steam session expires, the job fails with exit code 3: export a new one
into the organization secret, as the
[setup guide](https://github.com/happy-dwarf-team/paradox-workshop-publish/blob/main/docs/guide/setup.md)
describes.
