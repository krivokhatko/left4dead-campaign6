# Code signing policy

[Documentation](README.md) · [Verify a release](../SECURITY.md#verify-a-release) · [Security policy](../SECURITY.md)

**Status:** Campaign6 releases are not code-signed. The project has no code-signing
certificate. When you start `Campaign6.exe`, Windows can show **Windows protected
your PC** with an unknown publisher. Use the checksum and the build provenance to
[verify a download](../SECURITY.md#verify-a-release).

## Why the releases are not signed

Free code signing for open-source software is for projects that already have wide
public use. Examples are GitHub stars, contributors and independent articles or
videos. Campaign6 is a new project and does not have this yet. The project plans to
apply for free code signing later.

The notes of each release state if its Windows files are signed.

## What you can verify now

- **Origin.** GitHub Actions builds each release from the source in this repository,
  on runners that GitHub hosts. Each download has GitHub build provenance.
- **Content.** Each release has a `SHA256SUMS` file for its downloads.
- **Own files only.** The programs in a release are built from the source of this
  project. Campaign6 does not distribute Valve files.

## Team roles

| Role | Members |
| --- | --- |
| Authors (committers) | [Sergii Krivokhatko](https://github.com/krivokhatko) |
| Reviewers | [Sergii Krivokhatko](https://github.com/krivokhatko) |
| Approvers | [Sergii Krivokhatko](https://github.com/krivokhatko) |

Changes from other people come as [pull requests](../CONTRIBUTING.md#pull-requests).
A reviewer reads each change before the merge.

## Privacy policy

This program will not transfer any information to other networked systems unless
specifically requested by the user or the person installing or operating it.

- Campaign6 has no telemetry, no account and no automatic update check.
- The launcher opens the release page in your browser only when you select the update link.
- An invite contains the address that the host selected. The host decides who gets the invite.
- From a source checkout, the setup of a [Windows dedicated server](dedicated-server.md)
  downloads SteamCMD and the server files from Valve. It runs only when you start it.
- Left 4 Dead and Steam are Valve software. They connect to Steam and to the players
  in your game. The [Steam privacy policy](https://store.steampowered.com/privacy_agreement/)
  applies to them.

## Report a problem

If a Campaign6 file does not agree with this policy, report it through the
[security policy](../SECURITY.md).
