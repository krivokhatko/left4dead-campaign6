# Code signing policy

[Documentation](README.md) · [Verify a release](../SECURITY.md#verify-a-release) · [Security policy](../SECURITY.md)

**Status:** Campaign6 releases are not code-signed yet. Signing starts when the
[SignPath Foundation](https://signpath.org/) accepts the project into its program
for open-source software. Until then, use the checksum and the build provenance to
[verify a download](../SECURITY.md#verify-a-release).

For signed releases: free code signing provided by [SignPath.io](https://signpath.io/),
certificate by [SignPath Foundation](https://signpath.org/).

## What a signature tells you

- **Publisher.** Windows shows SignPath Foundation as the publisher. The foundation
  holds the certificate and its key. The project has no access to the key.
- **Origin.** GitHub Actions builds the file from the source in this repository, on
  runners that GitHub hosts. SignPath verifies this origin before it signs the file.
- **Approval.** An approver of the project approves each release before it is signed.
- **Own files only.** Only files that this project builds from its own source are
  signed. Campaign6 does not sign or distribute Valve files.

The notes of each release state if its Windows files are signed.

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
