# Build and release

## The GitHub build

`.github/workflows/marauders.yml`, the **Marauders menu** run. It starts on:

- a push to `marauders-menu` (not when only `.md` files changed);
- a tag `marauders-*`;
- by hand, from the Actions tab (`workflow_dispatch`).

It runs on GitHub's `windows-latest`: checks out with submodules, runs
`msbuild /m /p:Configuration=Release .`, and gathers `OptiScaler.dll`, `OptiScaler.ini`, `LICENSE`, `MARAUDERS.md` and
`Licenses/` into the artifact `OptiScaler-marauders`. The DLL is not signed. A run takes about five minutes.

## Getting a build

- **A release:** download the zip from the Releases page.
- **A branch or commit:** open its run under Actions and download `OptiScaler-marauders`. GitHub asks you to sign in,
  and removes artifacts after a while.

## Building on a Windows PC

Not tried with this fork. Upstream's way: Visual Studio 2022, clone with submodules
(`git clone --recurse-submodules`), open `OptiScaler.sln`, build **Release, x64**. The DLL lands in `x64\Release\a\`.

## A change

1. Edit. Run `clang-format` (version 22) on the changed C++ files; a separate run checks it.
2. If `Settings.inl` changed, run `python3 tools/marauders-settings.py`.
3. Push `marauders-menu` and take the artifact from the run.
4. Try it: zip it into `downloads/optiscaler/ours/` of the Marauders PvE folder, close the game, press **Update** in the
   launcher. The launcher uses the newest archive there instead of the published release. Take the zip out again
   afterwards, or it keeps being used.

## A release

1. `git tag marauders-<next number> && git push origin marauders-<next number>`. The run makes a **draft** release with
   the zip.
2. Try that zip as above.
3. Publish the draft on the Releases page.

To withdraw a release, delete it; the one before becomes the latest again.

## How the launcher takes a release

- It asks GitHub for this repository's **latest published** release (drafts are not seen).
- It takes the first asset ending in `.zip` whose address is under this repository's releases and for which GitHub
  gives a SHA-256 checksum, and checks the download against it.
- It takes the libraries the same way from OptiScaler's **0.9.5** release (`.7z`).
- It looks for `OptiScaler.dll` at the top of the zip.
- It reads the words `OptiScaler commit <hash>` in `MARAUDERS.md` to show what the build was made from.
- It downloads when upscaling is first turned on, and when **Update** is pressed. It does not check on its own.

So: keep the zip's layout, keep those words in `MARAUDERS.md`, and publish only what has been tried.

## Taking a newer OptiScaler

1. Once: `git remote add upstream https://github.com/optiscaler/OptiScaler.git`
2. `git fetch upstream && git merge upstream/master`. Expect conflicts only in the upstream files listed in
   [How it works](HOW-IT-WORKS.md).
3. Give settings that upstream added a place in `Settings.inl`.
4. Change the commit in `MARAUDERS.md` and `README.md`.
5. Upstream's README changes belong in `README-OptiScaler.md`; check that `README.md` stayed ours.

The launcher's libraries come from one fixed OptiScaler release. Moving to a newer one is a change in the launcher, and
should be made only after trying that release with our build.
